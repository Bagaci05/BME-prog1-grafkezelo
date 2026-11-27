#include <stdio.h>
#include <stdlib.h>
#include "graf.h"
#include "dijkstra.h"
#include <float.h>

int indexOf(dijkstraTable* dt, int len, int nodeId){
    for(int i=0; i<len; i++){
        if(dt[i].csucsId == nodeId){
            return i;
        }
    }
    return -1;
}

dijkstraTable *dijkstra(const Graf *srcGraf, int startId){
   //Belenetek ellenőrzése 
    if(srcGraf == NULL){
        return NULL;
    }
    if(srcGraf->csucsCnt <=0){
        return NULL;
    }
    if(csucsFind(srcGraf, startId) == NULL){
        return NULL;
    }
    
    //VIsszatérési dijkstratable lefoglalása és inicializálása. Ez tartalmazza hogy a kezdőcsúcstól a cél csúcsig mik a költésgek

    dijkstraTable* dt = malloc( srcGraf->csucsCnt * sizeof(dijkstraTable));
    if(dt == NULL){
        return NULL;
    }
    int len = srcGraf->csucsCnt;


    Csucs* a = srcGraf->csucsok ;
    for (int i = 0; a != NULL; i++){
        dt[i].csucsId = a->id;
        dt[i].cost = DBL_MAX;
        dt[i].isLocked= 0;
        dt[i].prev = -1;
        a = a->kov;
    }
    //Első csúcs beállítása
    int startNodeInd = indexOf(dt, len, startId);
    dt[startNodeInd].cost = 0;


    //A fő függvény
    while(1){
        int minIndex = -1;
        double mincost = DBL_MAX;
        
        for(int i = 0;i<len;i++){
            if(dt[i].isLocked == 0 && dt[i].cost < mincost){
                mincost = dt[i].cost;
                minIndex = i;
            }
        }


        if(minIndex == -1){
            break;
        }

        int aktualisId = dt[minIndex].csucsId;
        dt[minIndex].isLocked = 1;
        
        Csucs* aktualis = csucsFind(srcGraf, aktualisId);
        if(aktualis == NULL){
            free(dt);
            return NULL;
        }

        El* vEl = aktualis->szomszedok;
        while (vEl != NULL){
            int celIndex = indexOf(dt, len, vEl->cel);
            if(celIndex == -1){
                free(dt);
                return NULL;
            }

            if (dt[celIndex].isLocked == 0){
                double ujCost = dt[minIndex].cost + vEl->suly;

                if(ujCost < dt[celIndex].cost){
                    dt[celIndex].cost = ujCost;
                    dt[celIndex].prev = aktualisId;
                }
            }
            vEl = vEl ->kov;
        }
    } 
    return dt;
}

void printDijkstra(const dijkstraTable* dt, int len){
    printf("\n" );
    for (int i = 0; i<100; i++){
        printf("░");
    }
    printf("\n");
    for(int i = 0; i<len; i++){
        printf("%-12d ", dt[i].csucsId);

        if(dt[i].cost == DBL_MAX){
            printf("%-18s", "Nem elérhető");
        }else{
            printf("%-18.2f ", dt[i].cost);
        }

        if(dt[i].prev == -1){
            printf("%-15s\n", "-");
        }else{
            printf("%-15d\n", dt[i].prev);
        }
    }
}

void printRoute(const dijkstraTable* dt, int len, int dest){
    int index = -1;
    for(int i = 0; i<len; i++){
        if(dt[i].csucsId == dest){
            index=i;
            break;
        }
    }
    if(index == -1 || dt[index].cost == DBL_MAX){
        return;
    }
    if(dt[index].prev != -1){
        printRoute(dt, len, dt[index].prev);
        printf(" -> ");
    }
    printf("%d", dt[index].csucsId);
}
