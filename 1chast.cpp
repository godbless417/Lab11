#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <random>
#include <limits>

using namespace std;


// Функция вывода вектора на экран
void printVector(const string& name, const vector<double>& vec, int precision = 2) {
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

// Функция поиска минимального элемента в векторе
double findMin(const vector<double>& data) {
    if (data.empty()) return numeric_limits<double>::infinity();

    double minVal = data[0];
    for (size_t i = 1; i < data.size(); ++i) {
        if (data[i] < minVal) {
            minVal = data[i];
        }
    }
    return minVal;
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

// Функция проверки условия: разность между max и min > 50
bool checkCondition(const vector<double>& data) {
    if (data.size() < 2) return false;

    double minVal = findMin(data);
    double maxVal = findMax(data);
    double diff = maxVal - minVal;

    return diff > 50.0;
}

// Функция создания нового вектора из элементов в диапазоне [min+10, max-10]
vector<double> createNewVector(const vector<double>& data) {
    vector<double> result;

    if (data.size() < 2) {
        return result;
    }

    double minVal = findMin(data);
    double maxVal = findMax(data);
    double lowerBound = minVal + 10.0;
    double upperBound = maxVal - 10.0;

    // Проверка корректности границ
    if (lowerBound > upperBound) {
        cout << "  Предупреждение: нижняя граница > верхней. Диапазон пуст." << endl;
        return result;
    }

    for (size_t i = 0; i < data.size(); ++i) {
        if (data[i] >= lowerBound && data[i] <= upperBound) {
            result.push_back(data[i]);
        }
    }

    return result;
}

// Функция для ручного ввода вектора
vector<double> inputManual() {
    vector<double> result;
    int n;

    cout << "Введите количество элементов: ";
    cin >> n;

    if (n <= 0) {
        cout << "Некорректное количество элементов!" << endl;
        return result;
    }

    cout << "Введите " << n << " вещественных чисел:" << endl;
    for (int i = 0; i < n; ++i) {
        double val;
        cout << "  Элемент [" << i << "]: ";
        cin >> val;
        result.push_back(val);
    }

    return result;
}

// Функция для генерации случайного вектора
vector<double> generateRandom(int n, double minVal = -100.0, double maxVal = 100.0) {
    vector<double> result(n);

    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dist(minVal, maxVal);

    for (int i = 0; i < n; ++i) {
        result[i] = dist(gen);
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Выбор способа ввода
    cout << "Выберите способ ввода данных:" << endl;
    cout << "  1 - Ручной ввод" << endl;
    cout << "  2 - Генерация случайных чисел" << endl;
    cout << "Ваш выбор: ";

    int choice;
    cin >> choice;

    vector<double> originalData;

    if (choice == 1) {
        originalData = inputManual();
    }
    else {
        int n;
        cout << "Введите количество элементов: ";
        cin >> n;
        originalData = generateRandom(n, -100.0, 100.0);
        cout << "\nСгенерированный вектор:" << endl;
        printVector("Исходный вектор", originalData);
    }

    // Проверка на пустой вектор
    if (originalData.empty()) {
        cout << "\nОшибка: Вектор пуст!" << endl;
        return 1;
    }

    // Вывод исходного вектора
    printVector("Исходный вектор", originalData);

    // Вычисление min, max и разности
    double minVal = findMin(originalData);
    double maxVal = findMax(originalData);
    double diff = maxVal - minVal;

    cout << "Минимальный элемент (min): " << fixed << setprecision(3) << minVal << endl;
    cout << "Максимальный элемент (max): " << fixed << setprecision(3) << maxVal << endl;
    cout << "Разность (max - min): " << fixed << setprecision(3) << diff << endl;

    // Проверка условия
    bool conditionMet = checkCondition(originalData);

    cout << "Условие: разность > 50 ? " << (conditionMet ? "ДА" : "НЕТ") << endl;

    if (conditionMet) {
        cout << "Условие выполнено (разность > 50)." << endl;

        double lowerBound = minVal + 10.0;
        double upperBound = maxVal - 10.0;

        cout << "Диапазон для отбора: [" << fixed << setprecision(3)
            << lowerBound << ", " << upperBound << "]" << endl;

        vector<double> newVector = createNewVector(originalData);
        printVector("Новый вектор (элементы в диапазоне)", newVector);

        // Дополнительная статистика нового вектора
        if (!newVector.empty()) {
            cout << "Количество элементов: " << newVector.size() << endl;
            cout << "Процент от исходного: " << fixed << setprecision(1)
                << (100.0 * newVector.size() / originalData.size()) << "%" << endl;

            double newMin = findMin(newVector);
            double newMax = findMax(newVector);
            cout << "Минимальный в новом: " << fixed << setprecision(3) << newMin << endl;
            cout << "Максимальный в новом: " << fixed << setprecision(3) << newMax << endl;
        }
    }
    else {
        cout << "\n--- ЗАДАНИЕ НЕ ВЫПОЛНЯЕТСЯ ---" << endl;
        cout << "Условие НЕ выполнено (разность <= 50)." << endl;
        cout << "Новая структура не создаётся." << endl;
    }

    return 0;
}