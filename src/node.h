#ifndef NODE_H
#define NODE_H

#include <stdlib.h>
#include <stdio.h>
#include "structures.h"


int createFlight(FILE *f, FLIGHT* flight);
B_NODE* createBNode(int order, int isLeaf);


#endif