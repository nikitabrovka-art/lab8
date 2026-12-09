#include "file_reader.h"
#include <fstream>

using namespace std;

bool read(const char* file_name, conference_report* array[], int& size)
{
    ifstream file(file_name);
    if (!file.is_open())
    {
        return false;
    }

    size = 0;
    char colon;
    char space;
    int h, m;

    while (file >> h >> colon >> m)
    {
        conference_report* item = new conference_report;
        item->start.hour = h;
        item->start.minute = m;

        file >> item->end.hour >> colon >> item->end.minute;

        file >> item->author.last_name;
        file >> item->author.first_name;
        file >> item->author.middle_name;

        file.get(space);
        file.getline(item->topic, MAX_STRING_SIZE);

        array[size] = item;
        size++;
    }

    file.close();
    return true;
}