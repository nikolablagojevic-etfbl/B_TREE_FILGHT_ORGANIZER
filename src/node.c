#include "node.h"

int createFlight(FILE *f, FLIGHT* flight)
{
    int read = fscanf(
        f,
        " %50[^,],%50[^,],%5[^,],%5[^,],%20[^,],%20[^,],%30[^,],%30[^,],%30[^,],%10[^,],%lf",
        flight->departureAirport,
        flight->arrivalAirport,
        flight->departureCode,
        flight->arrivalCode,
        flight->departureCity,
        flight->arrivalCity,
        flight->departureCountry,
        flight->arrivalCountry,
        flight->airlineName,
        flight->flightNumber,
        &flight->durationInHours
    );

    fscanf(f, "%*[\n]");

    return read == 11;
}



B_NODE* createBNode(int order, int isLeaf) {
    B_NODE* node = (B_NODE*) malloc(sizeof(B_NODE));
    node->n = 0;
    node->isLeaf = isLeaf;

    node->keys = (FLIGHT*) malloc(sizeof(FLIGHT) * order);
    node->children = (B_NODE**) malloc(sizeof(B_NODE*) * (order+1));

    for(int i = 0; i < order; i++) {
        node->children[i] = NULL;
    }

    return node;
}



