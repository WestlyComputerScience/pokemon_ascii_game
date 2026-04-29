#include <cstdio>
#include <cstdlib>
#include <unistd.h> // allows usleep()
#include <ncurses.h>
#include "world_map.h"
#include "terrain_generator.h"
#include "trainer.h"
#include "terrain_heap.h"
#include "player.h"
#include "global_vars.h"
#include "trainer_heap.h"
#include "input.h"
#include "csv_reader.h"

/**
This is my world map class which contains a 2D array of pointers to NULL to start with. It can be initialized, destroyed, and serves
as a gateway to the terrain_generator class to create a map.

Author: Westly Orr
Last Updated: 4/27/2026
*/

struct MoveOption { // private struct to help trainers not blob up as much
    int x;
    int y;
    int score; // ranks the best move with a little bit of randomness. The best way to describe it is instead of trainers following a line, they form a "swirl" instead
};

/*
Initializes the world map.
*/
WorldMap::WorldMap() : pokemonCsv((char *)"pokemon"), movesCsv((char *)"moves"), pokemonMovesCsv((char *)"pokemon_moves"), pokemonSpeciesCsv((char *)"pokemon_species"), experienceCsv((char *)"experience"),
                       typeNamesCsv((char *)"type_names"), pokemonStatsCsv((char *)"pokemon_stats"), statsCsv((char *)"stats"), pokemonTypesCsv((char *)"pokemon_types") { // avoids default constructor (I don't have one, lol)
    for(int i = 0; i < MAP_HEIGHT; i++) { // init all maps in world map to null
        for(int j = 0; j < MAP_WIDTH; j++) {
            this->worldMapGrid[i][j] = nullptr;
        }
    }
    this->x = 200;
    this->y = 200;
    this->startGameLoop = false;
    this->isPlayerCreated = false;
    this->input = new Input();

    this->pc = nullptr;
    this->generate_map(200, 200, 0); // NOTE: start trainers is 0!
    this->pc = new Player(this->worldMapGrid[this->x][this->y]);
    isPlayerCreated = true;
    this->input->start_screen_and_let_player_choose_pokemon(*this);

    Trainer::initTerrainCosts(); // initializes terrain costs for dijkstra's

    this->startGameLoop = true;
    WorldMap::init_movementQueue(this->worldMapGrid[this->x][this->y], this->pc);
    this->run_game_loop(this->pc);
}

/*
Destroys the world map.
*/
WorldMap::~WorldMap() {
    for(int i = 0; i < MAP_HEIGHT; i++) { // init all maps in world map to null
        for(int j = 0; j < MAP_WIDTH; j++) {
            Map *m = worldMapGrid[i][j];
            if(m != nullptr) {
                // free trainer map
                for(int k = 0; k < HEIGHT * WIDTH; k++) {
                    delete m->mapTrainers[k];
                    m->mapTrainers[k] = nullptr;
                }
                m->mapTrainers.clear();

                if(m->movementQueue) {
                    delete m->movementQueue;
                    m->movementQueue = nullptr;
                }

                // then free the map
                delete(m);
                worldMapGrid[i][j] = nullptr;
            }
        }
    }
    delete this->input;
    delete this->pc;
    this->input = nullptr;
}

/**
Gives us a heap array of the player and the trainers in the map to get movement for.

Input:  "m" is the map to get movement calculations from.
        "pc" is to keep track of the player.
*/
void WorldMap::init_movementQueue(Map *m, Player *pc) {
    if (m->movementQueue) {
        delete m->movementQueue;
        m->movementQueue = nullptr;
    }

    m->movementQueue = new TrainerHeap(1700);

    // get all trainers from the map inside the heap
    for(int i = 1; i < HEIGHT - 1; i++) {
        for(int j = 1; j < WIDTH - 1; j++) {
            Trainer *t = m->mapTrainers[i * WIDTH + j];
            if(t != nullptr) {
                TrainerHeapItem thi;
                thi.t = t;
                thi.pc = nullptr;
                thi.movementCost = 0;
                thi.sequenceNumber = t->sequenceNumber;
                m->movementQueue->add(&thi);
            }
        }
    }

    TrainerHeapItem playerItem;
    playerItem.t = nullptr;
    playerItem.pc = pc;
    playerItem.movementCost = 0;
    playerItem.sequenceNumber = 0;
    m->movementQueue->add(&playerItem);
}

