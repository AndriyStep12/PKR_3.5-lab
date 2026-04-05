#include <iostream>
#include <fstream>

using namespace std;

struct PointNode {
    double x;
    double y;
    PointNode* next;
};

void pushToStack(PointNode*& top, double x, double y) {
    PointNode* newNode = new PointNode;
    newNode->x = x;
    newNode->y = y;
    newNode->next = top;
    top = newNode;
}

void popFromStack(PointNode*& top) {
    if (top != nullptr) {
        PointNode* temp = top;
        top = top->next;
        delete temp;
    }
}

bool createStackFromFile(const char* filename, PointNode*& top) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    double x, y;
    while (file >> x >> y) {
        pushToStack(top, x, y);
    }

    file.close();
    return true;
}

void printStack(PointNode* top) {
    if (top == nullptr) {
        cout << "Стек порожній." << endl;
        return;
    }

    cout << "Вміст стеку (від вершини до дна):" << endl;
    PointNode* current = top;
    while (current != nullptr) {
        cout << "X: " << current->x << ", Y: " << current->y << endl;
        current = current->next;
    }
}

bool calculateCenterOfMass(PointNode* top, double& centerX, double& centerY) {
    if (top == nullptr) {
        return false;
    }

    double sumX = 0.0;
    double sumY = 0.0;
    int count = 0;

    PointNode* current = top;
    while (current != nullptr) {
        sumX += current->x;
        sumY += current->y;
        count++;
        current = current->next;
    }

    centerX = sumX / count;
    centerY = sumY / count;
    return true;
}

void destroyStack(PointNode*& top) {
    while (top != nullptr) {
        popFromStack(top);
    }
}

int main() {
    setlocale(LC_ALL, "uk_UA.UTF-8");

    PointNode* stackTop = nullptr;
    const char* filename = "points.txt";

    if (!createStackFromFile(filename, stackTop)) {
        cerr << "Помилка: Не вдалося відкрити файл '" << filename << "'!" << endl;
        cerr << "Переконайтеся, що файл існує у папці з програмою." << endl;
        return 1;
    }

    printStack(stackTop);

    double cX = 0.0, cY = 0.0;
    if (calculateCenterOfMass(stackTop, cX, cY)) {
        cout << "\nРезультат обчислень:" << endl;
        cout << "Центр мас матеріальних точок: Xc = " << cX << ", Yc = " << cY << endl;
    }
    else {
        cout << "\nНеможливо розрахувати центр мас (недостатньо даних)." << endl;
    }

    destroyStack(stackTop);


    return 0;
}