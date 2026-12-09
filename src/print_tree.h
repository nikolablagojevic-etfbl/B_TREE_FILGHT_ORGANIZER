#ifndef PRINT_TREE_H
#define PRINT_TREE_H

#include "string.h"
#include <stdlib.h>
#include <Stdio.h>
#include "structures.h"


typedef struct listNode {
    B_NODE* node;
    int level;
    int size;
    int childSize;
    int padding_left;
    int padding_right;
    char* nodeStr;
    struct listNode *parent;
    struct listNode *next;
    struct listNode *prev;
} L_NODE;

typedef struct list {
    L_NODE* head;
    L_NODE* tail;
} LIST;


LIST* createList();
L_NODE* createNode(int order, B_NODE* node, int level, L_NODE* parent);
void printNode(char* string, B_NODE* node);

void add(LIST* l, B_NODE* node, int level, int order, L_NODE* parent);
void updateSizes(LIST* l);
void enlistTree(B_TREE* tree, LIST* l);
void printTree(B_TREE* tree, char* fName);
void deleteList(LIST* l);


#endif
