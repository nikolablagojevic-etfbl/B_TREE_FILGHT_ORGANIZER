#include "airport_stat.h"

AIRPORT_LIST initAirportList()
{
    AIRPORT_LIST list;
    list.capacity = 2;
    list.size = 0;
    list.arr = (AIRPORT_STAT*) malloc(list.capacity * sizeof(AIRPORT_STAT));

    return list;
}

void addOrIncrementAirport(AIRPORT_LIST *list, const char *code)
{
    for (int i = 0; i < list->size; i++) {
        if (strcmp(list->arr[i].code, code) == 0) {
            list->arr[i].count++;
            return;
        }
    }

    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->arr = (AIRPORT_STAT*) realloc(list->arr, list->capacity * sizeof(AIRPORT_STAT));
    }

    int index = list->size;

    (list->arr)[index].code[0] = '\0';
    strcpy((list->arr)[list->size].code, code);
    (list->arr)[list->size].count = 1;
    (list->size)++;
}

void selectionSortAirports(AIRPORT_STAT *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (a[j].count < a[minIndex].count) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            AIRPORT_STAT temp = a[i];
            a[i] = a[minIndex];
            a[minIndex] = temp;
        }
    }
}

void decrementAirportCounts(AIRPORT_LIST *airportList, const char *depCode, const char *arrCode) {
    for (int i = 0; i < airportList->size; i++) {
        if (strcmp(airportList->arr[i].code, depCode) == 0) {
            airportList->arr[i].count--;
            if (airportList->arr[i].count < 0) {
                airportList->arr[i].count = 0; 
            }
        }
        if (strcmp(airportList->arr[i].code, arrCode) == 0) {
            airportList->arr[i].count--;
            if (airportList->arr[i].count < 0) {
                airportList->arr[i].count = 0;
            }
        }

        if(airportList->arr[i].count == 0) {
            airportList->arr[i] = airportList->arr[airportList->size-1];
            (airportList->size)--;
        }

    }
}
