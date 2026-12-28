#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;


struct BOOK {
    char Author[64];
    char Title[128];
    char Publisher[64];
    int year;
    int pages;
};

struct Node {
    BOOK data;
    Node* next;
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;
    char choice;

    cout << "=== Ввод данных о книгах (Список) ===\n";

    do {
        Node* newNode = new Node;
        newNode->next = nullptr;

        cout << "\nКнига №" << count + 1 << ":\n";

        cout << "Ф.И.О. автора: ";
        cin.getline(newNode->data.Author, 64);

        cout << "Название: ";
        cin.getline(newNode->data.Title, 128);

        cout << "Издательство: ";
        cin.getline(newNode->data.Publisher, 64);

        cout << "Год издания: ";
        cin >> newNode->data.year;

        cout << "Количество страниц: ";
        cin >> newNode->data.pages;
        cin.ignore(); 

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;

        cout << "Добавить еще одну книгу? (y/n): ";
        cin >> choice;
        cin.ignore(); 

    } while (choice == 'y' || choice == 'Y' || choice == 'д' || choice == 'Д');

    FILE* pF;
    if (fopen_s(&pF, "books.dat", "wb") != 0 || pF == nullptr) {
        cout << "Ошибка создания файла!\n";
        return 1;
    }

    fwrite(&count, sizeof(int), 1, pF);


    Node* current = head;
    while (current != nullptr) {
        fwrite(&(current->data), sizeof(BOOK), 1, pF);
        current = current->next;
    }

    fclose(pF);
    cout << "\nДанные успешно сохранены в файл books.dat (записано книг: " << count << ").\n";

    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    system("pause");
    return 0;
}
