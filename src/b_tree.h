#ifndef B_TREE_H
#define B_TREE_H

#include "node.h"
#include "string.h"
#include "airport_stat.h"

B_TREE createBTree(int order);
void splitChild(B_NODE *parent, int index, int order);
void insertLogic(B_NODE *node, FLIGHT f, int order);
void insert(B_TREE *tree, FLIGHT f);
//brisanje
void deleteFlight(B_TREE *tree, const char *flightNumber, AIRPORT_LIST* l);
void deleteDFS(B_TREE *tree, B_NODE *node, const char *flightNumber, AIRPORT_LIST *l);
void deleteAtSpot(B_TREE *tree, B_NODE *node, int idx);
void removeFromLeaf(B_NODE *node, int idx);
void removeFromInternal(B_TREE *tree, B_NODE *node, int idx);
FLIGHT findBefore(B_NODE *node);
FLIGHT findAfter(B_NODE *node);
void mergeChildren(B_NODE *parent, int idx, int order);



#endif