/**
Calculates the move for the player (for now) and the trainers upon a new interval of time. As per assignment-4, this method runs forever.

Input:  "pc" is the player.
        "m" is the map to update movements for.
*/
void WorldMap::move_trainers_and_players(Player *pc) {
    int quit_game, pc_moved, i, targetX, targetY, cost, dx, dy, currentDist, didMove, justFinishedBattle;
    justFinishedBattle = 0;
    quit_game = 0;
    Map *m = pc->m; // gets our map to update for the world map
    
    m->Map::paint_board(pc, true, true);
    while(!quit_game) {
        m = pc->m; // since map could've updated
        TrainerHeapItem thi;

        int successfulRemove = m->movementQueue->TrainerHeap::remove(&thi); // get our best movement cost trainer/player
        if(successfulRemove == -1) continue;
        pc_moved = 0;

        // we need to potentially (if nobody is in the way), update the location on the map of the player/trainers. Aka they won't move if someone is in their optimal path.
        if(thi.t != nullptr && !thi.t->isDefeated) { // if it's a trainer and not defeated, it's allowed a move!
            targetX = thi.t->x;
            targetY = thi.t->y;

            if(static_cast<char>(thi.t->trainerType) == 'h' || static_cast<char>(thi.t->trainerType) == 'r') {

                if(static_cast<char>(thi.t->trainerType) == 'h') {
                    currentDist = thi.t->m->hikerDistanceMap[(thi.t->x - 1) * (WIDTH - 2) + (thi.t->y - 1)].distance;
                } else { // rival
                    currentDist = thi.t->m->rivalDistanceMap[(thi.t->x - 1) * (WIDTH - 2) + (thi.t->y - 1)].distance;
                }

                MoveOption options[8];
                int optionCount = 0;
                for(dx = -1; dx <= 1; dx++) {
                    for(dy = -1; dy <= 1; dy++) {
                        if(dx == 0 && dy == 0) {
                            continue;
                        }

                        int nx = thi.t->x + dx;
                        int ny = thi.t->y + dy;

                        if(nx < 1 || nx > HEIGHT - 2 || ny < 1 || ny > WIDTH - 2) {
                            continue;
                        }

                        int dist;
                        if(static_cast<char>(thi.t->trainerType) == 'h') {
                            dist = thi.t->m->hikerDistanceMap[(nx - 1) * (WIDTH - 2) + (ny - 1)].distance;
                        } else {
                            dist = thi.t->m->rivalDistanceMap[(nx - 1) * (WIDTH - 2) + (ny - 1)].distance;
                        }

                        if(dist == -1) {
                            continue;
                        }

                        int score = 0;
                        // want closer to player
                        score += (currentDist - dist) * 100;
                        // slight randomness
                        score += rand() % 400;
                        // We don't want occupied tiles
                        if(m->mapTrainers[nx * WIDTH + ny] != nullptr) {
                            score -= 1000;
                        }

                        if(m->mapTerrain[nx][ny] == '@' && m->mapTrainers[nx * WIDTH + ny] != nullptr) { // trainer is already standing there (dead or alive)
                            score -= 100000000;
                        }

                        if(m->mapTerrain[nx][ny] == '@') {
                            score += 10000;
                        }

                        MoveOption tempMove;
                        tempMove.x = nx;
                        tempMove.y = ny;
                        tempMove.score = score;
                        options[optionCount++] = tempMove;
                    }
                }

                if(optionCount > 0) {
                    int bestIndex = 0;
                    for(i = 1; i < optionCount; i++) {
                        if(options[i].score > options[bestIndex].score) {
                            bestIndex = i;
                        }
                    }
                    targetX = options[bestIndex].x;
                    targetY = options[bestIndex].y;
                    if(targetX == pc->x && targetY == pc->y) { // trainer has found the player
                        this->input->simulate_trainer_battle(*this, *thi.t);
                        justFinishedBattle = 1;
                        thi.t->isDefeated = 1;
                        m->Map::paint_board(pc, true, true);
                    }
                }
                // else they stay in place

            } else if(static_cast<char>(thi.t->trainerType) == 'p') { // pacer
                thi.t->Trainer::trainer_calculate_move_pacer();
                targetX = thi.t->newX;
                targetY = thi.t->newY;
            } else if(static_cast<char>(thi.t->trainerType) == 'e') { // explorer
                thi.t->Trainer::trainer_calculate_move_explorer();
                targetX = thi.t->newX;
                targetY = thi.t->newY;
            } else if(static_cast<char>(thi.t->trainerType) == 's') { // sentry
                thi.t->newX = thi.t->x; // doesn't move
                thi.t->newY = thi.t->y;
                targetX = thi.t->newX;
                targetY = thi.t->newY;
            } else if(static_cast<char>(thi.t->trainerType) == 'w') { // wanderer
                thi.t->Trainer::trainer_calculate_move_wanderer();
                targetX = thi.t->newX;
                targetY = thi.t->newY;
            } else { // swimmer
                thi.t->Trainer::trainer_calculate_move_wanderer(); // I'll leave it like this for now (very similar to wanderer)
                targetX = thi.t->newX;
                targetY = thi.t->newY;
            }
            
            // check for any overlapping of other trainers
            if(m->mapTrainers[targetX * WIDTH + targetY] == nullptr) {
                // apply movement cost
                if(static_cast<char>(thi.t->trainerType) == 'h') { // hiker
                    cost = thi.t->Trainer::symbol_value_checker_hiker(thi.t->m->mapTerrain[targetX][targetY]);
                } else if(static_cast<char>(thi.t->trainerType) == 'r') { // rival
                    cost = thi.t->Trainer::symbol_value_checker_rival(thi.t->m->mapTerrain[targetX][targetY]);
                } else if(static_cast<char>(thi.t->trainerType) == 'p') { // pacer
                    cost = thi.t->Trainer::symbol_value_checker_pacer_and_explorer(thi.t->m->mapTerrain[thi.t->newX][thi.t->newY]);
                } else if(static_cast<char>(thi.t->trainerType) == 'e') { // explorer
                    cost = thi.t->Trainer::symbol_value_checker_pacer_and_explorer(thi.t->m->mapTerrain[thi.t->newX][thi.t->newY]);
                } else if(static_cast<char>(thi.t->trainerType) == 's') { // sentry
                    cost = 25; // keep them flowing in the heap
                } else if(static_cast<char>(thi.t->trainerType) == 'w') { // wanderer
                    cost = thi.t->Trainer::symbol_value_checker_wanderer();
                } else { // swimmer
                    cost = thi.t->Trainer::symbol_value_checker_swimmer(thi.t->m->mapTerrain[thi.t->newX][thi.t->newY]);
                }

                if(cost != -1) {
                    thi.movementCost += cost;
                    m->mapTrainers[thi.t->x * WIDTH + thi.t->y] = nullptr; // assign old spot to NULL

                    thi.t->newX = targetX; // update trainers coords
                    thi.t->newY = targetY;

                    thi.t->x = targetX;
                    thi.t->y = targetY;

                    m->mapTrainers[targetX * WIDTH + targetY] = thi.t; // put trainer in new location on the map
                } else {
                    thi.movementCost += SMALL_DELAY_COST_FOR_TRAINER_MOVEMENT; // delay movement by a little
                }
                
            } else {
                thi.movementCost += SMALL_DELAY_COST_FOR_TRAINER_MOVEMENT; // in case it was unable to move
            }
        } else { // if it's the player's turn
            // move_player(pc);
            didMove = 0;
            while(!didMove && !quit_game) { // don't update board unless player moves
                if(justFinishedBattle) { // don't print if just finished a battle to still show info to player
                    justFinishedBattle = 0;
                } else {
                    m->Map::paint_board(pc, true, true);
                }
                if(this->input->Input::perform_action_on_input(*this, pc, &didMove)) {
                    quit_game = 1;
                }

                if(didMove) {
                    // m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
                    pc->x = pc->newX;
                    pc->y = pc->newY;
                    pc->symbolPlayerOverrode = m->mapTerrain[pc->x][pc->y];
                    // m->mapTerrain[pc->x][pc->y] = '@';

                    cost = pc->Player::symbol_value_checker(m->mapTerrain[pc->newX][pc->newY]);
                    if(cost != -1) {
                        thi.movementCost += cost;
                    } else {
                        thi.movementCost += SMALL_DELAY_COST_FOR_TRAINER_MOVEMENT; // in case it was unable to move
                    }
                    pc_moved = 1; // the player moved (in case it's stuck in a spot, the program keeps running)
                }

                if(m->mapTrainers[pc->x * WIDTH + pc->y] != nullptr && !m->mapTrainers[pc->x * WIDTH + pc->y]->isDefeated) { // initiate the battle!
                    this->input->simulate_trainer_battle(*this, *m->mapTrainers[pc->x * WIDTH + pc->y]);
                    justFinishedBattle = 1;
                    m->mapTrainers[pc->x * WIDTH + pc->y]->isDefeated = 1;
                    m->Map::paint_board(pc, true, true);
                }
            }
            if(!justFinishedBattle) {
                m->Map::paint_board(pc, true, true);
            }
        }

        if((thi.t != nullptr && !thi.t->isDefeated) || thi.pc != nullptr) { // only add back players and non-defeated trainers to the heap
            m->movementQueue->TrainerHeap::add(&thi);
        }

        int didHiker = 1;
        int didRival = 1;
        if(pc_moved) {
            for(i = 0; i < HEIGHT * WIDTH; i++) {
                Trainer *t = m->mapTrainers[i];
                if(t && static_cast<char>(t->trainerType) == 'h' && didHiker) {
                    t->Trainer::trainer_calculate_move_hiker_and_rival(pc);
                    didHiker = 0;
                } else if(t && static_cast<char>(t->trainerType) == 'r' && didRival) {
                    t->Trainer::trainer_calculate_move_hiker_and_rival( pc);
                    didRival = 0;
                }
            }
        }
    }
}

