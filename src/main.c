#include "stdio.h"
#include "stdlib.h"
#include "b_tree.h"
#include "init_structs.h"
#include "print_tree.h"
#include "airport_stat.h"
#include "filter_by_code.h"
#include "string.h"

// Koristeni izvori za inspiraciju oko algoritma za umetanje i uklanjanje iz stabla:
// 1)https://www.math.umd.edu/~immortal/CMSC420/notes/btrees.pdf
// 2)https://www.geeksforgeeks.org/dsa/introduction-of-b-tree-2/
// 3)https://www.geeksforgeeks.org/dsa/insert-operation-in-b-tree/
// 4)https://www.geeksforgeeks.org/dsa/delete-operation-in-b-tree/
// 5)https://www.programiz.com/dsa/b-tree

int main() {

    int treeOrder;
    printf("Unesite red stabla (min je 3): ");
    do {
    scanf("%d", &treeOrder);
    } while(treeOrder < 3);

    B_TREE tree = createBTree(treeOrder);
    AIRPORT_LIST airportList = initAirportList();

    char buffer[30];
    char fileName[50] = "../input/";

    printf("Unesite ime fajla za ucitavanje: \n");
    scanf("%s", buffer);

    strcat(fileName, buffer);

    initStructs(&tree, &airportList, fileName);

    

    int option;

    do {

    printf("Unesite jednu od sljedecih opcija \n");
    printf("1: Ispisi Stablo \n");
    printf("2: Ukloni let \n");
    printf("3: Top k aerodroma po broju letova\n");
    printf("4: Pretraga odlaska i dolazaka za odabrani aerodrom \n");
    printf("5: Izadji \n");

    scanf("%d", &option);

    if(option == 1) {
        printTree(&tree, "../output/output.txt");
    } else if(option == 2) {
        char fNumber[10];
        printf("Unesite broj leta: ");
        scanf("%10s", fNumber);
        deleteFlight(&tree, fNumber, &airportList);
    } else if(option == 3) {
        selectionSortAirports(airportList.arr, airportList.size);
        int k;
        printf("Unesite cijeli broj veci od 0 da biste vidjeli top k aerodroma po broju letova \n");
        scanf("%d", &k);
        printf("Top %d aerodroma sa najmanjim brojem letova: \n", k);
        for(int i = 0; i < k; i++) {
            printf("%s ", airportList.arr[i].code);
        }
        printf("\n");
        printf("Top %d aerodroma sa najvecim brojem letova: \n", k);
        for(int i = airportList.size-1, count = 0; count < k; i--, count++) {
            printf("%s ", airportList.arr[i].code);
        }
        printf("\n");
    } else if(option == 4) {
        printByCode(&tree);
    }

    } while(option > 0 && option < 5);


}