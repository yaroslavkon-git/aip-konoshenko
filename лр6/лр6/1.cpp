#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    int n, k;
    cout << "Введите размер массива n (n > 0): ";
    if (!(cin >> n) || n <= 0) {
        cout << "Ошибка: размер массива должен быть положительным целым числом!" << endl;
        return 1;
    }

    cout << "Введите целое число k (k > 0): ";
    if (!(cin >> k) || k <= 0) {
        cout << "Ошибка: число k должно быть больше 0!" << endl;
        return 1;
    }

    int* a = new int[n];

    cout << "Введите " << n << " целых элементов массива:" << endl;
    for (int i = 0; i < n; ++i) {
        if (!(cin >> *(a + i))) {
            cout << "Ошибка: некорректный ввод элемента!" << endl;
            delete[] a;
            return 1;
        }
    }

    if (n > 1) {
        int first = *a;
        for (int i = 0; i < n - 1; ++i) {
            *(a + i) = *(a + i + 1);
        }
        *(a + n - 1) = first;
    }

    cout << "Массив после циклического сдвига влево на 1 элемент:" << endl;
    for (int i = 0; i < n; ++i) {
        cout << *(a + i) << " ";
    }
    cout << endl;

    delete[] a;
    a = nullptr;

    return 0;
}
