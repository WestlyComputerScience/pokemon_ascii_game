#include <iostream>
#include <cstdlib>
#include <array>
#include <string>
#include <vector>
#include <ncurses.h>
#include "terrain_queue.h"
#include "terrain_heap.h"
#include "terrain_generator.h"
#include "trainer_heap.h"
#include "global_vars.h"
#include "trainer.h"
#include "player.h"
#include "world_map.h"

/**
This is the terrain_generator class that's used to generate each map in the game. It uses a heap, queue, 
and dijkstra's algorithm to create a good looking pokemon map (hopefully).

Author: Westly Orr
Last Updated: 4/6/2026
*/

/*
Tips that the game cycles through to help the player!
*/
char *tips[] = {
    (char *)"Tip: remember, you can press q to quit at any time!",
    (char *)"Tip: press t to check trainer information!",
    (char *)"Tip: when standing on a Pokimart ('M') or Pokicenter ('C'), press > to enter!",
};

#define TIPS_LIST_SIZE 3

int TIMER_FOR_TIPS; // for now, resets upon opening a new map
int LASTTIP; // keeps track of the last tip to print

/*
Initializes our map object.
*/
void Map::init_map(int mapCoordX, int mapCoordY, WorldMap &wm) {
    this->x = 0;
    this->y = 0;
    
    this->northGate = -1;
    this->southGate = -1;
    this->westGate = -1;
    this->eastGate = -1;

    this->mapCoordX = mapCoordX;
    this->mapCoordY = mapCoordY;
    
    this->pokemonLevel = wm.WorldMap::calculatePokemonLevel();

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            mapTerrain[i][j] = '\0'; // initialize all to null-byte
        }
    }

    mapTrainers.resize(HEIGHT * WIDTH, nullptr);
    hikerDistanceMap.resize((HEIGHT - 2) * (WIDTH - 2));
    rivalDistanceMap.resize((HEIGHT - 2) * (WIDTH - 2));

    TIMER_FOR_TIPS = 0;
    LASTTIP = TIPS_LIST_SIZE + 1; // aka don't show the tip when loaded in
}

/**
Destructor for our map.
*/
Map::~Map() {
    for (Trainer *t : mapTrainers) {
        delete t;
    }
    mapTrainers.clear();
    
    delete movementQueue;
    movementQueue = nullptr;

    hikerDistanceMap.clear();
    rivalDistanceMap.clear();
}

/**
Simply displays our terrain board.

Input:  "pc" is the player.
        "clearScreen" clears the screen before painting the board.
        "printMapInfo" prints players map location on the worldmap if desired.
*/
void Map::paint_board(Player *pc, bool clearScreen, bool printMapInfo) {
    if(clearScreen) {
        clear(); // clear screen before drawing 
    }
    print_player_tip();
    if(printMapInfo) {
        mvprintw(0, WIDTH - 14, "Map (%d, %d)", pc->m->mapCoordY, pc->m->mapCoordX * -1); // print player's coords
    }

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            char terrainChar = pc->m->mapTerrain[i][j];
            
            if(pc->m->mapTrainers[i * WIDTH + j] != nullptr && terrainChar != '@') { // we don't want to override the player
                // mvaddch(row, column, symbol_to_print)
                mvaddch(i + 1, j, static_cast<char>(pc->m->mapTrainers[i * WIDTH + j]->trainerType)); // + 2 to leave room for print information
            } else {
                switch (terrainChar) { // assign the color
                    case '#': attron(COLOR_PAIR(3)); break;
                    case ':': attron(COLOR_PAIR(2)); break;
                    case '~': attron(COLOR_PAIR(4)); break;
                    case '%': attron(COLOR_PAIR(5)); break;
                    default: break;
                }
                mvaddch(i + 1, j, terrainChar);
                switch(terrainChar) { // turn off colors
                    case '#': attroff(COLOR_PAIR(3)); break;
                    case ':': attroff(COLOR_PAIR(2)); break;
                    case '~': attroff(COLOR_PAIR(4)); break;
                    case '%': attroff(COLOR_PAIR(5)); break;
                    default: break;
                }
            }
        }
    }

    attron(COLOR_PAIR(1));
    mvaddch(pc->x + 1, pc->y, '@');
    attroff(COLOR_PAIR(1));

    if(clearScreen) {
        refresh(); // update the screen
    }
}

