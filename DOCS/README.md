
# Adatstruktúra
```c
typedef struct El {
    int cel;
    double suly;
    struct El *kov;
} El;

typedef struct Csucs {
    int id;
    El *szomszedok;
    struct Csucs *kov;
} Csucs;

typedef struct Graf {
   Csucs *csucsok;
    int csucsCnt;
    int elCnt;
} Graf;
```

![[bmeProg1NZHdatastructure.drawio.svg]]

//page

# Memóriakezelési alapelvek.

- A Gráf elemei dinamikusan foglaltak
- A Gráf felszabadítására csak a freeGraf() függvényt lehet használni, a memóriaszivárgás elkerülése érdekében.
- Az algoritmusok a segédtömbjeiket maguk szabadítják fel.
- Az algoritmusok által visszaadott gráfokat a felhasználónak magának kell felszabadítania.


//page
# Modulok
- Main
- fileIo - Filok kezelésére szolgáló 
- algoritmus
- graf
- menu
## Main
A fő modul, itt ér össze az össze modul.
A fő függvénynek két bemenete van, az első a source csv file a második a kimeneti csv file. 
Pléda Bemeneti CSV FIle
```csv
1;2;1.0
2;1;1.0
1;3;2.0
3;1;2.0
2;4;4.0
4;2;4.0
```
//page
## Fileio  - Modul
A Filok kezelésére használt modul. 
általa biztosított függvények:
### Beolvasás
```c
Graf *grafBeolvas(const char *fajlnev);
```
#### Bemenet 
	egy string pointere ami a beolvasandó filenevet tartalmazza. A megadott filenak azonos mappában kell lenni a binary-val. 

#### Működés:
	A függvény beolvassa a filet.
	Ellenőrzi a file tagolását.
	Létrehozza és eltárolja a gárfot

#### Hibakezelés: 
	A Következő hibákat kezeli a függvény, amelyek esetében NULL pointerrel tér vissza:
		A fajlnev egy NULL pointer
		File Nem létezik
		File permission error (A futtató user nem olvashatja a kért filet.)
		Hibás Memória foglalás

#### Kimenet
	A Létrejött gráfra mutató pointert adja vissza a függvény

//page
### Gráf fileba írása
```c
int graphToFile(char *filename, Graf *g);
```

#### Bemenet
	A fügvény megkapja a kimeneti file nevét és a gráf pointerkét.


#### Működés
	Végigmegy a csucsokon, minden csucsnál végigmegy annak élein. Minden egyes iteráció egy sor lesz a fileban, amit beleír

#### Kimenet
	A függvény 1-el tér vissza ha sikeres a filebaírás, minden más esetben 0-val.

//page
### Legrövdebb út táblázat kiírása fileba

```c
int dijkstraToFile(char *filename, dijkstraTable* dt, int len);
```

#### Bemenet
	A file megkapja a következő bemeneteket:
		Filename - A kimeneti file neve
		DijkstraTable - lista a csúcsokból, és az eljutási kültséget az azokhoz a csúcsokhoz
		len - az elöbbi lista hossza

#### Működés
	Létrehozza a filet, ha már létezik kiüríti azt.
	A fileba írt táblázatnak minden oszlopának ugyan olyan szélesnek kell lennie.
		Az első oszlop 12 karakter széles (Csúcsazonosító)
		A második oszlop 18 karakter széles ahol a súlya szerepel a csúcsnak, vagy, hogy nem elérhető
		A 3. oszlop 15 karakter széles, ami az azt megelőző csúcsazonosítot tartalmazza. 
	Így ebben a formátumban fog megjelenni: 

```out
░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░
1            0.00               -              
2            1.00               1              
3            2.00               1              
4            5.00               2              
```
#### Kiemenet
	A Függvény sikeres írás esetén 1-el tér vissza, minden más esetben 0-val.

//page
## algoritmus  - Modul

Az algoritmus modul tartalmazza az implementált gráf bejárási algoritmusokat

### BFS
```c
Graf *bfs(const Graf *srcGraf, int startId);
```
#### Bemenet
	A függvénynek két bemenete van. Az első a gráf dinamikusan foglalt címe. A második a kezdő node id-ja. 

#### Működés
	A függvény létrehoz egy kimeneti gráfot ami a bfs-t lefuttatótt feszítőfát fogja tartalmazni. 
	A gráfra felveszi a kezdőnodeot. 
	Létrehoz egy listát amiben a felfedezett éleket fogja tárolni. 
	Felveszi az első él szomszédait a listába és a gráfba. 
	Lép a listában a következőre, majd felveszi azok szomszédait is a listára, amennyiben azok még nincsenek benne valahol a gráfban. 
	FIFO algoritmust követi.
	Majd így megkapjuk a bfs-gráfot.
	Ha a bejárás sorrendje érdeklne, akkor a lista tartalmazná ezt.

