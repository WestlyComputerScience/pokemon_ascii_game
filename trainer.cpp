#include <cstdio>
#include <cstdlib>
#include <ostream>
#include <vector>
#include "trainer.h"
#include "terrain_heap.h"
#include "world_map.h"
#include "terrain_generator.h"
#include "player.h"
#include "global_vars.h"
#include "pokemon.h"

/**
This is the trainer class where they go and fight (in later implementations) the player.

Author: Westly Orr
Last Updated: 4/9/2026
*/

int Trainer::hikerCost[256];
int Trainer::rivalCost[256];
int Trainer::swimmerCost[256];
int Trainer::pacerExplorerCost[256];

/**
Spawns our trainer on the map based on their type (hiker, rival, swimmer).

Input:  "type" for the type of trainer you want.
        "m" for the map the trainer needs to spawn in.
*/
Trainer::Trainer(TrainerType type, WorldMap &wm) {
    int x, y, count;

    this->trainerType = type;
    this->m = wm.worldMapGrid[wm.x][wm.y];

    x = y = -1;
    count = 0;
    if(type != TrainerType::Swimmer) { // if the trainer isn't a swimmer

        // find a spawn on the map for the trainer. It must not be a gate, boulder, tree, water, pokimart, or pokicenter. (aka clearing, tall grass, or path)
        x = (rand() % (HEIGHT - 2)) + 1;
        y = (rand() % (WIDTH - 2)) + 1;

        while(!((x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1 && (m->mapTerrain[x][y] !=  '%') && (m->mapTerrain[x][y] !=  '^') 
        && (m->mapTerrain[x][y] !=  '~') && (m->mapTerrain[x][y] !=  'C') && (m->mapTerrain[x][y] !=  'M'))) || !(m->mapTrainers[x * WIDTH + y] == nullptr)) {
            x = (rand() % (HEIGHT - 2)) + 1;
            y = (rand() % (WIDTH - 2)) + 1;
            count++;
            if(count > 1000) { // too many trainers
                return;
            }
        }
        this->x = x;
        this->y = y;
    } else { // the swimmer needs to spawn in the water (can only be in the water)
        x = (rand() % (HEIGHT - 2)) + 1;
        y = (rand() % (WIDTH - 2)) + 1;
        while(m->mapTerrain[x][y] != '~' || (m->mapTrainers[x * WIDTH + y] != nullptr)) { // look for water and NULL spot
            x = (rand() % (HEIGHT - 2)) + 1;
            y = (rand() % (WIDTH - 2)) + 1;
            count++;
            if(count > 1000) { // too many trainers
                return;
            }
        }
        this->x = x;
        this->y = y;
    }

    this->symbolOverrode = m->mapTerrain[x][y]; // used to store so we can fill back in later without destroying terrain
    m->mapTrainers[this->x * WIDTH + this->y] = this; // put the trainer on it's map

    this->oldX = -1; // used for the pacer
    this->oldY = -1;
    this->newX = -1;
    this->newY = -1;

    this->sequenceNumber = trainer_sequence_number++;
    this->isDefeated = false; // trainer is not yet defeated

    // Give the trainer some pokemon!
    this->trainersPokemon.push_back(Pokemon(wm.worldMapGrid[wm.x][wm.y]->pokemonLevel, wm));
    while(this->trainersPokemon.size() < 6) {
        int rollChanceForAnotherPokemon = rand() % 10;

        if (rollChanceForAnotherPokemon < 6) {
            this->trainersPokemon.push_back(Pokemon(wm.worldMapGrid[wm.x][wm.y]->pokemonLevel, wm));
        } else {
            break;
        }
    }
}

/**
Destroys a trainer.
*/
Trainer::~Trainer() = default;

/**
Initializes the trainer costs for trainers.
*/
void Trainer::initTerrainCosts() {
    for(int i = 0; i < 256; i++) {
        hikerCost[i] = -1;
        rivalCost[i] = -1;
        swimmerCost[i] = -1;
        pacerExplorerCost[i] = -1;
    }

    // hiker
    hikerCost['#'] = 10;
    hikerCost['.'] = 10;
    hikerCost[':'] = 15;
    hikerCost['~'] = -1;
    hikerCost['%'] = 15;
    hikerCost['^'] = 15;
    hikerCost['M'] = 50;
    hikerCost['C'] = 50;
    hikerCost['@'] = 10;

    // rival
    rivalCost['#'] = 10;
    rivalCost['.'] = 10;
    rivalCost[':'] = 10;
    rivalCost['M'] = 50;
    rivalCost['C'] = 50;
    rivalCost['@'] = 10;

    // swimmer
    swimmerCost['~'] = 15;
    swimmerCost['@'] = 10;

    // pacer and explorer and wanderer
    pacerExplorerCost['#'] = 10;
    pacerExplorerCost['.'] = 10;
    pacerExplorerCost[':'] = 20;
    pacerExplorerCost['M'] = 50;
    pacerExplorerCost['C'] = 50;
    pacerExplorerCost['@'] = 10;

}

