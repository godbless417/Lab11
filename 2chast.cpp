#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;


// Функция вывода вектора на экран
void printVector(const string& name, const vector<double>& vec, int precision = 3) {
    cout << name << " (размер: " << vec.size() << "): ";

    if (vec.empty()) {
        cout << "пустой" << endl;
        return;
    }

    cout << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        cout << fixed << setprecision(precision) << vec[i];
        if (i < vec.size() - 1) cout << ", ";
    }
    cout << "]" << endl;
}

// Функция поиска максимального элемента в векторе
double findMax(const vector<double>& data) {
    if (data.empty()) return -numeric_limits<double>::infinity();

    double maxVal = data[0];
    for (size_t i = 1; i < data.size(); ++i) {
        if (data[i] > maxVal) {
            maxVal = data[i];
        }
    }
    return maxVal;
}

// Функция проверки, является ли первый элемент максимальным
bool isFirstElementMax(const vector<double>& data) {
    if (data.empty()) return false;

    double firstElem = data[0];
    double maxElem = findMax(data);

    return firstElem == maxElem;
}

// Функция создания нового вектора из элементов, больших первого
vector<double> createNewVector(const vector<double>& data) {
    vector<double> result;

    if (data.empty()) {
        return result;
    }

    double firstElem = data[0];

    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i] > firstElem) {
            result.push_back(data[i]);
        }
    }

    return result;
}


int main() {
    setlocale(LC_ALL, "Russian");

    // Ввод количества элементов
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;

    // Проверка корректности ввода
    if (n <= 0) {
        cout << "Ошибка: Некорректное количество элементов!" << endl;
        return 1;
    }

    // Создание и заполнение вектора
    vector<double> originalData(n);

    cout << "Введите " << n << " вещественных чисел:" << endl;
    for (int i = 0; i < n; ++i) {
        cout << "  Элемент [" << i << "]: ";
        cin >> originalData[i];
    }

    // Вывод исходного вектора
    printVector("Исходный вектор", originalData);

    // Поиск максимального элемента
    double maxElem = findMax(originalData);
    cout << "\nМаксимальный элемент: " << fixed << setprecision(3) << maxElem << endl;
    cout << "Первый элемент: " << fixed << setprecision(3) << originalData[0] << endl;

    // Проверка условия
    bool firstIsMax = isFirstElementMax(originalData);

    cout << "Первый элемент является максимальным? " << (firstIsMax ? "ДА" : "НЕТ") << endl;

    if (!firstIsMax) {
        cout << "Условие выполнено (первый элемент НЕ максимальный)." << endl;
        cout << "Создаём новый вектор из элементов, БОЛЬШИХ первого элемента ("
            << fixed << setprecision(3) << originalData[0] << "):" << endl;

        vector<double> newVector = createNewVector(originalData);
        printVector("Новый вектор", newVector);

        // Дополнительная информация
        if (!newVector.empty()) {
            cout << "Количество элементов: " << newVector.size() << endl;
            cout << "Среднее значение: " << fixed << setprecision(3);
            double sum = 0;
            for (double v : newVector) sum += v;
            cout << (newVector.empty() ? 0 : sum / newVector.size()) << endl;
        }
        else {
            cout << "\nВнимание: Нет элементов, больших первого элемента." << endl;
        }
    }
    else {
        cout << "Условие НЕ выполнено (первый элемент является максимальным)." << endl;
        cout << "Новая структура не создаётся." << endl;
    }


    return 0;
}