/**
A basic switch case to check the dijkstra value of certain terrain.

Input:  "symbol" for the terrain symbol we want the value for.
Return: value of terrain
*/
int Map::symbol_value_checker(char symbol) {
    switch(symbol) {
        case '#': return 0; // path
        case '.': return 1; // clearing
        case ':': return 2; // tall grass
        case '~': return 5; // water
        case '%': return 100000; // boulder/mountain
        case '^': return 100000; // tree
        default: return -1; // symbol not found
    }
}

/**
This nightmare function generates the fastes path for the north, south, west, and east gates based on the local terrain. Simply put, at the cost of a lot of time,
it makes the map a little more pretty (hopefully).

Input:  "th" is our heap to implement dijkstra's.
        "m" is our map to display.
        "startX" for the start position (x,y) of our start gate.
        "startY" for the start position (x,y) of our start gate.
        "endX" for the end position (x,y) of our end gate.
        "endY" for the end position (x,y) of our end gate.
Return: the updated heap.
*/
TerrainHeap *Map::gate_path_generator_dijkstras(TerrainHeap *th, int startX, int startY, int endX, int endY) {
    int i, j, currX, currY, nextX, nextY, oldDist;

    // adds our board to dijkstras
    for(i = 1; i < HEIGHT - 1; i++) {
        for(j = 1; j < WIDTH - 1; j++) {
            TerrainHeapItem thi;
            thi.dist = INF;
            thi.x = i;
            thi.y = j;
            th->TerrainHeap::add(&thi);
        }
    }

    // adds start gate
    TerrainHeapItem thi2;
    thi2.dist = 0;
    thi2.x = startX;
    thi2.y = startY;
    th->TerrainHeap::add(&thi2);

    // add end gate
    TerrainHeapItem thi3;
    thi3.dist = INF;
    thi3.x = endX;
    thi3.y = endY;
    th->TerrainHeap::add(&thi3);

    // keeps track of dijkstra path
    DijkstraNode pathBoard[HEIGHT][WIDTH];

    for(i = 0; i < HEIGHT; i++) { // initialize all nodes on the board to track parents
        for(j = 0; j < WIDTH; j++) {
            DijkstraNode tmpNode;
            tmpNode.x = i;
            tmpNode.y = j;
            tmpNode.parentX = -1;
            tmpNode.parentY = -1;
            tmpNode.visited = -1; // -1 for not visited
            pathBoard[i][j] = tmpNode;
        }
    }

    // Dijkstra's algorithm works on finding the best path
    while(th->TerrainHeap::get_size() != 0) { // while the queue isn't empty
        int x, y;

        // pop the shortest path
        th->TerrainHeap::remove(&x, &y, &oldDist);

        if(pathBoard[x][y].visited == 1) {
            continue;
        }

        pathBoard[x][y].visited = 1; // node has been finalized (-1 for untouched, 0 for processing, 1 for finished)

        Map::dijkstra_side_node_adder(pathBoard, th, x, y, endX, endY, oldDist); // updates the values in the heap and updates our pathBoard parent values
    }

    // Now we place the path in mapTerrain
    currX = endX;
    currY = endY;
    while(!(currX == startX && currY == startY) && currX != -1 && currY != -1) {
        mapTerrain[currX][currY] = '#';
        nextX = pathBoard[currX][currY].parentX;
        nextY = pathBoard[currX][currY].parentY;

        currX = nextX;
        currY = nextY;
    }
    mapTerrain[startX][startY] = '#';
    return th;
}

