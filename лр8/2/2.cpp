#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <windows.h>

using namespace std;


struct BOOK {
    char Author[64];
    char Title[128];
    char Publisher[64];
    int year;
    int pages;
}
;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    FILE* pF;
    if (fopen_s(&pF, "D:\\рабочее\\АиП реформы\\лр8\\1\\books.dat", "rb") != 0 || pF == nullptr) {
        cout << "Ошибка: файл books.dat не найден! Сначала запустите первое приложение.\n";
        system("pause");
        return 1;
    }

    int n = 0;
    fread(&n, sizeof(int), 1, pF);

    if (n <= 0) {
        cout << "Файл пуст.\n";
        fclose(pF);
        return 0;
    }

    BOOK* pBooks = new BOOK[n];

    fread(pBooks, sizeof(BOOK), n, pF);
    fclose(pF);

    cout << "=== Список книг из файла (Массив) ===\n\n";
    for (int i = 0; i < n; i++) {
        cout << "Книга №" << i + 1 << ":\n";
        cout << "  Автор:        " << pBooks[i].Author << "\n";
        cout << "  Название:     " << pBooks[i].Title << "\n";
        cout << "  Издательство: " << pBooks[i].Publisher << "\n";
        cout << "  Год издания:  " << pBooks[i].year << "\n";
        cout << "  Страниц:      " << pBooks[i].pages << "\n";
        cout << "----------------------------------------\n";
    }

  
    delete[] pBooks;

    system("pause");
    return 0;
}
