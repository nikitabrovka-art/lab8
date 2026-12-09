#include <iostream>
#include <windows.h>
#include "conference_program.h"
#include "file_reader.h"
#include "filter.h"
#include "sort.h"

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
    cout << "Группа: 26Пинж" << endl << endl;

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
    cout << "3 - Отсортировать список докладов" << endl;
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
    else if (choice == 3)
    {
        void (*sort_funcs[2])(conference_report * [], int, int (*)(conference_report*, conference_report*)) = {
            heap_sort,
            merge_sort
        };
        int (*cmp_funcs[2])(conference_report*, conference_report*) = {
            cmp_by_duration_desc,
            cmp_by_author_and_topic_asc
        };

        int sort_choice, cmp_choice;

        cout << "Выберите метод сортировки:" << endl;
        cout << "1 - Пирамидальная сортировка (Heap sort)" << endl;
        cout << "2 - Сортировка слиянием (Merge sort)" << endl;
        cout << "Ваш выбор: ";
        cin >> sort_choice;
        cout << endl;

        cout << "Выберите критерий сортировки:" << endl;
        cout << "1 - По убыванию длительности доклада" << endl;
        cout << "2 - По возрастанию фамилии автора, а внутри одного автора по возрастанию темы" << endl;
        cout << "Ваш выбор: ";
        cin >> cmp_choice;
        cout << endl;

        if ((sort_choice == 1 || sort_choice == 2) && (cmp_choice == 1 || cmp_choice == 2))
        {
            sort_funcs[sort_choice - 1](reports, size, cmp_funcs[cmp_choice - 1]);

            cout << "***** Отсортированный список докладов *****" << endl << endl;
            for (int i = 0; i < size; i++)
            {
                output(reports[i]);
            }
        }
        else
        {
            cout << "Неверный выбор сортировки!" << endl;
        }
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