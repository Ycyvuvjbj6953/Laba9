#include <iostream>
#include <fstream>
#include <vector>
#include "file.h"



void task1() {
    using namespace std;
    setlocale(LC_ALL, "ru");
    char i_file[100], pos_file[100], neg_file[100];

    cout << "Введите имя исходного файла: ";
    cin >> i_file;
    cout << "Введите файл для положительных чисел: ";
    cin >> pos_file;
    cout << "Введите файл для отрицательных чисел: ";
    cin >> neg_file;

    ifstream FILE(i_file, ios::binary);
    if (!FILE) {
        cout << "Ошибка открытия исходного файла" << endl;
        return;
    }

    ofstream f_Pos(pos_file, ios::binary);
    ofstream f_Neg(neg_file, ios::binary);

    int x;

    FILE.seekg(0, ios::end);   // в конец файла

    while (true) {
        FILE.seekg(-static_cast<std::streamoff>(sizeof(int)), ios::cur); //курсор встал на начало последнего числа
        if (!FILE) {
            break; // если вышли за начало файла
        }

        FILE.read((char*)&x, sizeof(int)); //читаем текущее последнее число 

        if (x > 0) {
            f_Pos.write((char*)&x, sizeof(int));
        }
        else if (x < 0) {
            f_Neg.write((char*)&x, sizeof(int));
            
        }

        FILE.seekg(-static_cast<std::streamoff>(sizeof(int)), ios::cur); // возвращаемся назад еще раз, иначе получится бесконечный цикл
    }

    FILE.close();
    f_Pos.close();
    f_Neg.close();

    cout << "Задача 1 выполнена." << endl;

}



void task2() {
    using namespace std;
    char name[100];
    cout << "Введите имя бинарного файла: ";
    cin >> name;

    fstream FILE(name, ios::in | ios::out | ios::binary);
    if (!FILE) {
        cout << "Ошибка открытия файла\n";
        return;
    }

    vector<int> d;
    int x;

    while (FILE.read((char*)&x, sizeof(int))) {// cчитываем исходные данные
        d.push_back(x);
    }

    FILE.clear();// cбрасываем состояние потока(чтобы все работало без ошибок)
    FILE.seekp(0, ios::end); //и переходим в конец файла

    for (int i = 0; i < d.size(); i++) {//дописываем данные в том же порядке
        FILE.write((char*)&d[i], sizeof(int));
    }

    FILE.close();
    cout << "Задача 2 выполнена. Размер файла удвоен." << endl;
}
void task3() {
    using namespace std;
    char a_Name[100];
    int N;

    cout << "Введите имя файла-архива: ";
    cin >> a_Name;

    cout << "Введите количество файлов (N <= 4): ";
    cin >> N;

    if (N < 1 || N > 4) {
        cout << "Недопустимое значение N!" << endl;
        return;
    }

    ofstream archive(a_Name, ios::binary);
    if (!archive) {
        cout << "Ошибка создания архива" << endl;
        return;
    }

    for (int i = 0; i < N; i++) {
        char Name[100];
        cout << "Введите имя файла " << i + 1 << ": ";
        cin >> Name;

        ifstream FILE(Name, ios::binary);
        if (!FILE) {
            cout << "Ошибка открытия файла " << Name << endl;
            archive.close();
            return;
        }

        vector<int> d;
        int X;
        while (FILE.read((char*)&X, sizeof(int))) {
            d.push_back(X);
        }
        FILE.close();

        int cnt = d.size();
        archive.write((char*)&cnt, sizeof(int));   // записываем размер

        for (int j = 0; j < cnt; j++) {
            archive.write((char*)&d[j], sizeof(int)); // записываем элементы
        }
    }

    archive.close();
    cout << "Задача 3 выполнена. Архив создан." << endl;
}

int read_number(const std::string& S, size_t& pos, int result_number) {//чтение числа
    using namespace std;
    if (!(S[pos] >= '0' && S[pos] <= '9')) //если текущий символ не цифра (значит число закончилось)
        return result_number; //возвращаем уже собранное значение

    int number;
    if (S[pos] == '0') number = 0; //преобразуем символ строки в число
    else if (S[pos] == '1') number = 1;
    else if (S[pos] == '2') number = 2;
    else if (S[pos] == '3') number = 3;
    else if (S[pos] == '4') number = 4;
    else if (S[pos] == '5') number = 5;
    else if (S[pos] == '6') number = 6;
    else if (S[pos] == '7') number = 7;
    else if (S[pos] == '8') number = 8;
    else number = 9;

    pos++;
    return read_number(S, pos, result_number * 10 + number);
}

int exp_eval(const std::string& S, size_t& pos); //нужны чтобы не было ошибки у Visial Studio(чтобы были найдены индификаторы)   
int params(const std::string& S, size_t& pos, int current, char func);

int exp_eval(const std::string& S, size_t& pos) { //строка с выражением(введенным); текущая позиция в строке(показывает какой символ сейчас обрабатывается)
    using namespace std;
    if ((S[pos] >= '0' && S[pos] <= '9') || (S[pos] == '-' && S[pos + 1] >= '0' && S[pos + 1] <= '9')) { //если тек символ это цифра от 0 до 9 или это отрицательное число от 0 до 9
        int sign = 1; //определяем знак числа
        if (S[pos] == '-') {
            sign = -1; //запоминаем знак
            pos++;//сдвигаем позицию, чтобы дальше чистать цифры, а не минус
        }
        int number = read_number(S, pos, 0);
        return sign * number;
    }

    char letter = S[pos];   // иначе это 'M' или 'm'
    pos += 2;             // пропускаем M( или m(

    int first = exp_eval(S, pos); //читаем выражение
    int result = params(S, pos, first, letter);

    pos++; // ')'
    return result;
}


int params(const std::string& S, size_t& pos, int res, char letter){ // разбор параметров
    using namespace std;
    if (S[pos] == ')')
        return res;

    pos++; // пропускаем запятую 

    int next = exp_eval(S, pos); //читаем след аргумент: число, M/m

    if (letter == 'M') {
        res = max(res, next);
    }
    else {
        res = min(res, next);
    }
    return params(S, pos, res, letter); //переходим к след запятой или скобке
}

void task4() {
    using namespace std;
    string X;
    cout << "Введите выражение без пробелов M(...,m(...)): ";
    cin >> X;

    size_t pos = 0;
    cout << "Значение выражения: " << exp_eval(X, pos) << endl;
}

int main()
{
    using namespace std;
    setlocale(LC_ALL, "ru");
    int choice;
    do {
        cout << "\n------МЕНЮ-------\n";
        cout << "1. Создать бинарный файл\n";
        cout << "2. Просмотреть бинарный файл\n";
        cout << "3. Просмотреть бинарный файл-АРХИВ\n";
        cout << "4. Задача 1\n";
        cout << "5. Задача 2\n";
        cout << "6. Задача 3\n";
        cout << "7. Задача 4\n";
        cout << "0. Выход\n";
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            create_file();
            break;
        case 2:
            view_file();
            break;
        case 3:
            view_archive();
            break;
        case 4:
            task1();   
            break;
        case 5:
            task2();
            break;
        case 6:
            task3();
            break;
        case 7:
            task4();
            break;
        case 0:
            cout << "Выход." << endl;
            break;
        default:
            cout << "Неверный пункт меню!" << endl;
        }
    } while (choice != 0);

    return 0;
}