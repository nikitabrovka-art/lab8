#ifndef SORT_H
#define SORT_H

#include "conference_program.h"

void heap_sort(conference_report* array[], int size, int (*cmp)(conference_report* a, conference_report* b));
void merge_sort(conference_report* array[], int size, int (*cmp)(conference_report* a, conference_report* b));

int cmp_by_duration_desc(conference_report* a, conference_report* b);
int cmp_by_author_and_topic_asc(conference_report* a, conference_report* b);

#endif