/*
Generates a map in the world map (relies on terrain_generator in doing so). This functions job also includes difficulty calculations for pokimarts/pokicenters and
assists in gate logic.

Input:  "wm" the world map to initialize.
        "startX" and "startY" are for the coordinates for the map to generate on the worldMapGrid.
        "numOfTrainers" to specify how many trainers to spawn
Return: if program successful.
*/
int WorldMap::generate_map(int startX, int startY, int numOfTrainers) { // "startX" and "startY" are for the coordinates for the map to generate
    Map *m; // needs to be a pointer, otherwise will be destroyed once you leave the heap (also my grid stores pointers, not structs, so can't save it there)
    int manhattanDistance, north, south, east, west;
    double difficulty;

    int tempX = startX - 200;
    int tempY = startY - 200;
    if(tempX == 0 && tempY == 0) {
        manhattanDistance = 0;
    }
    else if(tempX > 0 && tempY > 0) {
        manhattanDistance = (tempX) + (tempY);
    } else if (tempX < 0 && tempY < 0) {
        manhattanDistance = (0 - tempX) + (0 - tempY);
    } else if (tempX < 0 && tempY > 0) {
        manhattanDistance = (0 - tempX) + (tempY);
    } else { // tempX > 0 && tempY < 0
        manhattanDistance = (tempX) + (0 - tempY);
    }

    // used for determining whether or not to place pokicenters and pokimarts
    if(manhattanDistance == 0) {
        difficulty = 1; // 100% chance of pokimart and pokicenter
    } else {
        difficulty = (((-1.0 * (45.0 * manhattanDistance)) / 200.0) + 50.0) / 100.0;
    }

    if(difficulty < 0.05) {
        difficulty = 0.05;
    }

    if(worldMapGrid[startX][startY] != nullptr) {
        return -1; // It's already been generated
    }

    m = new Map();
    if(!m) {
        return -1;
    }
    m->Map::init_map(startX - 200, startY - 200, *this);

    m->x = startX;
    m->y = startY;

    north = south = east = west = -1; // we'll use them to temporarily store old gate values as well
    if(startX == 200 && startY == 200) { // if start
        m->Map::create_board(north, south, east, west, -1, -1, -1, -1, difficulty);
    } else { // we need to (potentially) pair some gates
        if(startX + 1 < 401 && worldMapGrid[startX + 1][startY] != nullptr) {
            south = worldMapGrid[startX + 1][startY]->northGate;
        }
        if (startX - 1 >= 0 && worldMapGrid[startX - 1][startY] != nullptr) {
            north = worldMapGrid[startX - 1][startY]->southGate;
        }
        if (startY + 1 < 401 && worldMapGrid[startX][startY + 1] != nullptr) {
            east = worldMapGrid[startX][startY + 1]->westGate;
        }
        if (startY - 1 >= 0 && worldMapGrid[startX][startY - 1] != nullptr) {
            west = worldMapGrid[startX][startY - 1]->eastGate;
        }
        if(startX == 400) {
            south = -2;
        }
        if(startX == 0) {
            north = -2;
        }
        if(startY == 400) {
            east = -2;
        }   
        if(startY == 0) {
            west = -2;
        }
        m->Map::create_board(north, south, east, west, north, south, east, west, difficulty);
    }

    m->northGate = north; // updates maps memory of gate locations
    m->southGate = south;
    m->eastGate = east;
    m->westGate = west;

    this->worldMapGrid[startX][startY] = m; // adds the newely generated map to our world map

    WorldMap::spawn_trainers(this->worldMapGrid[this->x][this->y], numOfTrainers);

    if (this->pc != nullptr) {
        WorldMap::init_movementQueue(this->worldMapGrid[this->x][this->y], this->pc);
    }
    return 0;
}