/**
Gets the cost of terrain for a hiker.

Return: cost of terrain.
*/
int Trainer::symbol_value_checker_hiker(char symbol) {
    return hikerCost[(unsigned char) symbol];
}

/**
Gets the cost of terrain for a rival.

Return: cost of terrain.
*/
int Trainer::symbol_value_checker_rival(char symbol) {
    return rivalCost[(unsigned char) symbol];
}

/**
Gets the cost of terrain for a swimmer.

Return: cost of terrain.
*/
int Trainer::symbol_value_checker_swimmer(char symbol) {
    return swimmerCost[(unsigned char) symbol];
}

/**
Gets the cost of terrain for a pacer, and explorer.

Return: cost of terrain.
*/
int Trainer::symbol_value_checker_pacer_and_explorer(char symbol) {
    return pacerExplorerCost[(unsigned char) symbol];
}

/**
Gets the cost for a wanderer (should stay in same environment it spawned in!).

Return: the value of the terrain.
*/
int Trainer::symbol_value_checker_wanderer() {
    if(this->m->mapTerrain[x][y] != symbolOverrode) {
        return -1;
    }
    return pacerExplorerCost[(unsigned char) symbolOverrode];
}

/**
Gets the terrain cost based on the trainer type.

Input:  "type" is the type of trainer.
Return: the value of the terrain symbol.
*/
int Trainer::getTerrainCost(char type) {
    switch(this->trainerType) {
        case TrainerType::Hiker: return symbol_value_checker_hiker(type);
        case TrainerType::Rival: return symbol_value_checker_rival(type);
        case TrainerType::Swimmer: return symbol_value_checker_swimmer(type);
        case TrainerType::Pacer: return symbol_value_checker_pacer_and_explorer(type);
        case TrainerType::Explorer: return symbol_value_checker_pacer_and_explorer(type);
        case TrainerType::Wanderer: return symbol_value_checker_wanderer();
        case TrainerType::Sentry: return -1;
        default: return -1;
    }
}

