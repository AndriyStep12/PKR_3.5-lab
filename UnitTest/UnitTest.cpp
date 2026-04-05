#include "pch.h"
#include "CppUnitTest.h"
#include "../main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:

		TEST_METHOD(TestPushToStack)
		{
			PointNode* top = nullptr;

			pushToStack(top, 5.0, -3.5);

			Assert::IsNotNull(top);
			Assert::AreEqual(5.0, top->x);
			Assert::AreEqual(-3.5, top->y);
			Assert::IsNull(top->next);

			destroyStack(top);
		}

		TEST_METHOD(TestPopFromStack)
		{
			PointNode* top = nullptr;
			pushToStack(top, 1.0, 1.0);
			pushToStack(top, 2.0, 2.0);

			popFromStack(top);

			Assert::IsNotNull(top);
			Assert::AreEqual(1.0, top->x);
			Assert::AreEqual(1.0, top->y);

			popFromStack(top);

			Assert::IsNull(top);
		}

		TEST_METHOD(TestCalculateCenterOfMassSuccess)
		{
			PointNode* top = nullptr;
			pushToStack(top, 0.0, 0.0);
			pushToStack(top, 4.0, 0.0);
			pushToStack(top, 4.0, 4.0);
			pushToStack(top, 0.0, 4.0);

			double cx = 0.0;
			double cy = 0.0;
			bool result = calculateCenterOfMass(top, cx, cy);

			Assert::IsTrue(result);
			Assert::AreEqual(2.0, cx);
			Assert::AreEqual(2.0, cy);

			destroyStack(top);
		}

		TEST_METHOD(TestCalculateCenterOfMassEmpty)
		{
			PointNode* top = nullptr;
			double cx = 0.0;
			double cy = 0.0;

			bool result = calculateCenterOfMass(top, cx, cy);

			Assert::IsFalse(result);
		}

		TEST_METHOD(TestDestroyStack)
		{
			PointNode* top = nullptr;
			pushToStack(top, 1.5, 2.5);
			pushToStack(top, 3.5, 4.5);

			destroyStack(top);

			Assert::IsNull(top);
		}
	};
}