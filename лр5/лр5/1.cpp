#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int findMinInMatrix(int** matrix, int n, int m) {
    int minVal = matrix[0][0];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (matrix[i][j] < minVal) {
                minVal = matrix[i][j];
            }
        }
    }
    return minVal;
}

int** createAndPrintMatrix(int n, int m, int index) {
    int** matrix = new int* [n];
    cout << "Матрица " << index << " (" << n << "x" << m << "):" << endl;
    for (int i = 0; i < n; ++i) {
        matrix[i] = new int[m];
        for (int j = 0; j < m; ++j) {
            matrix[i][j] = rand() % 199 - 99;
            cout << setw(5) << matrix[i][j];
        }
        cout << endl;
    }
    cout << endl;
    return matrix;
}

void deleteMatrix(int** matrix, int n) {
    for (int i = 0; i < n; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");

    if (argc < 7) {
        cout << "Ошибка: недостаточно аргументов командной строки." << endl;
        cout << "Использование: " << argv[0] << " n1 m1 n2 m2 n3 m3" << endl;
        return 1;
    }

    int dims[6];
    for (int i = 0; i < 6; ++i) {
        dims[i] = atoi(argv[i + 1]);
        if (dims[i] <= 0) {
            cout << "Ошибка: размерности матриц должны быть положительными целыми числами!" << endl;
            return 1;
        }
    }

    srand(static_cast<unsigned int>(time(nullptr)));

    int** mat1 = createAndPrintMatrix(dims[0], dims[1], 1);
    int** mat2 = createAndPrintMatrix(dims[2], dims[3], 2);
    int** mat3 = createAndPrintMatrix(dims[4], dims[5], 3);

    int min1 = findMinInMatrix(mat1, dims[0], dims[1]);
    int min2 = findMinInMatrix(mat2, dims[2], dims[3]);
    int min3 = findMinInMatrix(mat3, dims[4], dims[5]);

    int totalSum = min1 + min2 + min3;

    cout << "Наименьший элемент матрицы 1: " << min1 << endl;
    cout << "Наименьший элемент матрицы 2: " << min2 << endl;
    cout << "Наименьший элемент матрицы 3: " << min3 << endl;
    cout << "Сумма наименьших элементов: " << totalSum << endl;

    deleteMatrix(mat1, dims[0]);
    deleteMatrix(mat2, dims[2]);
    deleteMatrix(mat3, dims[4]);

    return 0;
}
