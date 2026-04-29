/**
My terrain_generator interface for making each terrain grid for every map.

Author: Westly Orr
Last Updated: 3/26/2026
*/

#ifndef TERRAIN_GENERATOR_H
#define TERRAIN_GENERATOR_H

#include <array>
#include <vector>
#include "global_vars.h"

// === FORWARD REFERENCES ===
class Trainer;
class TrainerHeap;
class TerrainHeap;
class Player;
class WorldMap;
struct DijkstraNode;

/*
Used to store this process in a map for world map to access later.
*/
class Map {
    public:
        int x, y;

        int northGate, southGate, eastGate, westGate;

        int mapCoordX, mapCoordY;

        int pokemonLevel;

        // not constant!
        int TIMER_FOR_TIPS = 0; // for now, resets upon opening a new map
        int LASTTIP = 0; // keeps track of the last tip to print

        std::array<std::array<char, WIDTH>, HEIGHT> mapTerrain; // stores the char array of the terrain

        std::vector<Trainer*> mapTrainers; // stores all the trainers

        TrainerHeap* movementQueue = nullptr; // used to cycle through trainer's movement

        std::vector<DijkstraNode> hikerDistanceMap;
        std::vector<DijkstraNode> rivalDistanceMap;

        static constexpr int TIPS_LIST_SIZE = 3; // size of our tip list
        static constexpr int INF = 10000000; // used for initial dijkstra node values

        static constexpr int offsets[4][4][2] = { // ends our if-statement madness and helps our place_pokimart_and_pokicenter()
            {{-1, 0}, {-2, 0}, {-1, -1}, {-2, -1}}, // top left
            {{-1, 0}, {-2, 0}, {-1, 1}, {-2, 1}}, // top right
            {{1, 0}, {2, 0}, {1, 1}, {2, 1}}, // bottom right
            {{1, 0}, {2, 0}, {1, -1}, {2, -1}}, // bottom left
        };

        ~Map();

        void init_map(int mapCoordX, int mapCoordY, WorldMap &wm);

        void paint_board(Player *pc, bool clearScreen, bool printMapInfo);

        int symbol_value_checker(char symbol);

        TerrainHeap *gate_path_generator_dijkstras(TerrainHeap *th, int startX, int startY, int endX, int endY);

        void create_board(int &north, int &south, int &east, int &west, int oldNorth, int oldSouth, int oldEast, int oldWest, double difficulty);

    private: 
        void create_terrain_seed_spawns();

        void place_pokimart_and_pokicenter(double difficulty);

        void dijkstra_side_node_adder(DijkstraNode pathBoard[HEIGHT][WIDTH], TerrainHeap *th, int x, int y, int endX, int endY, int oldDist);

        void print_player_tip();
};

#endif