#### Hibakezelés
	A Következő hibákat kezeli a függvény, amelyek esetében NULL pointerrel tér vissza:
		Hibás Memóriafoglalás
		Hibás bemeneti gráf (NULL)
		Hibás bemeneti kezdő id (A Gráfban nem szereplő id)

#### Kimenet
	A függvény visszatér a egy gráf dinamikusan foglalt pointer címével.


//page
### DFS

```c
Graf *dfs(const Graf *srcGraf, int startId);
```
#### Bemenet
	A függvénynek két bemenete van. Az első a gráf dinamikusan foglalt címe. A második a kezdő node id-ja. 

#### Működés
	A függvény létrehoz egy kimeneti gráfot ami a dfs-t lefuttatótt feszítőfát fogja tartalmazni. 
	Létrehoz egy látogatott listát ahol tárolja az eddig látogatott nodeok id-ját. 
	Rekurzívan végigmegy a nodeok-on, amíg nem talál olyat amiből nem indul node még nem felfedezett nodra. Közben felveszi ezekez a nodeokat a gárfra.
	A DFS prioritásul a *szomszedok láncolt listát használja. 

#### Hibakezelés
	A Következő hibákat kezeli a függvény, amelyek esetében NULL pointerrel tér vissza:
		Hibás Memóriafoglalás
		Hibás bemeneti gráf (NULL)
		Hibás bemeneti kezdő id (A Gráfban nem szereplő id)

#### Kimenet
	A függvény visszatér a egy gráf dinamikusan foglalt pointer címével.

//page
## dijkstra - Modul

A dijkstra modul tartalmazza a Dijkstra algoritmushoz szükséges függvényeket és adatstrukturát.

### Adatstruktúra
Az algoritmus alkalmazásához a jelenlegi adatstruktúra nem volt megfelelő mivel tárolni kell hozzá, hogy egy meghatározott kiinduló csúcsból, melyik csúcs milyen távol van, és melyik csúcsból jutunk el oda a legrövidebb úton. 
Ehhez a következő adatsruktúrát kellett implementálni:

```c
typedef struct dijkstraTable{
    int csucsId;
    double cost;
    int isLocked;
    int prev;
}dijkstraTable;  
```
- csucsId : az adott célcsúcs
- cost: A célcsúcshoz eljutás összköltsége
- isLocked: ha 1 akkor az már biztosan a legrövidebb útvonalat tárolja, ha 0 akkor az algoritmus találhat a jelenleginél olcsóbb útvonalat. a Függvény lefutásakor mindenhol ahova létezik útvonal ez 1-lesz.
- prev: a legrövidebb útvonalon ez a csúcs amiből eljutunk ide. 

### IndexKereső -  Segédfüggvény

```c
int indexOf(dijkstraTable* dt, int len, int nodeId);
```

#### Bemenet
	A függvény megkapja a dijkstraTable pointerét, a hosszúságát és a keresett csúcs id-ját.
#### Működés
	Megkeresi a dijstraTable-ben azt az indexet ahol a csúcs a keresett csúcs

#### Kimenet
	visszaadja azt az indexet ahol megtalálta a csúcsot. Ha a keresett csúcs nem létezik -1-el tér vissza.


//page
### A dijkstra algoritmus - főfüggvény

```c
dijkstraTable *dijkstra(const Graf *srcGraf, int startId);
```

#### Bemenet
	A függvény megkapja a gráfot és a kezdőcsúcsot.

#### Működés
	Dinamikusan lefoglalja a visszatérési listát, az elöbbi formátumban, úgy hogy minden csúcsnak legyen egy eleme a listán.
	Végigmegy a gráfon és minden csúcsát felvesz a következő értékekkel:
		CsucsId : az adott Csúcs
		cost : DBL_MAX - tehát a lehető legnagyobb érték amit egy double típus fel tud venni, ez a közel végtelen a mi esetünkben. Ehhez kellett a float.h-t importálni.
		isLocked: 0 mivel még nem tudjuk hogy a végtelen-e a legrövidebb útvonal
		prev: -1 mivel ode még nem találtunk útvonalat.
	Ezt követően beállítjuk az első csúcsot 0-costal.
	Utána elindul egy loop ami addig megy amíg van nem locked eleme a listának.
	Megkeresi a legkissebb értéket a kimeneti listában (első iterációnál ez az start elem lesz), lezárja azt és felvesz annak a szomszédinak az útvonalát akikhez rajta keresztül rövidebb eljutni az adott szomsédhoz.

#### Kimenet
	A függvény visszatér a dinamikusan foglalt listával. Ezt késöbb a felhasználónak kell felszabadítani.

//page

### Legrövidebb útvonal megjelenítése
```c
void printRoute(const dijkstraTable* dt, int len, int dest);
```

#### Bemenet
	A függvénynek a bemenete a kész dijkstra tábla, annak hossza és a cél csúcs.
