#include <stdio.h>
#include <stdlib.h>
#include "graf.h"
#include "dijkstra.h"
#include "debugmalloc.h"
#include <float.h>
Graf *grafBeolvas(const char *fajlnev){
    if(fajlnev == NULL){
        return NULL;
    }

    FILE * fptr = fopen(fajlnev,"r");
    if(fptr == NULL){
        return NULL;
    }
    Graf* newGraf = createGraf();
    
    if(newGraf == NULL){
        fclose(fptr); 
        return NULL;
    }
    char line[100];
    while(fgets(line, 100, fptr)){
        int src, dest;
        double weight;
        if(sscanf(line,"%d;%d;%lf", &src, &dest, &weight) != 3){
            fclose(fptr);
            freeGraf(newGraf);
            return NULL;
        }
        if(csucsFind(newGraf, src) == NULL){
            if(csucsHozzad(newGraf, src) != 1){
                fclose(fptr); 
                freeGraf(newGraf);
                return NULL;
            }
        } 
        if(csucsFind(newGraf, dest) == NULL){
            if(csucsHozzad(newGraf, dest) != 1){
                fclose(fptr); 
                freeGraf(newGraf);
                return NULL;
            };
        }
        if(elHozzaad(newGraf, src, dest, weight) != 1){
            fclose(fptr); 
            freeGraf(newGraf);
            return NULL;
        }
    }         
    fclose(fptr); 
    return newGraf;
}

int graphToFile(char *filename, Graf *g){
    if (filename == NULL || g == NULL){
        return 0;
    }

    FILE *fptr= fopen(filename, "w");
    if(fptr == NULL){
        return 0;
    }

    Csucs* vCsucs = g->csucsok;
    while(vCsucs != NULL){
        El* vEl = vCsucs->szomszedok;
        while(vEl != NULL){
            fprintf(fptr, "%d;%d;%lf\n",vCsucs->id, vEl->cel, vEl->suly);
            vEl = vEl->kov;
        }
        vCsucs = vCsucs->kov;
    }
    fclose(fptr);
    return 1;
}

int dijkstraToFile(char *filename, dijkstraTable* dt, int len){
    FILE *fptr = fopen(filename, "w");
    if(fptr == NULL){
        return 0;
    }

    for (int i = 0; i<45; i++){
        fprintf(fptr,"░");
    }
    fprintf(fptr,"\n");

    for(int i = 0; i<len; i++){
        fprintf(fptr,"%-12d ", dt[i].csucsId);

        if(dt[i].cost == DBL_MAX){
            fprintf(fptr,"%-18s", "Nem elérhető");
        }else{
            fprintf(fptr,"%-18.2f ", dt[i].cost);
        }

        if(dt[i].prev == -1){
            fprintf(fptr,"%-15s\n", "-");
        }else{
            fprintf(fptr,"%-15d\n", dt[i].prev);
        }
    }

    fclose(fptr);
    return 1;
}

