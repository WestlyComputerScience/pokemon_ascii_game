/**
This is the world map interface class that contains a struct consisting of our 2D array. Preferably you only need to make 1 world map.

Author: Westly Orr
Last Updated: 4/27/2026
*/

#ifndef WORLD_MAP_H
#define WORLD_MAP_H

#include "input.h"
#include "csv_reader.h"

// ====== CONSTANTS ======
constexpr int MAP_WIDTH = 401; // total map size horizontally
constexpr int MAP_HEIGHT = 401; // total map size vertically
constexpr int SMALL_DELAY_COST_FOR_TRAINER_MOVEMENT = 20; // adjusts when trainer/player shouldn't make a move

// ===== FORWARD DECLARATIONS ======
class Map;
class Player;
class Trainer;

class WorldMap {
    public:
        Map *worldMapGrid[MAP_HEIGHT][MAP_WIDTH]; // our 2D array for the world map
        int x, y; // coords of the worldMap;
        bool startGameLoop;
        bool isPlayerCreated;
        Input *input;
        Player *pc;

        // csv's for pokemon info
        CsvReader pokemonCsv;
        CsvReader movesCsv;
        CsvReader pokemonMovesCsv;
        CsvReader pokemonSpeciesCsv;
        CsvReader experienceCsv;
        CsvReader typeNamesCsv;
        CsvReader pokemonStatsCsv;
        CsvReader statsCsv;
        CsvReader pokemonTypesCsv;

        // Constructor and Destructor
        WorldMap();
        ~WorldMap();

        // Map Management
        int reserve_map_space(int x, int y);
        int generate_map(int startX, int startY, int numOfTrainers);
        void move_maps(Player *pc, int isNorthGate, int isSouthGate, int isWestGate, int isEastGate, bool *didTraverse);

        // Trainer Logic
        int spawn_trainers(Map *m, int numOfTrainers);
        int generate_num_of_trainers();

        // Movement System
        void move_trainers_and_players(Player *pc);

        // helper for pokemon
        int calculatePokemonLevel();

    private:
        // helper for movement system
        void init_movementQueue(Map *m, Player *pc);

        // game loop
        void run_game_loop(Player *pc);
};

#endif