/**
Calculates the random number of trainers a map should spawn, and spawns them in on the map.
*/
int WorldMap::spawn_trainers(Map *m, int numOfTrainers) {
    int i;

    if(numOfTrainers <= 0) { // don't spawn any trainers
        return 0;
    } else if(numOfTrainers == 1) { // always spawn at least a rival
        new Trainer(TrainerType::Rival, *this);
        trainer_sequence_number++;
    } else { // >= 2 trainers
        new Trainer(TrainerType::Rival, *this);
        new Trainer(TrainerType::Hiker, *this);
        trainer_sequence_number += 2;

        i = 3;
        while(i <= numOfTrainers) {
            int type = (rand() % 7) + 1;
            switch(type) {
                case 1:
                    new Trainer(TrainerType::Rival, *this); // rival
                    break;
                case 2:
                    new Trainer(TrainerType::Hiker, *this); // hiker
                    break;
                case 3:
                    new Trainer(TrainerType::Wanderer, *this); // wanderer
                    break;
                case 4:
                    new Trainer(TrainerType::Pacer, *this); // pacer
                    break;
                case 5:
                    new Trainer(TrainerType::Explorer, *this); // explorer
                    break;
                case 6:
                    new Trainer(TrainerType::Sentry, *this); // sentry
                    break;
                default:
                    new Trainer(TrainerType::Swimmer, *this); // swimmer
            }
            trainer_sequence_number++;
            i++;
        }
    }
    return 0;
}

