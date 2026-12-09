#include "b_tree.h"

B_TREE createBTree(int order)
{
    B_TREE tree;

    tree.order = order;
    tree.root = createBNode(order, 1);
    tree.height = 1;

    return tree;
}



void splitChild(B_NODE *parent, int index, int order)
{
    B_NODE *a = parent->children[index];

    //printf("ATANJE A: %d \n", a->n);

    // zaokruzeno na gornji cijeli broj
    int pivot = ((a->n)) / 2;


    B_NODE *b = createBNode(order, a->isLeaf);

    b->n = a->n - pivot - 1;
    for (int j = 0; j < b->n; j++)
    {
        b->keys[j] = a->keys[pivot + 1 + j];
    }

    if (!a->isLeaf)
    {
        for (int j = 0; j <= b->n; j++)
        {
            b->children[j] = a->children[pivot + 1 + j];
        }
    }

    a->n = pivot;

    for (int j = parent->n; j >= index + 1; j--)
    {
        parent->children[j + 1] = parent->children[j];
    }

    parent->children[index + 1] = b;

    for (int j = parent->n - 1; j >= index; j--)
    {
        parent->keys[j + 1] = parent->keys[j];
    }

    parent->keys[index] = a->keys[pivot];
    (parent->n)++;
}

void insertLogic(B_NODE *node, FLIGHT f, int order)
{
    int i = node->n - 1;

    if (node->isLeaf)
    {
        while (i >= 0 && f.durationInHours < node->keys[i].durationInHours)
        {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        node->keys[i + 1] = f;
        node->n++;
    }
    else
    {
        while (i >= 0 && f.durationInHours < node->keys[i].durationInHours)
        {
            i--;
        }
        i++;

        insertLogic(node->children[i], f, order);

        if (node->children[i]->n == order)
        {
            splitChild(node, i, order);

            if (f.durationInHours > node->keys[i].durationInHours)
                i++;
        }
    }
}


void insert(B_TREE *tree, FLIGHT f)
{
    B_NODE *root = tree->root;

    insertLogic(root, f, tree->order);

    if (root->n == tree->order)
    {
        B_NODE *newRoot = createBNode(tree->order, 0);
        tree->root = newRoot;
        newRoot->children[0] = root;

        splitChild(newRoot, 0, tree->order);

        (tree->height)++;
    }
}


//--------------------------------brisanje---------------------------------------------------------------------

void deleteFlight(B_TREE *tree, const char *flightNumber, AIRPORT_LIST *l)
{
    if (!tree->root) return;

    deleteDFS(tree, tree->root, flightNumber, l);

    if (tree->root->n == 0 && !tree->root->isLeaf)
    {
        B_NODE *old = tree->root;
        tree->root = tree->root->children[0];
        free(old);
        tree->height--;
    }
}

void deleteDFS(B_TREE *tree, B_NODE *node, const char *flightNumber, AIRPORT_LIST* l)
{
    int i = 0;

    while (i < node->n)
    {
        if (!node->isLeaf) {
            deleteDFS(tree, node->children[i], flightNumber, l);
        }

        if (strcmp(node->keys[i].flightNumber, flightNumber) == 0)
        {
            decrementAirportCounts(l, node->keys[i].departureCode, node->keys[i].arrivalCode);
            deleteAtSpot(tree, node, i);
            continue;
        }

        i++;
    }

    if (!node->isLeaf) {
        deleteDFS(tree, node->children[i], flightNumber, l);
    }
}

void deleteAtSpot(B_TREE *tree, B_NODE *node, int index)
{
    int minKeys = (tree->order - 1) / 2;

    if (node->isLeaf)
    {
        removeFromLeaf(node, index);
    }
    else
    {
        removeFromInternal(tree, node, index);
    }
}

void removeFromLeaf(B_NODE *node, int index)
{
    for (int i = index + 1; i < node->n; i++)
        node->keys[i - 1] = node->keys[i];

    node->n--;
}

void removeFromInternal(B_TREE *tree, B_NODE *node, int index)
{
    int minKeys = (tree->order - 1) / 2;
    B_NODE *left = node->children[index];
    B_NODE *right = node->children[index + 1];

    if (left->n > minKeys)
    {
        FLIGHT before = findBefore(left);
        node->keys[index] = before;
        deleteAtSpot(tree, left, left->n - 1);
    } else if (right->n > minKeys)
    {
        FLIGHT after = findAfter(right);
        node->keys[index] = after;
        deleteAtSpot(tree, right, 0);
    } else
    {
        mergeChildren(node, index, tree->order);
        deleteAtSpot(tree, left, minKeys);
    }
}

FLIGHT findBefore(B_NODE *node)
{
    while (!node->isLeaf) {
        node = node->children[node->n];
    }
    return node->keys[node->n - 1];
}

FLIGHT findAfter(B_NODE *node)
{
    while (!node->isLeaf) {
        node = node->children[0];
    }  
    return node->keys[0];
}

void mergeChildren(B_NODE *parent, int index, int order)
{
    int minKeys = (order - 1) / 2;

    B_NODE *left = parent->children[index];
    B_NODE *right = parent->children[index + 1];

    left->keys[minKeys] = parent->keys[index];

    for (int i = 0; i < right->n; i++) {
        left->keys[minKeys + 1 + i] = right->keys[i];
    }
        
    if (!left->isLeaf)
    {
        for (int i = 0; i <= right->n; i++) {
            left->children[minKeys + 1 + i] = right->children[i];
        }     
    }

    left->n += right->n + 1;

    for (int i = index + 1; i < parent->n; i++) {
        parent->keys[i - 1] = parent->keys[i];

    }

    for (int i = index + 2; i <= parent->n; i++) {
        parent->children[i - 1] = parent->children[i];
    }
        
    parent->n--;

    free(right->keys);
    free(right->children);
    free(right);
}