/**
creates the board and calls gate_path_generator_dijkstras() and create_terrain_seed_spawns() to create terrain.

Input:  "m" is our map to create.
        "th" is our heap that allows dijkstra's to work.
        "north", "south", "east", and "west" are used to update map properties for gate pairing with world map.
        "oldNorth" "oldSouth" "oldEast" and "oldWest" help pair gates during traversal when world map requires them to be.
        "difficulty" is used to determine if pokimart and pokicenter should spawn based on distance.
*/
void Map::create_board(int &north, int &south, int &east, int &west, int oldNorth, int oldSouth, int oldEast, int oldWest, double difficulty) {
    // ====== CREATE HEAP FOR US TO USE ======
    TerrainHeap *th = new TerrainHeap(4);

    // ====== MAKES EDGES ALL BOLDERS/MOUNTAINS ======
    for(int i = 0; i < HEIGHT; i++) {
        mapTerrain[i][0] = '%';
        mapTerrain[i][WIDTH - 1] = '%';
    }
    for(int j = 0; j < WIDTH; j++) {
        mapTerrain[0][j] = '%';
        mapTerrain[HEIGHT - 1][j] = '%';
    }

    // ====== FILLS SPACES WITH TEMPORARY '/' ======
    for(int i = 1; i < HEIGHT - 1; i++) {
        for(int j = 1; j < WIDTH - 1; j++) {
            mapTerrain[i][j] = '/';
        }
    }

    // ====== FILL INTERIOR TERRAIN ======
    Map::create_terrain_seed_spawns();

    // ====== GENERATES EXITS ======
    north = (oldNorth >= 0) ? oldNorth : (oldNorth == -2) ? -1 : ((rand() % (WIDTH - 7))  + 4);
    south = (oldSouth >= 0) ? oldSouth : (oldSouth == -2) ? -1 : ((rand() % (WIDTH - 7))  + 4);
    east =  (oldEast >= 0)  ? oldEast :  (oldEast == -2)  ? -1 : ((rand() % (HEIGHT - 5)) + 3);
    west =  (oldWest >= 0)  ? oldWest :  (oldWest == -2)  ? -1 : ((rand() % (HEIGHT - 5)) + 3);

    // assign exits
    if (north >= 0 && north < WIDTH) mapTerrain[0][north] = '#';
    if (south >= 0 && south < WIDTH) mapTerrain[HEIGHT - 1][south] = '#';
    if (west >= 0  && west < HEIGHT) mapTerrain[west][0] = '#';
    if (east >= 0  && east < HEIGHT) mapTerrain[east][WIDTH - 1] = '#';

    // ====== GENERATE EXIT PATHS ======
    struct Gate { int x, y; };
    std::vector<Gate> gates;

    if (north >= 0) gates.push_back({0, north});
    if (south >= 0) gates.push_back({HEIGHT - 1, south});
    if (west >= 0) gates.push_back({west, 0});
    if (east >= 0) gates.push_back({east, WIDTH - 1});

    for(size_t i = 0; i < gates.size(); i++) {
        for(size_t j = i + 1; j < gates.size(); j++) {
            th = gate_path_generator_dijkstras(th, gates[i].x, gates[i].y, gates[j].x, gates[j].y);
        }
    }

    // ====== PLACE POKIMART AND POKICENTER ======
    place_pokimart_and_pokicenter(difficulty);

    delete th;
}

