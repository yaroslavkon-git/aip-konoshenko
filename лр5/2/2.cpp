#include <iostream>

using namespace std;

double FindMax(const double* a, int n) {
    double maxVal = a[0];
    for (int i = 1; i < n; ++i) {
        if (a[i] > maxVal) {
            maxVal = a[i];
        }
    }
    return maxVal;
}

double FindMax_R(const double* a, int n) {
    if (n == 1) {
        return a[0];
    }
    double prevMax = FindMax_R(a, n - 1);
    return (prevMax > a[n - 1]) ? prevMax : a[n - 1];
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n, kod;
    while (true) {
        cout << "Введите размер массива n (n > 0): ";
        if (!(cin >> n) || n <= 0) {
            cout << "Ошибка: размер массива должен быть целым числом больше 0!" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        double* a = new double[n];
        cout << "Введите " << n << " элементов массива:" << endl;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        cout << "\nРекурсивная функция - 0\nОбычная функция - 1\nСравнить обе - 2\nВыход - любое другое число\nВаш выбор: ";
        cin >> kod;

        switch (kod) {
        case 0:
            cout << "\tМаксимум (рекурсия) = " << FindMax_R(a, n) << endl;
            break;
        case 1:
            cout << "\tМаксимум (обычная) = " << FindMax(a, n) << endl;
            break;
        case 2: {
            double resR = FindMax_R(a, n);
            double resS = FindMax(a, n);
            cout << "\tМаксимум (рекурсия) = " << resR << endl;
            cout << "\tМаксимум (обычная)  = " << resS << endl;
            if (resR == resS) {
                cout << "\tРезультаты совпадают!" << endl;
            }
            break;
        }
        default:
            delete[] a;
            return 0;
        }

        delete[] a;
    }
}
