#include <iostream>
#include <windows.h>
#include "conference_program.h"
#include "file_reader.h"

using namespace std;

void output(conference_report* report)
{
    if (report->start.hour < 10) cout << "0";
    cout << report->start.hour << ":";
    if (report->start.minute < 10) cout << "0";
    cout << report->start.minute << " - ";

    if (report->end.hour < 10) cout << "0";
    cout << report->end.hour << ":";
    if (report->end.minute < 10) cout << "0";
    cout << report->end.minute << " | ";

    cout << report->author.last_name << " "
        << report->author.first_name << " "
        << report->author.middle_name << " | "
        << report->topic << endl;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "Лабораторная работа №8. GIT" << endl;
    cout << "Вариант №2. Программа конференции" << endl;
    cout << "Автор: Бровка Никита" << endl;
    cout << "Группа 26Пинж" << endl << endl;

    conference_report* reports[MAX_FILE_ROWS_COUNT];
    int size = 0;

    if (!read("data.txt", reports, size))
    {
        cout << "Ошибка открытия файла data.txt!" << endl;
        return 1;
    }

    cout << "***** Все доклады конференции *****" << endl << endl;
    for (int i = 0; i < size; i++)
    {
        output(reports[i]);
    }

    for (int i = 0; i < size; i++)
    {
        delete reports[i];
    }

    return 0;
}