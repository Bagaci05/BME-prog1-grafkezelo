#ifndef FILEIO_H
#define FILEIO_H

#include "graf.h"
#include "dijkstra.h"
Graf *grafBeolvas(const char *fajlnev);

int graphToFile(char *filename, Graf *g);
int dijkstraToFile(char *filename, dijkstraTable* dt, int len);

#endif
