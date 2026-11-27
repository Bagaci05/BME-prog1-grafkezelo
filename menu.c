#include <stdio.h>
#include <stdlib.h>
#include "graf.h"
#include "algoritmus.h"
#include "dijkstra.h"
#include "fileIo.h"

void varakozas(void) {
    printf("\nNyomjon meg az ENTER-T a folytatáshoz!");
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Kiürítjük a bemeneti puffert
    }
    getchar();
}

void initMenu(Graf *graf, char *out){
    int input;
    int isRun = 1;
    while(isRun){
        printf("\033[2J\033[H"); 
        printf("========== GRAFKEZELO ==========\n\n1. BFS bejárás\n2. DFS bejárás\n3. Dijkstra\n4. Gráf adatainak megjelenítése\n5. Kilépés\n\nVálasztás:");
        if(scanf("%d", &input) != 1 || input <1  || input >5){
            printf("hibás input");
            return;
        }
        int startNode;
        int endNode;
        switch(input){
            case 1:
                printf("\nAdjon meg egy kezdőcsúcsot: ");
                scanf("%d", &startNode);
                Graf *bfsG = bfs(graf, startNode);
                graphToFile(out, bfsG);
                freeGraf(bfsG);
                break;
            case 2: 
                printf("\nAdjon meg egy kezdőcsúcsot: ");
                scanf("%d", &startNode);
                Graf *dfsG = dfs(graf, startNode);
                graphToFile(out, dfsG);
                freeGraf(dfsG);
                break;
            case 3:
                printf("\nAdjon Meg egy kezdőcsúcsot: ");
                scanf("%d", &startNode);
                printf("\nAdjon Meg egy végcsúcsot: ");
                scanf("%d",&endNode);
                dijkstraTable* dt = dijkstra(graf, startNode);
                if(dt == NULL){
                    printf("\n Hibás használat");
                    break;
                }
                printf("\nAz útvonal: ");
                printRoute(dt, graf->csucsCnt, endNode);
                dijkstraToFile(out, dt, graf->csucsCnt);
                varakozas();
                free(dt);
                break;
            case 4:
                printGraf(graf);
                varakozas();
                break;
            case 5:
                isRun = 0;
                break;
        }
    }
}  
