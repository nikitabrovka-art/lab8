#include "filter.h"
#include <cstring>

conference_report** filter(
    conference_report* array[],
    int size,
    bool (*check)(conference_report* element),
    int& result_size)
{
    conference_report** result = new conference_report * [size];
    result_size = 0;

    for (int i = 0; i < size; i++)
    {
        if (check(array[i]))
        {
            result[result_size] = array[i];
            result_size++;
        }
    }

    return result;
}

bool check_by_author(conference_report* element)
{
    if (strcmp(element->author.last_name, "Иванов") == 0 &&
        strcmp(element->author.first_name, "Иван") == 0 &&
        strcmp(element->author.middle_name, "Иванович") == 0)
    {
        return true;
    }
    return false;
}

bool check_by_duration(conference_report* element)
{
    int start_min = element->start.hour * 60 + element->start.minute;
    int end_min = element->end.hour * 60 + element->end.minute;

    if ((end_min - start_min) > 15)
    {
        return true;
    }
    return false;
}