#ifndef FILTER_BY_CODE_H
#define FILTER_BY_CODE_H

#include "structures.h"
#include "string.h"
#include "stdio.h"
#include "stdlib.h"

void printByCode(B_TREE *tree);
void filterByCode(B_NODE *node, const char *airportCode, int showDepartures);

#endif