/**
Generates trainers based on distance away from spawn.

Return: number of generated trainers based on distance from spawn.
*/
int WorldMap::generate_num_of_trainers() {
    int distance = abs(this->x) + abs(this->y);
    int base = 5;
    int maxExtra = 12;

    int numTrainers = base + (maxExtra * distance) / (distance + 10);
    numTrainers += rand() % 3;

    return numTrainers;
}

/**
Moves the player across the world map, potentially generating a new one if a prior didn't exist.

Input:  "pc" is the player to move maps
        "isNorthGate", "isSouthGate", "isWestGate", and "isEastGate" are used to track where to move relative to the world map.
*/
void WorldMap::move_maps(Player *pc, int isNorthGate, int isSouthGate, int isWestGate, int isEastGate, bool *didTraverse) {
    *didTraverse = true;
    if(isNorthGate != -1) {
        if(this->x - 1 >= 0 && this->x - 1 < MAP_HEIGHT && this->worldMapGrid[this->x - 1][this->y] != nullptr) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode; // puts back the tile the player was standing on
            this->x = this->x - 1;
            pc->x = HEIGHT - 2;
            pc->y = isNorthGate;
        } else if(this->x - 1 >= 0 && this->x - 1 < MAP_HEIGHT) { // we need to generate the map
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->x = this->x - 1;
            pc->x = HEIGHT - 2;
            pc->y = isNorthGate;
            int numOfTrainers = this->generate_num_of_trainers();
            this->generate_map(this->x, this->y, numOfTrainers);
        } else {
            *didTraverse = false;
        }
    } else if(isSouthGate != -1) {
        if(this->x + 1 >= 0 && this->x + 1 < MAP_HEIGHT && this->worldMapGrid[this->x + 1][this->y] != nullptr) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->x = this->x + 1;
            pc->x = 1;
            pc->y = isSouthGate;
        } else if(this->x + 1 >= 0 && this->x + 1 < MAP_HEIGHT) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->x = this->x + 1;
            pc->x = 1;
            pc->y = isSouthGate;
            int numOfTrainers = this->generate_num_of_trainers();
            this->generate_map(this->x, this->y, numOfTrainers);
        } else {
            *didTraverse = false;
        }
    } else if(isWestGate != -1) {
        if(this->y - 1 >= 0 && this->y - 1 < MAP_WIDTH && this->worldMapGrid[this->x][this->y - 1] != nullptr) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->y = this->y - 1;
            pc->x = isWestGate;
            pc->y = WIDTH - 2;
        } else if(this->y - 1 >= 0 && this->y - 1 < MAP_WIDTH) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->y = this->y - 1;
            pc->x = isWestGate;
            pc->y = WIDTH - 2;
            int numOfTrainers = this->generate_num_of_trainers();
            this->generate_map(this->x, this->y, numOfTrainers);
        } else {
            *didTraverse = false;
        }
    } else { // east gate
        if(this->y + 1 >= 0 && this->y + 1 < MAP_WIDTH && this->worldMapGrid[this->x][this->y + 1] != nullptr) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->y = this->y + 1;
            pc->x = isEastGate;
            pc->y = 1;
        } else if(this->y + 1 >= 0 && this->y + 1 < MAP_WIDTH) {
            pc->m->mapTerrain[pc->x][pc->y] = pc->symbolPlayerOverrode;
            this->y = this->y + 1;
            pc->x = isEastGate;
            pc->y = 1;
            int numOfTrainers = this->generate_num_of_trainers();
            this->generate_map(this->x, this->y, numOfTrainers);
        } else {
            *didTraverse = false;
        }
    }
    if(*didTraverse) {
        pc->m = this->worldMapGrid[this->x][this->y];
        // pc->symbolPlayerOverrode = pc->m->mapTerrain[pc->x][pc->y];
        // pc->m->mapTerrain[pc->x][pc->y] = '@'; // replace with player's symbol
        pc->newX = pc->x;
        pc->newY = pc->y;
        pc->m->Map::paint_board(pc, true, true);
    }
}

/**
Runs the game and make sure it's only called once with the help of startGameLoop == true.

Input:  "pc" is the player to keep track of.
*/
void WorldMap::run_game_loop(Player *pc) {
    this->move_trainers_and_players(pc);
}

/**
Calculates the level the pokemons should be in the map.

Return: the level of the pokemon, on a scale from 1-100.
*/
int WorldMap::calculatePokemonLevel() {
    int distance = std::abs(this->x - 200) + std::abs(this->y - 200);

    int minLevel, maxLevel;
    if (distance <= 200) {
        minLevel = 1;
        maxLevel = std::max(1, distance / 2);
    } else {
        minLevel =  std::max(1, (distance - 200) / 2);
        maxLevel = 100;
    }

    if (minLevel > maxLevel) {
        std::swap(minLevel, maxLevel); // I was previously having issues, mostly just a safety measure
    }

    if (!(maxLevel >= minLevel)) {
        mvprintw(23, 0, (char *)"An error occured during calculating the pokemon's level. It generated minLevel:%d and maxLevel:%d", minLevel, maxLevel);
        refresh();
        getch();
    }

    return (rand() % (maxLevel - minLevel + 1)) + minLevel; // return random level in valid range
}