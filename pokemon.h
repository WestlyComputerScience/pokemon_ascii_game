#ifndef POKEMON
#define POKEMON

/**
The pokemon header file.

Author: Westly Orr
Last Updated: 4/14/2026
*/

#include "csv_reader.h"
#include "world_map.h"

class Pokemon {
    public:
        std::string name;
        int id;
        int speciesId;
        int level;

        int currentHp;

        // actual stat for pokemon
        int hp;
        int attack;
        int defense;
        int speed;
        int spAttack;
        int spDefense;

        // base stat for pokemon
        int baseHp;
        int baseAttack;
        int baseDefense;
        int baseSpeed;
        int baseSpAttack;
        int baseSpDefense;

        // individual stat (IV) for pokemon
        int hpIV;
        int attackIV;
        int defenseIV;
        int speedIV;
        int spAttackIV;
        int spDefenseIV;

        // I'll follow the rule that pokemon must have at least 2 moves
        std::vector<Moves> pokemonMoves;

        // bonus information
        bool isMale;
        bool isShiny;

        Pokemon(int level, const WorldMap &wm);
        ~Pokemon();

    private:
        int computeHp();
        void computeOtherStat(int base, int iv, int &result);
};



#endif