#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите количество судей n (n >= 3): ";
    if (!(cin >> n) || n < 3) {
        cout << "Ошибка: количество оценок должно быть целым числом не меньше 3!" << endl;
        return 1;
    }

    double* a = new double[n];

    cout << "Введите " << n << " положительных оценок:" << endl;
    for (int i = 0; i < n; ++i) {
        if (!(cin >> *(a + i)) || *(a + i) <= 0) {
            cout << "Ошибка: оценки должны быть положительными числами!" << endl;
            delete[] a;
            return 1;
        }
    }

    double minVal = *a;
    double maxVal = *a;
    double totalSum = 0.0;

    for (int i = 0; i < n; ++i) {
        double current = *(a + i);
        totalSum += current;
        if (current < minVal) {
            minVal = current;
        }
        if (current > maxVal) {
            maxVal = current;
        }
    }

    double finalScore = (totalSum - minVal - maxVal) / (n - 2);

    cout << fixed << setprecision(2);
    cout << "Отброшена минимальная оценка: " << minVal << endl;
    cout << "Отброшена максимальная оценка: " << maxVal << endl;
    cout << "Итоговая оценка в зачет: " << finalScore << endl;

    delete[] a;
    a = nullptr;

    return 0;
}
