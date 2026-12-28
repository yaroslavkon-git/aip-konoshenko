#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>


using namespace std;

struct Discipline {
    string title;
    int grade;
};

struct Student {
    string fio;
    int discCount;
    Discipline* disciplines;
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    int n;
    cout << "Введите количество студентов в группе: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Ошибка: количество студентов должно быть больше 0!" << endl;
        return 1;
    }

    int m;
    cout << "Введите количество дисциплин (не менее 4): ";
    if (!(cin >> m) || m < 4) {
        cout << "Ошибка: дисциплин должно быть не менее 4!" << endl;
        return 1;
    }

    string* subjectNames = new string[m];
    cout << "\nВведите названия " << m << " дисциплин:" << endl;
    cin.ignore(10000, '\n');
    for (int j = 0; j < m; ++j) {
        cout << "Дисциплина " << j + 1 << ": ";
        getline(cin, subjectNames[j]);
    }

    Student* group = new Student[n];

    for (int i = 0; i < n; ++i) {
        cout << "\n--- Студент " << i + 1 << " ---" << endl;
        cout << "Ф.И.О.: ";
        getline(cin, group[i].fio);

        group[i].discCount = m;
        group[i].disciplines = new Discipline[m];

        for (int j = 0; j < m; ++j) {
            group[i].disciplines[j].title = subjectNames[j];
            cout << "Оценка по предмету \"" << subjectNames[j] << "\": ";
            while (!(cin >> group[i].disciplines[j].grade) || group[i].disciplines[j].grade < 1 || group[i].disciplines[j].grade > 10) {
                cout << "Ошибка: введите корректную оценку! Повторите: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
        cin.ignore(10000, '\n');
    }

    cout << "\n================ Введенные данные ================" << endl;
    for (int i = 0; i < n; ++i) {
        cout << i + 1 << ". " << group[i].fio << " | Оценки: ";
        for (int j = 0; j < group[i].discCount; ++j) {
            cout << group[i].disciplines[j].title << " - " << group[i].disciplines[j].grade;
            if (j < group[i].discCount - 1) cout << ", ";
        }
        cout << endl;
    }

    int bestSubjectIndex = 0;
    double maxAvgGrade = -1.0;

    cout << "\n=========== Средний балл по предметам ============" << endl;
    cout << fixed << setprecision(2);
    for (int j = 0; j < m; ++j) {
        double sum = 0.0;
        for (int i = 0; i < n; ++i) {
            sum += group[i].disciplines[j].grade;
        }
        double avg = sum / n;
        cout << subjectNames[j] << ": " << avg << endl;

        if (avg > maxAvgGrade) {
            maxAvgGrade = avg;
            bestSubjectIndex = j;
        }
    }

    cout << "\nЛучше всего группой сдан предмет: \"" << subjectNames[bestSubjectIndex]
        << "\" (средний балл: " << maxAvgGrade << ")" << endl;

    for (int i = 0; i < n; ++i) {
        delete[] group[i].disciplines;
    }
    delete[] group;
    delete[] subjectNames;

    return 0;
}
