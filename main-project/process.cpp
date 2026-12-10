#include "processing.h"

int get_duration_minutes(const conference_report* report)
{
    int start_total = report->start.hour * 60 + report->start.minute;
    int end_total = report->end.hour * 60 + report->end.minute;
    return end_total - start_total;
}

int process(conference_report* array[], int size)
{
    if (array == nullptr || size <= 0)
    {
        return 0;
    }

    int max_duration = get_duration_minutes(array[0]);
    for (int i = 1; i < size; i++)
    {
        int current_duration = get_duration_minutes(array[i]);
        if (current_duration > max_duration)
        {
            max_duration = current_duration;
        }
    }
    return max_duration;
}