#### Működés
	Mivel visszafelé kell keírni a csúcsokat ezért a függvény rekurzívan működik
	Megkeresi a dest-mek kapott csúcs indexét, majd kírja az előzőt, egy nyilat ás uána az adott csúcsot.

#### Kimenet
	A függvénynek nincs visszatérési értéke, csak printeli az útvonalat

//page
## graf  - Modul

### Gráf létrehozása

```c
Graf *createGraf(void);
```
#### Működés
Foglal memóriaterületet egy üres gráfnak majd beállítja annak alap adatait. 
#### Hibakezelés
	A Következő hibákat kezeli a függvény, amelyek esetében NULL pointerrel tér vissza:
		Hibás memóriakezelés

#### Kiemenet
	A függvény a dinamiksan foglalt gráf pointerével tér vissza


### Gráf Felszabadítása

```c
void freeGraf(Graf *graf);
```
#### Bemenet
	A függvénynek egy bemenete van, a felszabadítandó gráf címe.

#### Működés
	A függvény végigiterál az összes csúcson, csúcsonként az összes élen és felszabadítja azokat.

### Csúcskeresés

```c
Csucs *csucsFind(Graf const *graf, int keresettid); 
```
#### Bemenet
	A függvénynek két bemenete van, a gráf amin keres és a keresett ID.

#### Működés
	A függvény végigiterál a csúcsok láncolt listáján és ellenőrzi az id-t. 

#### Kimenet
	A függvény visszatér a megtalált csúcs pointerével. Amennyiben az nem létezik NULL pointerrel tér vissza

### Csúcs hozzáadás a gráfhoz

```c
int csucsHozzad(Graf *graf, int id);
```

#### Bemenet
	A függvénynek két bemenete van, a gráf és a hozzáadandó csúcs Id-ja.


#### Működés
	A Függvény dinamikusan foglal memóriaterületet az új csúcsnak
	A függvény megkeresi az utolsó elemét a csúcslistának és annak a *kov címére beállítja a lefoglalt címet.

#### Hibakezelés
	A Függvény visszatér 2-vel ha
		Üres gráf címet kap
		Létező csúcsot próbált hozzáadni a felhasználó
	A Függvény visszatér 0-val ha
			Nem sikerült a memóriafoglalás

#### Kimenet
	A függvény visszatér 1-el ha sikerült a foglalás.

//page
### Él hozzáadás

```c
int elHozzaad(Graf *graf, int forras, int cel, double suly);
```

#### Bemenet
	A függvény megkapja a gráf címét, az induló csúcs azonosítóját, a cél csúcs azonosítóját, az él súlyát.
#### Működés
	Megkeresi a forrás csúcsot (csucsFind).
	Dinamikusan memóriát foglal az élnek, beállítja az adatait
	Végigiterál a *szomszédok láncolt listán és megkeresi az utolsó elemét, annak a *kov pointerére beállítja a foglalt címet.

#### Hibakezelés
	  A Függvény visszatér 2-vel ha
		Üres gráf címet kap
		Negatív súlyt kap
	A Függvény visszatér 0-val ha
			Nem sikerült a memóriafoglalás

#### Kimenet
	 Ha sikeres a hozzáadás visszatér 1-el

//page

### Gráf Megjelnítés 
```c
void printGraf(const Graf *graf);
```
#### Bemenet
	 Egy bemenete van, a gráf pointere.

#### Működés
	 Végigmegy a gráf csúcsain, csúcsonként az éleken is végigmegy és kíírja azok adatait.

#### Kimenet
	Visszatérési értéke nincs, a consolera printel.


//page
## menu - Modul

A menü modul egy függvényt tartalmaz:

```c
void initMenu(Graf *graf, char *out);
```

#### Bemenetek
A függvény megkapja bemenetnek a beolvasott gráfot és a kimeneti gráf nevét

#### Működés
A Menü a terminálból kezelhető.
Ott megjeleníti a következő menüt, majd beolvassa a felhasználót, hogy mit szeretne csinálni.
```
========== GRAFKEZELO ==========

1. BFS bejárás
2. DFS bejárás
3. Dijkstra
4. Gráf adatainak megjelenítése
5. Kilépés

Választás:
```

#### BFS
Beolvassa a kezdőcsúcsot, lefuttatja a bfs-t, az így kapott feszítőfát kiírja a megadott fileba és felszabadítja a kimeneti gráfot.

#### DFS
Beolvassa a kezdőcsúcsot, lefuttatja a dfs-t, az így kapott feszítőfát kiírja a megadott fileba és felszabadítja a kimeneti gráfot.

#### Dijkstra
Beolvassa a kezdő és a végcsúcsot.
Lefuttatja a Dijkstra algoritmust rajta kiírja a terminálra az útvonalat, majd kiírja a kimeneti fileba a táblázatot, hogy melyik csúcshoz, mi a költség eljutni a kezdőcsúcsból.

#### Gráf Megjelenítése
Megjeleníti a beolvasott gráfot.