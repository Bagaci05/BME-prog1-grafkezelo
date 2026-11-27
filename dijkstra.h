#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graf.h"

typedef struct dijkstraTable{
    int csucsId;
    double cost;
    int isLocked;
    int prev;
}dijkstraTable;  

int indexOf(dijkstraTable* dt, int len, int nodeId);
dijkstraTable *dijkstra(const Graf *srcGraf, int startId);
void printDijkstra(const dijkstraTable* dt, int len);
void printRoute(const dijkstraTable* dt, int len, int dest);
#endif