/**
This function finds various locations on the interior of the board to "spawn" (aka call our queue and spread the seed) to spread things like
'~' water, '^' tree, '%' boulder, '.' clearing, and ':' tall grass.
*/
void Map::create_terrain_seed_spawns() {
    int tallGrassX, tallGrassY, waterX, waterY, clearingX, clearingY, boulderX, boulderY, treeX, treeY, size, x, y, i; // all the coord variables and etc.
    char symbolVal;
    TerrainQueue *tq = new TerrainQueue();

    for(i = 0; i < 10; i++) { // usually gives good results for moderate amounts of tall grass.
        tallGrassY = (rand() % (WIDTH - 2)) + 1;
        tallGrassX = (rand() % (HEIGHT - 2)) + 1;
        while(mapTerrain[tallGrassX][tallGrassY] != '/') { // while loop is to make sure we don't initially overwrite some other terrain
            tallGrassY = (rand() % (WIDTH - 2)) + 1;
            tallGrassX = (rand() % (HEIGHT - 2)) + 1;
        }
        mapTerrain[tallGrassX][tallGrassY] = ':';
        tq->TerrainQueue::add(tallGrassX, tallGrassY, ':');
    }

    for(i = 0; i < 5; i++) { // a little bit of water (hopefully not too big)
        waterY = (rand() % (WIDTH - 2)) + 1;
        waterX = (rand() % (HEIGHT - 2)) + 1;
        while(mapTerrain[waterX][waterY] != '/') {
            waterY = (rand() % (WIDTH - 2)) + 1;
            waterX = (rand() % (HEIGHT - 2)) + 1;
        }
        mapTerrain[waterX][waterY] = '~';
        tq->TerrainQueue::add(waterX, waterY, '~');
    }

    for(i = 0; i < 15; i++) { // a lot more room for clearing
        clearingY = (rand() % (WIDTH - 2)) + 1;
        clearingX = (rand() % (HEIGHT - 2)) + 1;
        while(mapTerrain[clearingX][clearingY] != '/') {
            clearingY = (rand() % (WIDTH - 2)) + 1;
            clearingX = (rand() % (HEIGHT - 2)) + 1;
        }
        mapTerrain[clearingX][clearingY] = '.';
        tq->TerrainQueue::add(clearingX, clearingY, '.');
    }

    tq->TerrainQueue::get_size(&size);
    while(size != 0) { // As mentioned in class, hops from seed to seed and grows their respective element
        tq->TerrainQueue::remove(&x, &y, &symbolVal);
        if(x > 1 && mapTerrain[x - 1][y] == '/') { // fills terrain in a "+"-like style
            mapTerrain[x - 1][y] = symbolVal;
            tq->TerrainQueue::add(x - 1, y, symbolVal);
        }
        if(x < HEIGHT - 2 && mapTerrain[x + 1][y] == '/') {
            mapTerrain[x + 1][y] = symbolVal;
            tq->TerrainQueue::add(x + 1, y, symbolVal);
        }
        if(y > 1 && mapTerrain[x][y - 1] == '/') {
            mapTerrain[x][y - 1] = symbolVal;
            tq->TerrainQueue::add(x, y - 1, symbolVal);
        }
        if(y < WIDTH - 2 && mapTerrain[x][y + 1] == '/') {
            mapTerrain[x][y + 1] = symbolVal;
            tq->TerrainQueue::add(x, y + 1, symbolVal);
        }
        tq->TerrainQueue::get_size(&size);
    }

    for(i = 0; i < 8; i++) { // add a couple boulders
        boulderY = (rand() % (WIDTH - 2)) + 1;
        boulderX = (rand() % (HEIGHT - 2)) + 1;
        if(mapTerrain[boulderX][boulderY] != '~') {
            mapTerrain[boulderX][boulderY] = '%';
        }
    }

    for(i = 0; i < 12; i++) { // add some trees
        treeY = (rand() % (WIDTH - 2)) + 1;
        treeX = (rand() % (HEIGHT - 2)) + 1;
        if(mapTerrain[treeX][treeY] != '~') { // can't spawn in water, lol
            mapTerrain[treeX][treeY] = '^';
        }
    }
    delete tq;
}

