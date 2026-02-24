#include <iostream>
#include <fstream>
#include "file.h"


void create_file() {
    using namespace std;
    setlocale(LC_ALL, "ru");
    char Name[100];
    cout << "Введите имя бинарного файла: ";
    cin >> Name;

    ofstream FILE(Name, ios::binary);
    if (!FILE) {
        cout << "Ошибка создания файла" << endl;
        return;
    }

    int n, x;
    cout << "Введите количество чисел: ";
    cin >> n;

    cout << "Введите целые числа:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> x;
        FILE.write((char*)&x, sizeof(int));
    }

    FILE.close();
}

void view_file() {
    using namespace std;
    setlocale(LC_ALL, "ru");
    char Name[100];
    cout << "Введите имя бинарного файла: ";
    cin >> Name;

    ifstream FILE(Name, ios::binary);
    if (!FILE) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }

    int x;
    while (FILE.read((char*)&x, sizeof(int))) {
        cout << x << " ";
    }
    cout << endl;

    FILE.close();
}


void view_archive() {
    using namespace std;
    char Name[100];
    cout << "Введите имя бинарного архива: ";
    cin >> Name;

    ifstream archive(Name, ios::binary);
    if (!archive) {
        cout << "Ошибка открытия файла" << endl;
        return;
    }

    int cnt, x;
    int fileNumber = 1;

    while (archive.read((char*)&cnt, sizeof(int))) { // читаем размер очередного исходного файла
        cout << "Файл " << fileNumber << " (чисел: " << cnt << "): ";

        for (int i = 0; i < cnt; i++) {
            archive.read((char*)&x, sizeof(int));
            cout << x << " ";
        }

        cout << endl; // новая строка после каждого исходного файла
        fileNumber++;
    }

    archive.close();
    cout << "Просмотр архива завершен." << endl;
}