#include "filter_by_code.h"

void filterByCode(B_NODE *node, const char *airportCode, int showDepartures)
{
    if (!node) return;

    int i;
    
    if (!node->isLeaf) {
        for (i = node->n; i >= 0; i--) {
            filterByCode(node->children[i], airportCode, showDepartures);
            if (i > 0) {
                FLIGHT f = node->keys[i - 1];
                if ((showDepartures && strcmp(f.departureCode, airportCode) == 0) ||
                    (!showDepartures && strcmp(f.arrivalCode, airportCode) == 0)) {
                    printf("%s -> %s (%s-%s) %.2lfh\n",
                           f.airlineName, f.flightNumber,
                           f.departureCity, f.arrivalCity,
                           f.durationInHours);
                }
            }
        }
    } else {
        for (i = node->n - 1; i >= 0; i--) {
            FLIGHT f = node->keys[i];
            if ((showDepartures && strcmp(f.departureCode, airportCode) == 0) ||
                (!showDepartures && strcmp(f.arrivalCode, airportCode) == 0)) {
                printf("%s -> %s (%s-%s) %.2lfh\n",
                       f.airlineName, f.flightNumber,
                       f.departureCity, f.arrivalCity,
                       f.durationInHours);
            }
        }
    }
}

void printByCode(B_TREE *tree)
{
    if (!tree || !tree->root) {
        printf("B-tree is empty.\n");
        return;
    }

    char code[5];
    printf("Unesite kod aerodroma: ");
    scanf("%4s", code);

    printf("\nOdlasci sa aerodroma %s (po duzini leta opadajuce):\n", code);
    filterByCode(tree->root, code, 1);

    printf("\nDolazci na aerodrom %s (po duzini leta opadajuce):\n", code);
    filterByCode(tree->root, code, 0);
    printf("\n");

}
