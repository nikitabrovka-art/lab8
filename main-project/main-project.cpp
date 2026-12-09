#include <iostream>
#include <windows.h>
#include "conference_program.h"
#include "file_reader.h"
#include "filter.h"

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
    cout << endl;

    cout << "Выберите действие:" << endl;
    cout << "1 - Вывести все доклады Иванова Ивана Ивановича" << endl;
    cout << "2 - Вывести все доклады длительностью больше 15 минут" << endl;
    cout << "Ваш выбор: ";

    int choice;
    cin >> choice;
    cout << endl;

    if (choice == 1 || choice == 2)
    {
        bool (*check_func)(conference_report*) = NULL;

        if (choice == 1)
        {
            check_func = check_by_author;
            cout << "***** Доклады Иванова Ивана Ивановича *****" << endl << endl;
        }
        else
        {
            check_func = check_by_duration;
            cout << "***** Доклады длительностью больше 15 минут *****" << endl << endl;
        }

        int filtered_size = 0;
        conference_report** filtered = filter(reports, size, check_func, filtered_size);

        for (int i = 0; i < filtered_size; i++)
        {
            output(filtered[i]);
        }

        delete[] filtered;
    }
    else
    {
        cout << "Неверный пункт меню!" << endl;
    }

    for (int i = 0; i < size; i++)
    {
        delete reports[i];
    }

    return 0;
}