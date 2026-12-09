#include "init_structs.h"

void initStructs(B_TREE *tree, AIRPORT_LIST *airports, char *fName)
{
    FILE *f = fopen(fName, "r");
    if (!f) {
        printf("Greska pri otvaranju fajla\n");
        return;
    }

    char buffer[500];
    fgets(buffer, sizeof(buffer), f);

    FLIGHT flight;

    while (createFlight(f, &flight)) {

        insert(tree, flight);

        addOrIncrementAirport(airports, flight.departureCode);
        addOrIncrementAirport(airports, flight.arrivalCode);
    }

    fclose(f);
}
