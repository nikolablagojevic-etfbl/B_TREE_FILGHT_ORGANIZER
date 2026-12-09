#ifndef AIRPORT_STAT_H
#define AIRPORT_STAT_H

#include "structures.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"

AIRPORT_LIST initAirportList();
void addOrIncrementAirport(AIRPORT_LIST *list, const char *code);
void selectionSortAirports(AIRPORT_STAT *a, int n);
void decrementAirportCounts(AIRPORT_LIST *airportList, const char *depCode, const char *arrCode);



#endif