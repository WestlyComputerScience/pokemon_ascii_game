#ifndef PLAYER_H
#define PLAYER_H

/**
This is the player's header file.

Author: Westly Orr
Last Updated: 4/17/2026
*/

#include <ostream>
#include <vector>
#include "character.h"
#include "pokemon.h"

class Map;

class Player : public Character {
    public:
        char symbolPlayerOverrode;
        std::vector<Pokemon> playersPokemon;
        std::vector<Pokemon> playersReservePokemon;

        int potionCount;
        int reviveCount;
        int pokeballCount;

        // Constructor
        Player(Map *m);

        ~Player();

        void move();

        int symbol_value_checker(char symbol);

        void spawn_after_fly_command(Map *m);

        std::ostream &print(std::ostream &o) const override;

    private:

        void print_terrain_movement_error(char terrainType);

};

#endif