/**
Helps player_path_finder_for_trainer() add all the possible side nodes for dijkstra's.

Input:  "pathBoard" for the dijkstra board.
        "th" for heap usage.
        "m" for the map we're in.
        "x" and "y" for the node's coord to check the side nodes for.
        "endX" and "endY" to check for the players location (allows gates, pretty sure).
        "oldDist" for the nodes oldDist to help terrain_heap do distance calculations.
*/
void Trainer::dijkstra_side_node_adder_trainer(DijkstraNode *pathBoard, TerrainHeap *th, Map *m, int x, int y, int endX, int endY, int oldDist) {
    // offsets for all 8 directions (diagonals allowed)
    const int dx[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    const int dy[8] = {0, 0, -1, 1, -1, 1, -1, 1};

    for(int i = 0; i < 8; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        // check bounds
        if(nx < 0 || nx >= HEIGHT || ny < 0 || ny >= WIDTH) continue;

        // check if already visited
        int idx = (nx - 1) * (WIDTH - 2) + (ny - 1);
        if(pathBoard[idx].visited != -1) continue;

        // allow gates
        if(!(nx >= 1 && nx < HEIGHT - 1 && ny >= 1 && ny <= WIDTH - 1) || (nx == endX && ny == endY)) continue;

        // terrain cost
        char temp = m->mapTerrain[nx][ny];
        int value = getTerrainCost(temp);

        if(value != -1) {
            int didNodeUpdate = th->TerrainHeap::update_heap(nx, ny, value, oldDist);

            // update parent
            if(didNodeUpdate == 0) {
                pathBoard[idx].parentX = x;
                pathBoard[idx].parentY = y;
            }
        }
    }
}

/**
Essentially our dijkstra function for assignment-3. Tries to find the best path to the player.

Input:  "th" to allow usage of a heap.
        "pc" the player to find the best path to.
*/
void Trainer::player_path_finder_for_trainer(Player *pc, TerrainHeap *th) {
    if(pc->x <= 0 || pc->x >= HEIGHT - 1 || pc->y <= 0 || pc->y >= WIDTH - 1) return; // wait until player moves out of the gate

    // initialize heap distances
    for(int i = 1; i < HEIGHT - 1; i++) {
        for(int j = 1; j < WIDTH - 1; j++) {
            TerrainHeapItem thi;
            thi.dist = 10000000;
            thi.x = i;
            thi.y = j;
            if(pc->x == i && pc->y == j) { // the player is our start node
                thi.dist = 0;
            }
            th->add(&thi);
        }
    }

    // init dijkstra map based on trainer type (hiker or rival)
    DijkstraNode *distanceMap = nullptr;
    if(trainerType == TrainerType::Hiker) {
        distanceMap = m->hikerDistanceMap.data();
    } else {
        distanceMap = m->rivalDistanceMap.data();
    }
    for(int i = 1; i < HEIGHT - 1; i++) {
        for(int j = 1; j < WIDTH - 1; j++) {
            DijkstraNode tmpNode;
            tmpNode.x = i;
            tmpNode.y = j;
            tmpNode.parentX = -1;
            tmpNode.parentY = -1;
            tmpNode.visited = -1;
            tmpNode.distance = 10000000;
            distanceMap[(i - 1) * (WIDTH - 2) + (j - 1)] = tmpNode;
        }
    }

    int heapSize = th->TerrainHeap::get_size();
    while(heapSize != 0) {
        int x, y, oldDist;

        th->TerrainHeap::remove(&x, &y, &oldDist);
        heapSize = th->TerrainHeap::get_size();

        DijkstraNode &curr = distanceMap[(x - 1) * (WIDTH - 2) + (y - 1)];
        if(curr.visited == 1) continue;

        curr.visited = 1;

        dijkstra_side_node_adder_trainer(distanceMap, th, m, x, y, pc->x, pc->y, oldDist);

        curr.distance = oldDist;
    }
}

/**
Calculates the next move for the hiker or rival (type of trainer).

Input:  "pc" for the player.
Return: if program successful.
*/
int Trainer::trainer_calculate_move_hiker_and_rival(Player *pc) {
    TerrainHeap th(1700);
    
    // call dijkstra's
    player_path_finder_for_trainer(pc, &th);

    return 0;
}

/**
Calculates the next move for the pacer (type of trainer).
*/
void Trainer::trainer_calculate_move_pacer() {
    int tempX, tempY;

    if(this->oldX == -1 && this->oldY == -1) { // hasn't moved yet
        calculate_random_direction();
    }

    tempX = this->x + this->oldX;
    tempY = this->y + this->oldY;

    if(tempX <= 0 || tempX >= HEIGHT - 1 || tempY <= 0 || tempY >= WIDTH - 1 || getTerrainCost(this->m->mapTerrain[tempX][tempY]) == -1 || this->m->mapTrainers[tempX * WIDTH + tempY] != nullptr) { // in case we've hit a wall/bad terrain
        this->oldX *= -1;
        this->oldY *= -1;
        tempX = this->x + this->oldX;
        tempY = this->y + this->oldY;

        if(tempX <= 0 || tempX >= HEIGHT - 1 || tempY <= 0 || tempY >= WIDTH - 1) {
            tempX = this->x;
            tempY = this->y;
        }

    }   

    this->newX = tempX;
    this->newY = tempY;
}

/**
Calculates the next move for the wanderer (type of trainer).
*/
void Trainer::trainer_calculate_move_wanderer() {
    int count = 0;
    int tempX = this->x + this->oldX;
    int tempY = this->y + this->oldY;

    while ((tempX <= 0 || tempX >= HEIGHT - 1 || tempY <= 0 || tempY >= WIDTH - 1 || this->m->mapTerrain[tempX][tempY] != this->symbolOverrode || this->m->mapTrainers[tempX * WIDTH + tempY] != nullptr) && count != 20) { // keep going until we find a direction to travel
        calculate_random_direction();
        tempX = this->x + this->oldX;
        tempY = this->y + this->oldY;
        count++;
    }

    if(count != 20) { // in case we've spawned in a 1 tile region
        this->newX = this->x + this->oldX;
        this->newY = this->y + this->oldY;
    }
}

/**
Calculates the next more for the explorer (type of trainer).
*/
void Trainer::trainer_calculate_move_explorer() {
    int count = 0;
    int tempX = this->x + this->oldX;
    int tempY = this->y + this->oldY;

    while ((tempX <= 0 || tempX >= HEIGHT - 1 || tempY <= 0 || tempY >= WIDTH - 1 || symbol_value_checker_pacer_and_explorer(this->m->mapTerrain[tempX][tempY]) == -1 || this->m->mapTrainers[tempX * WIDTH + tempY] != nullptr) && count != 20) { // keep going until we find a direction to travel
        calculate_random_direction();
        tempX = this->x + this->oldX;
        tempY = this->y + this->oldY;
        count++;
    }

    if(count != 20) { // in case we've spawned in a 1 tile region
        this->newX = this->x + this->oldX;
        this->newY = this->y + this->oldY;
    }
}

/**
Helper for trainer pathing to calculate 1 of 8 random directions
*/
void Trainer::calculate_random_direction() {
    int randDir = (rand() % 8) + 1; // one of 8 directions the explorer can choose
    switch(randDir) {
        case 1: this->oldX = 1; this->oldY = 0; break;
        case 2: this->oldX = -1; this->oldY = 0; break;
        case 3: this->oldX = 0; this->oldY = 1; break;
        case 4: this->oldX = 0; this->oldY = -1; break;
        case 5: this->oldX = 1; this->oldY = 1; break;
        case 6: this->oldX = -1; this->oldY = 1; break;
        case 7: this->oldX = 1; this->oldY = -1; break;
        case 8: this->oldX = -1; this->oldY = -1; break;
        default: this->oldX = 0; this->oldY = 1; // in case something went wrong (it shouldn't)
    }
}

/**
Prints trainer map information to specified stream.

Input:  "o" is the stream to fill with trainer information
Return: the updated stream.
*/
std::ostream &Trainer::print(std::ostream &o) const {
    return o << "Trainer at coords (" << this->x << "," << this->y << ") in the map";
}

