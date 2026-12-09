#ifndef CONFERENCE_PROGRAM_H
#define CONFERENCE_PROGRAM_H

#include "constants.h"

struct time_info
{
    int hour;
    int minute;
};

struct person
{
    char last_name[MAX_STRING_SIZE];
    char first_name[MAX_STRING_SIZE];
    char middle_name[MAX_STRING_SIZE];
};

struct conference_report
{
    time_info start;
    time_info end;
    person author;
    char topic[MAX_STRING_SIZE];
};

#endif
