#include "print_tree.h"

LIST *createList()
{
    LIST *l = (LIST *)malloc(sizeof(LIST));
    l->head = l->tail = NULL;
    return l;
}

L_NODE* createNode(int order, B_NODE* node, int level, L_NODE* parent) {
    int maxSize = 6*order + 10;

    L_NODE *l = (L_NODE*) malloc(sizeof(L_NODE));

    l->node = node;
    l->level = level;
    l->childSize = 0;
    l->padding_left = 0;
    l->padding_right = 0;
    l->nodeStr = (char*) calloc(maxSize, sizeof(char));
    l->parent = parent;
    l->prev = l->next = NULL;
    printNode(l->nodeStr, node);

    return l;
}

void add(LIST* l, B_NODE* node, int level, int order, L_NODE* parent) {
    L_NODE* l_node = createNode(order, node, level, parent);

    if(!l->head) {
        l->head = l->tail = l_node;
    } else {
        l->tail->next = l_node;
        l_node->prev = l->tail;
        l->tail = l_node;
    }

    return;
}

void printNode(char* string, B_NODE* node) {
    if(node == NULL || node->n == 0) {
        return;
    }

    string[0] = '(';
    char buffer[10];
    for(int i = 0; i < node->n; i++) {
        sprintf(buffer, "[%.1lf]", node->keys[i].durationInHours);
        strcat(string, buffer);
    }
    int len = strlen(string);
    string[len] = ')';
    string[len+1] = ' ';
    string[len+2] = '\0';
    
    return;
}

void updateSizes(LIST* l) {
    if(!l->head) {
        printf("Greska, nema nista u listi \n");
        return;
    }

    L_NODE* iterator = l->tail;
    int lastLevel = iterator->level;

    while(iterator != NULL && iterator->parent != NULL) {
        if(iterator->level != lastLevel) {
            int size = iterator->childSize - strlen(iterator->nodeStr);
            iterator->padding_left += size/2;
            iterator->padding_right += size/2;
        }

        if(iterator->prev->level == iterator->level && iterator->prev->parent != iterator->parent) {
            iterator->padding_left += 5/2;
            //iterator->parent->padding_left += 5/2;
        }

        iterator->parent->childSize += strlen(iterator->nodeStr) + iterator->padding_left + iterator->padding_right;

        iterator = iterator->prev;
    }

    iterator->padding_left = iterator->padding_right = (iterator->childSize - strlen(iterator->nodeStr))/2;


    return;

}

void enlistTree(B_TREE* tree, LIST* l) {
    add(l, tree->root, 0, tree->order, NULL);

    L_NODE* iterator = l->head;
    int level = 0;

    while(iterator != NULL && iterator->node->isLeaf != 1) {
        for(int i = 0; i <= iterator->node->n; i++) {
            add(l, iterator->node->children[i], iterator->level+1, tree->order, iterator);
        }
        iterator = iterator->next;
    }

    return;
}

void printTree(B_TREE* tree, char* fName) {
    LIST *l = createList();

    FILE *f = fopen(fName, "w");

    enlistTree(tree, l);

    updateSizes(l);


    L_NODE* iterator = l->head;

    while(iterator != NULL) {
        for(int i = 0; i < iterator->padding_left; i++) {
            fprintf(f, " ");
        }
        f, fprintf(f, "%s", iterator->nodeStr);
        for(int i = 0; i < iterator->padding_right; i++) {
            fprintf(f, " ");
        }
        if(iterator->next == NULL || iterator->level != iterator->next->level) {
            fprintf(f, "\n");
        }

        iterator = iterator->next;
    }

    fclose(f);

    printf("Ispis je ispisan u output.txt fajlu! \n");

    deleteList(l);


}

void deleteList(LIST* l) {

    if(l == NULL) {
        return;
    }

    L_NODE* iterator;
    iterator = l->head;

    while(iterator!=NULL) {
        free(iterator->nodeStr);
        L_NODE* temp = iterator;
        iterator = iterator->next;
        free(temp);
    }
}