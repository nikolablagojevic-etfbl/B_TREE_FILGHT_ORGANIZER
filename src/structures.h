#ifndef STRUCTURES_H
#define STRUCTURES_H

typedef struct flight {

    char departureAirport[50];
    char arrivalAirport[50];
    char departureCode[5];
    char arrivalCode[5];
    char departureCity[20];
    char arrivalCity[20];
    char departureCountry[30];
    char arrivalCountry[30];
    char airlineName[30];
    char flightNumber[10];
    double durationInHours;

} FLIGHT;

typedef struct bNode {
    int n;
    int isLeaf;
    FLIGHT* keys;
    struct bNode** children;
} B_NODE;

typedef struct bTree {
    int order;
    int height;
    B_NODE* root;
} B_TREE;

typedef struct airportStat {
    char code[5];
    int count;
} AIRPORT_STAT;

typedef struct airportList {
    AIRPORT_STAT *arr;
    int size;
    int capacity;
} AIRPORT_LIST;

#endif
