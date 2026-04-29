#ifndef TRAINER_H
#define TRAINER_H

/**
This is the trainer's header file.

Author: Westly Orr
Last Updated: 4/9/2026
*/

#include <ostream>
#include <vector>
#include "character.h"
#include "pokemon.h"

class Map;
class TerrainHeap;
class Player;
class DijkstraNode;

/*
Enum of all trainer types
*/
enum class TrainerType : char {
    Hiker = 'h',
    Rival = 'r',
    Swimmer = 'i',
    Pacer = 'p',
    Explorer = 'e',
    Wanderer = 'w',
    Sentry = 's'
};

class Trainer : public Character {
    public:
        Trainer(TrainerType type, WorldMap &wm);

        ~Trainer() override;

        // Trainer State
        TrainerType trainerType;
        char symbolOverrode = '\0'; // to keep track of old symbols on the board the trainer replaced
        int sequenceNumber = 0;
        bool isDefeated = false;

        // Trainer's Pokemon
        std::vector<Pokemon> trainersPokemon;

        // Movement Costs
        static int hikerCost[256];
        static int rivalCost[256];
        static int swimmerCost[256];
        static int pacerExplorerCost[256];
        static void initTerrainCosts();
        
        // Symbol Value Helpers
        int symbol_value_checker_hiker(char symbol);
        int symbol_value_checker_rival(char symbol);
        int symbol_value_checker_swimmer(char symbol);
        int symbol_value_checker_pacer_and_explorer(char symbol);
        int symbol_value_checker_wanderer();
        int getTerrainCost(char type);

        // Pathfinding Helpers
        void dijkstra_side_node_adder_trainer(DijkstraNode *pathBoard, TerrainHeap *th, Map *m, int x, int y, int endX, int endY, int oldDist);
        void player_path_finder_for_trainer(Player *pc, TerrainHeap *th);

        // Movement Calculation
        int trainer_calculate_move_hiker_and_rival(Player *pc);
        void trainer_calculate_move_pacer();
        void trainer_calculate_move_wanderer();
        void trainer_calculate_move_explorer();
        void calculate_random_direction();

        // Error handling
        std::ostream &print(std::ostream &o) const override;
};

#endif