/**
Places the pokimart and pokicenter on the map. On a side note, sorry to whoever sees this, lol.

Input:  "this->mapTerrain" is our this->mapTerrain that displays the map.
        "difficulty" is used to determine if pokimart and pokicenter should spawn based on distance
Return: if program successful.
*/
void Map::place_pokimart_and_pokicenter(double difficulty) {
    int i, j, pokicenterIsPlaced, pokimartIsPlaced;
    double pokimartGamble;
    double pokicenterGamble;

    pokicenterIsPlaced = -1; // not placed
    pokimartIsPlaced = -1; // not placed
    
    pokimartGamble = (double)rand() / RAND_MAX; // lets r be from the range [0, 1) (decimal)
    pokicenterGamble = (double)rand() / RAND_MAX; // lets r be from the range [0, 1) (decimal)

    if(pokimartGamble < difficulty && pokicenterGamble < difficulty) {
        for(i = 2; i < HEIGHT - 2; i++) {
            for(j = 4; j < WIDTH; j++) {
                if(this->mapTerrain[i][j] == '#') {
                    if(pokicenterIsPlaced != 0) {
                        if(i - 2 > 2 && j - 2 > 2 && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j - 1] != '#' && this->mapTerrain[i - 2][j - 1] != '#') { // check top left
                            this->mapTerrain[i - 1][j] = 'C';
                            this->mapTerrain[i - 2][j] = 'C';
                            this->mapTerrain[i - 1][j - 1] = 'C';
                            this->mapTerrain[i - 2][j - 1] = 'C';
                            pokicenterIsPlaced = 0;
                        } else if(i - 2 > 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j + 1] != '#' && this->mapTerrain[i - 2][j + 1] != '#') { // check top right
                            this->mapTerrain[i - 1][j] = 'C';
                            this->mapTerrain[i - 2][j] = 'C';
                            this->mapTerrain[i - 1][j + 1] = 'C';
                            this->mapTerrain[i - 2][j + 1] = 'C';
                            pokicenterIsPlaced = 0;
                        } else if(i + 2 < HEIGHT - 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j + 1] != '#' && this->mapTerrain[i + 2][j + 1] != '#') { // check bottom right
                            this->mapTerrain[i + 1][j] = 'C';
                            this->mapTerrain[i + 2][j] = 'C';
                            this->mapTerrain[i + 1][j + 1] = 'C';
                            this->mapTerrain[i + 2][j + 1] = 'C';
                            pokicenterIsPlaced = 0;
                        } else if(i + 2 > 2 && j - 2 > 2 && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j - 1] != '#' && this->mapTerrain[i + 2][j - 1] != '#') { // check bottom left
                            this->mapTerrain[i + 1][j] = 'C';
                            this->mapTerrain[i + 2][j] = 'C';
                            this->mapTerrain[i + 1][j - 1] = 'C';
                            this->mapTerrain[i + 2][j - 1] = 'C';
                            pokicenterIsPlaced = 0;
                        }
                    } else if(pokimartIsPlaced != 0) {
                        if(i - 2 > 2 && j - 2 > 2 && this->mapTerrain[i - 1][j] != 'C' && this->mapTerrain[i - 2][j] != 'C' && this->mapTerrain[i - 1][j - 1] != 'C' && this->mapTerrain[i - 2][j - 1] != 'C'
                                && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j - 1] != '#' && this->mapTerrain[i - 2][j - 1] != '#') { // check top left
                            this->mapTerrain[i - 1][j] = 'M';
                            this->mapTerrain[i - 2][j] = 'M';
                            this->mapTerrain[i - 1][j - 1] = 'M';
                            this->mapTerrain[i - 2][j - 1] = 'M';
                            pokimartIsPlaced = 0;
                        } else if(i - 2 > 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i - 1][j] != 'C' && this->mapTerrain[i - 2][j] != 'C' && this->mapTerrain[i - 1][j + 1] != 'C' && this->mapTerrain[i - 2][j + 1] != 'C'
                                && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j + 1] != '#' && this->mapTerrain[i - 2][j + 1] != '#') { // check top right
                            this->mapTerrain[i - 1][j] = 'M';
                            this->mapTerrain[i - 2][j] = 'M';
                            this->mapTerrain[i - 1][j + 1] = 'M';
                            this->mapTerrain[i - 2][j + 1] = 'M';
                            pokimartIsPlaced = 0;
                        } else if(i + 2 < HEIGHT - 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i + 1][j] != 'C' && this->mapTerrain[i + 2][j] != 'C' && this->mapTerrain[i + 1][j + 1] != 'C' && this->mapTerrain[i + 2][j + 1] != 'C'
                                && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j + 1] != '#' && this->mapTerrain[i + 2][j + 1] != '#') { // check bottom right
                            this->mapTerrain[i + 1][j] = 'M';
                            this->mapTerrain[i + 2][j] = 'M';
                            this->mapTerrain[i + 1][j + 1] = 'M';
                            this->mapTerrain[i + 2][j + 1] = 'M';
                            pokimartIsPlaced = 0;
                        } else if(i + 2 > 2 && j - 2 > 2 && this->mapTerrain[i + 1][j] != 'C' && this->mapTerrain[i + 2][j] != 'C' && this->mapTerrain[i + 1][j - 1] != 'C' && this->mapTerrain[i + 2][j - 1] != 'C'
                                && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j - 1] != '#' && this->mapTerrain[i + 2][j - 1] != '#') { // check bottom left
                            this->mapTerrain[i + 1][j] = 'M';
                            this->mapTerrain[i + 2][j] = 'M';
                            this->mapTerrain[i + 1][j - 1] = 'M';
                            this->mapTerrain[i + 2][j - 1] = 'M';
                            pokimartIsPlaced = 0;
                        }
                    }
                }
            }
        }
    } else if(pokimartGamble < difficulty) {
        for(i = 2; i < HEIGHT - 2; i++) {
            for(j = 4; j < WIDTH; j++) {
                if(this->mapTerrain[i][j] == '#') {
                    if(pokimartIsPlaced != 0) {
                        if(i - 2 > 2 && j - 2 > 2 && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j - 1] != '#' && this->mapTerrain[i - 2][j - 1] != '#') { // check top left
                            this->mapTerrain[i - 1][j] = 'M';
                            this->mapTerrain[i - 2][j] = 'M';
                            this->mapTerrain[i - 1][j - 1] = 'M';
                            this->mapTerrain[i - 2][j - 1] = 'M';
                            pokimartIsPlaced = 0;
                        } else if(i - 2 > 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j + 1] != '#' && this->mapTerrain[i - 2][j + 1] != '#') { // check top right
                            this->mapTerrain[i - 1][j] = 'M';
                            this->mapTerrain[i - 2][j] = 'M';
                            this->mapTerrain[i - 1][j + 1] = 'M';
                            this->mapTerrain[i - 2][j + 1] = 'M';
                            pokimartIsPlaced = 0;
                        } else if(i + 2 < HEIGHT - 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j + 1] != '#' && this->mapTerrain[i + 2][j + 1] != '#') { // check bottom right
                            this->mapTerrain[i + 1][j] = 'M';
                            this->mapTerrain[i + 2][j] = 'M';
                            this->mapTerrain[i + 1][j + 1] = 'M';
                            this->mapTerrain[i + 2][j + 1] = 'M';
                            pokimartIsPlaced = 0;
                        } else if(i + 2 > 2 && j - 2 > 2 && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j - 1] != '#' && this->mapTerrain[i + 2][j - 1] != '#') { // check bottom left
                            this->mapTerrain[i + 1][j] = 'M';
                            this->mapTerrain[i + 2][j] = 'M';
                            this->mapTerrain[i + 1][j - 1] = 'M';
                            this->mapTerrain[i + 2][j - 1] = 'M';
                            pokimartIsPlaced = 0;
                        }
                    }
                }
            }
        }
    } else if(pokicenterGamble < difficulty) {
        for(i = 2; i < HEIGHT - 2; i++) {
            for(j = 4; j < WIDTH; j++) {
                if(this->mapTerrain[i][j] == '#') {
                    if(pokicenterIsPlaced != 0) {
                        if(i - 2 > 2 && j - 2 > 2 && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j - 1] != '#' && this->mapTerrain[i - 2][j - 1] != '#') { // check top left
                            this->mapTerrain[i - 1][j] = 'C';
                            this->mapTerrain[i - 2][j] = 'C';
                            this->mapTerrain[i - 1][j - 1] = 'C';
                            this->mapTerrain[i - 2][j - 1] = 'C';
                            pokicenterIsPlaced = 0;
                        } else if(i - 2 > 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i - 1][j] != '#' && this->mapTerrain[i - 2][j] != '#' && this->mapTerrain[i - 1][j + 1] != '#' && this->mapTerrain[i - 2][j + 1] != '#') { // check top right
                            this->mapTerrain[i - 1][j] = 'C';
                            this->mapTerrain[i - 2][j] = 'C';
                            this->mapTerrain[i - 1][j + 1] = 'C';
                            this->mapTerrain[i - 2][j + 1] = 'C';
                            pokicenterIsPlaced = 0;
                        } else if(i + 2 < HEIGHT - 2 && j + 2 < WIDTH - 2 && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j + 1] != '#' && this->mapTerrain[i + 2][j + 1] != '#') { // check bottom right
                            this->mapTerrain[i + 1][j] = 'C';
                            this->mapTerrain[i + 2][j] = 'C';
                            this->mapTerrain[i + 1][j + 1] = 'C';
                            this->mapTerrain[i + 2][j + 1] = 'C';
                            pokicenterIsPlaced = 0;
                        } else if(i + 2 > 2 && j - 2 > 2 && this->mapTerrain[i + 1][j] != '#' && this->mapTerrain[i + 2][j] != '#' && this->mapTerrain[i + 1][j - 1] != '#' && this->mapTerrain[i + 2][j - 1] != '#') { // check bottom left
                            this->mapTerrain[i + 1][j] = 'C';
                            this->mapTerrain[i + 2][j] = 'C';
                            this->mapTerrain[i + 1][j - 1] = 'C';
                            this->mapTerrain[i + 2][j - 1] = 'C';
                            pokicenterIsPlaced = 0;
                        }
                    }
                }
            }
        }
    } // else no buildings, *sad face*
}

