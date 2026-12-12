# B-Tree Flight Organizer
 
A console application in C that loads flight records from a CSV file into a **B-tree of configurable order**, keyed on flight duration. On top of the tree it provides a text visualization, deletion by flight number, airport traffic statistics and per-airport departure/arrival queries.
 
Everything is implemented from scratch in plain C with manual memory management: the B-tree, the tree printer and the dynamic airport list. No external libraries are used.
 
> **Note:** The program's console prompts and the accompanying report (`Izvještaj.docx`) are in Serbian. This README explains everything in English.
 
---
 
## Features
 
| Option | What it does |
|---|---|
| **1 – Print tree** | Writes a level-by-level, centered drawing of the B-tree to `output/output.txt` |
| **2 – Delete flight** | Removes every flight with the given flight number and updates the airport statistics |
| **3 – Top-k airports** | Lists the *k* airports with the fewest and the most flights (departures + arrivals) |
| **4 – Airport lookup** | For an airport code, lists all departures and arrivals sorted by duration, longest first |
| **5 – Exit** | |
 
## How it works
 
### B-tree (`b_tree.c`)
- **Key:** `durationInHours` (a `double`). Duplicate keys are allowed, since many flights share the same duration.
- **Order:** chosen by the user at startup (minimum 3). Each node can hold up to `order - 1` keys and `order` children.
- **Insertion:** the flight is inserted recursively into the correct leaf. If a child overflows on the way back up, it is split around its median key and the median moves up into the parent. If the root overflows, a new root is created and the tree grows in height.
- **Deletion by flight number:** the tree is ordered by duration, not by flight number, so deletion first does a depth-first search over the whole tree to find matching flights.
  - A match in a leaf is removed directly.
  - A match in an internal node is replaced by its in-order predecessor or successor, taken from whichever child has more than the minimum number of keys. If neither child does, the two children are merged with the separating key and the deletion continues in the merged node.
  - If the root ends up empty, the tree shrinks by one level.
 
### Tree visualization (`print_tree.c`)
The tree is flattened breadth-first into a doubly linked list of nodes that records each node's level and parent. The list is then walked backwards, from the leaves up, to compute how much horizontal space each subtree needs. Every parent is centered above its children, and sibling groups that belong to different parents are separated by extra spacing. Example output with order 3:
 
```
                                                    ([3.0])
                 ([1.5][3.0][3.0])                                       ([3.0][3.0][3.0])
([1.5][1.5]) ([1.5][2.5]) ([3.0][3.0]) ([3.0][3.0])   ([3.0][3.0]) ([3.0][3.0]) ([3.0][3.0]) ([3.0][13.0][13.0])
```
 
Each `( … )` is one node, and each `[x]` is one key (a flight duration in hours). Wide trees are easiest to read in an editor with line wrapping turned off.
 
### Airport statistics (`airport_stat.c`)
A dynamic array that doubles in capacity when full keeps a flight count per airport code. Every loaded flight increments the counts of both its departure and arrival airports. Deletions decrement them, and an airport is removed once its count reaches zero. For the top-k query the array is sorted with selection sort.
 
### Airport lookup (`filter_by_code.c`)
A **reverse in-order traversal** of the B-tree (right to left) visits flights from the longest duration to the shortest. This produces the sorted departure and arrival lists without a separate sorting step.
 
## Project structure
 
```
src/
  main.c             – menu loop and user input
  structures.h       – FLIGHT, B_NODE, B_TREE, AIRPORT_STAT, AIRPORT_LIST
  b_tree.c/.h        – creation, insertion, splitting, deletion, merging
  node.c/.h          – node allocation and CSV record parsing
  init_structs.c/.h  – loads the CSV into the tree and the airport list
  print_tree.c/.h    – text visualization of the tree
  airport_stat.c/.h  – per-airport flight counters and sorting
  filter_by_code.c/.h– departures/arrivals for a given airport
input/               – sample datasets (flights.csv, flights2.csv, flights3.csv)
output/output.txt    – tree drawing written by option 1
```
 
## Input format
 
A CSV file with a header row and these 11 comma-separated columns:
 
```
departureAirport,arrivalAirport,departureCode,arrivalCode,departureCity,arrivalCity,departureCountry,arrivalCountry,airlineName,flightNumber,durationInHours
John F. Kennedy International,Hartsfield-Jackson Atlanta,JFK,ATL,New York,Atlanta,USA,USA,Delta Air Lines,DL3734,1.5
```
 
## Building and running
 
The program reads from `../input/` and writes to `../output/`, so it has to be run from the `bin/` directory.
 
```bash
mkdir -p bin
gcc -Wall src/*.c -o bin/main
cd bin
./main
```
 
On Windows, the included VS Code build task (`.vscode/tasks.json`) compiles all sources into `bin/` with MinGW.
 
Example session:
 
```
Unesite red stabla (min je 3): 5          # tree order
Unesite ime fajla za ucitavanje:           # input file name
flights.csv
1                                          # print the tree to output/output.txt
4                                          # airport lookup
Unesite kod aerodroma: JFK
```
 
## Limitations
 
- Input is assumed to be well-formed. Field lengths are bounded by the fixed-size buffers in `structures.h`.
- Deletion by flight number has to search the whole tree (O(n)), because the tree is keyed on duration.
- Leaf underflow after a deletion is not rebalanced through sibling borrowing. The tree stays correctly ordered, but leaves may hold fewer than the minimum number of keys.
 
## References
 
The insertion and deletion algorithms were based on:
1. [B-Trees – CMSC420 notes, University of Maryland](https://www.math.umd.edu/~immortal/CMSC420/notes/btrees.pdf)
2. [Introduction of B-Tree – GeeksforGeeks](https://www.geeksforgeeks.org/dsa/introduction-of-b-tree-2/)
3. [Insert Operation in B-Tree – GeeksforGeeks](https://www.geeksforgeeks.org/dsa/insert-operation-in-b-tree/)
4. [Delete Operation in B-Tree – GeeksforGeeks](https://www.geeksforgeeks.org/dsa/delete-operation-in-b-tree/)
5. [B-tree – Programiz](https://www.programiz.com/dsa/b-tree)
 
---
 
**Author:** Nikola Blagojević, Faculty of Electrical Engineering, University of Banja Luka
 
*Developed as a university course project. Shared for portfolio and application review only; please do not reuse it as a solution for coursework.*
