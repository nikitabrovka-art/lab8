#include "sort.h"
#include <cstring>

int cmp_by_duration_desc(conference_report* a, conference_report* b)
{
    int dur_a = (a->end.hour * 60 + a->end.minute) - (a->start.hour * 60 + a->start.minute);
    int dur_b = (b->end.hour * 60 + b->end.minute) - (b->start.hour * 60 + b->start.minute);

    if (dur_a > dur_b) return -1;
    if (dur_a < dur_b) return 1;
    return 0;
}

int cmp_by_author_and_topic_asc(conference_report* a, conference_report* b)
{
    int res = strcmp(a->author.last_name, b->author.last_name);
    if (res != 0)
    {
        return res;
    }
    return strcmp(a->topic, b->topic);
}

void sift_down(conference_report* array[], int root, int bottom, int (*cmp)(conference_report* a, conference_report* b))
{
    int max_child;
    bool done = false;

    while ((root * 2 + 1 <= bottom) && (!done))
    {
        if (root * 2 + 1 == bottom)
        {
            max_child = root * 2 + 1;
        }
        else if (cmp(array[root * 2 + 1], array[root * 2 + 2]) > 0)
        {
            max_child = root * 2 + 1;
        }
        else
        {
            max_child = root * 2 + 2;
        }

        if (cmp(array[root], array[max_child]) < 0)
        {
            conference_report* temp = array[root];
            array[root] = array[max_child];
            array[max_child] = temp;
            root = max_child;
        }
        else
        {
            done = true;
        }
    }
}

void heap_sort(conference_report* array[], int size, int (*cmp)(conference_report* a, conference_report* b))
{
    for (int i = (size / 2) - 1; i >= 0; i--)
    {
        sift_down(array, i, size - 1, cmp);
    }

    for (int i = size - 1; i >= 1; i--)
    {
        conference_report* temp = array[0];
        array[0] = array[i];
        array[i] = temp;
        sift_down(array, 0, i - 1, cmp);
    }
}

void merge_sort_rec(conference_report* array[], int left, int right, int (*cmp)(conference_report* a, conference_report* b))
{
    if (left >= right) return;

    int mid = (left + right) / 2;
    merge_sort_rec(array, left, mid, cmp);
    merge_sort_rec(array, mid + 1, right, cmp);

    int i = left;
    int j = mid + 1;
    int k = 0;
    conference_report** temp = new conference_report * [right - left + 1];

    while (i <= mid && j <= right)
    {
        if (cmp(array[i], array[j]) <= 0)
        {
            temp[k] = array[i];
            i++;
        }
        else
        {
            temp[k] = array[j];
            j++;
        }
        k++;
    }

    while (i <= mid)
    {
        temp[k] = array[i];
        i++;
        k++;
    }

    while (j <= right)
    {
        temp[k] = array[j];
        j++;
        k++;
    }

    for (int p = 0; p < k; p++)
    {
        array[left + p] = temp[p];
    }

    delete[] temp;
}

void merge_sort(conference_report* array[], int size, int (*cmp)(conference_report* a, conference_report* b))
{
    if (size > 1)
    {
        merge_sort_rec(array, 0, size - 1, cmp);
    }
}