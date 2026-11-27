#include <stdio.h>
#include <stdlib.h>
#include "graf.h"
#include "fileIo.h"
#include "menu.h"
int main(int argc, char *argv[]) {
    if(argc <2){
        printf("\nA program helytelenü lett használva. Helyes használat: ./grafbejaro [inputfile.csv] <outputfile.csv>");
        return 1;
    }

    Graf* graf = grafBeolvas(argv[1]);
    if(graf == NULL){
        return 0;
    }
    if(argc == 2){
        initMenu(graf, "graf.out"); 
    }else if(argc == 3){
        initMenu(graf, argv[2]);
    }
   freeGraf(graf);
}
