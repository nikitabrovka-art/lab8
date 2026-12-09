#include <iostream>
#include <windows.h>
#include "conference_program.h"
#include "file_reader.h"

using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "Лабораторная работа №8. GIT" << endl;
    cout << "Вариант №2. Программа конференции" << endl;
    cout << "Автор: Бровка Никита" << endl << endl;

    conference_report* reports[MAX_FILE_ROWS_COUNT];
    int size = 0;

    if (!read("data.txt", reports, size))
    {
        cout << "Ошибка открытия файла data.txt!" << endl;
        return 1;
    }

    for (int i = 0; i < size; i++)
    {
        delete reports[i];
    }

    return 0;
}