/**
Essentially helps gate_path_generator_dijkstras by looking at all the "nodes" (aka our grid spot) to see if it's in bounds of the interior terrain and update
their path distances in the heap.

Input:  "pathBoard" keeps track of visited nodes and their parents to allow backtracking.
        "th" is our heap to implement dijkstra's.
        "m" is our map.
        "x" for the grid position (x,y) of the node to look around.
        "y" for the grid position (x,y) of the node to look around.
        "endX" for the end position (x,y) of our end gate.
        "endY" for the end position (x,y) of our end gate.
        "oldDist" to keep track of the grid node's (x,y) distance for the new nodes to refer to.
*/
void Map::dijkstra_side_node_adder(DijkstraNode pathBoard[HEIGHT][WIDTH], TerrainHeap *th, int x, int y, int endX, int endY, int oldDist) {
    std::array<std::pair<int, int>, 4> neighbors = {{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}}; // add all possible side nodes (4 directions)

    for(auto [dx, dy] : neighbors) { // Note: auto automitically gets the type for us
        int nx = x + dx;
        int ny = y + dy;

        if(nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
            DijkstraNode &node = pathBoard[nx][ny];

            if(node.visited == -1 && ((nx >= 1 && nx < HEIGHT - 1 && ny >= 1 && ny < WIDTH - 1) || (nx == endX && ny == endY))) {
                int value = symbol_value_checker(mapTerrain[nx][ny]);
                int didNodeUpdate = th->TerrainHeap::update_heap(nx, ny, value, oldDist); // didNodeUpdate is if terrain_heap_update_heap() updates the node in the heap, then we know the parent has changed
                if(didNodeUpdate == 0) {  // if it's 0, then it updated the value in the heap, so we need to change the parent
                    node.parentX = x;
                    node.parentY = y;
                }
            }
        }
    }
}

/**
Sometimes prints helpful tips for the player to read.
*/
void Map::print_player_tip() {
    if(LASTTIP < TIMER_FOR_TIPS && TIMER_FOR_TIPS < 30) { // player has a tip
        TIMER_FOR_TIPS++;
    } else if(TIMER_FOR_TIPS < 8) { // player doesn't have a tip
        TIMER_FOR_TIPS++;
    } else {
        TIMER_FOR_TIPS = 0;
        LASTTIP = rand() % (TIPS_LIST_SIZE * 4);
    }

    move(23, 0); // clear the line
    clrtoeol();

    if(LASTTIP < TIPS_LIST_SIZE) { // don't show tips sometimes
        const std::string& tip = tips[LASTTIP];
        // I was told to use size_t instead of int for string indexing (made sense)
        for(size_t j = 0; j < tip.size(); j++) { // print the error message for the player to see
            mvaddch(23, j, tip[j]);
        }
    }
}
