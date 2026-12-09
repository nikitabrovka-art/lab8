#ifndef FILTER_H
#define FILTER_H

#include "conference_program.h"

conference_report** filter(
    conference_report* array[],
    int size,
    bool (*check)(conference_report* element),
    int& result_size
);

bool check_by_author(conference_report* element);
bool check_by_duration(conference_report* element);

#endif