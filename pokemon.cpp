#include <vector>
#include "csv_reader.h"
#include "pokemon.h"
#include "world_map.h"
#include <ncurses.h>
#include <unordered_set> // Note: I was having a duplicate move issue, this was the intended issue to solve it

/**
The pokemon class, for well, storing pokemon information and handling their spawn information.

Author: Westly Orr
Last Updated: 4/14/2026
*/

/**
Required param constructor for the pokemon.

Input:  "wm" to get CsvReader access.
        "id" is the pokemon's species id.
        "level" is the level to assign the pokemon.
*/
Pokemon::Pokemon(int level, const WorldMap &wm) {
    // default stats
    this->level = level;

    // upgrade level until 2 moves available

    // bonus stats
    this->isMale = rand() % 2;
    this->isShiny = (rand() % 8192 == 0);

    // csv stats
    int tempIdIndex = (int) (rand() % wm.pokemonCsv.pokemonCsvData.size());
    this->id = wm.pokemonCsv.pokemonCsvData[tempIdIndex].id;
    bool pokemonBaseDataIsFound = false;
    for(const auto &row : wm.pokemonCsv.pokemonCsvData) {
        if(row.id == this->id) {
            this->name = row.identifier;
            this->speciesId = row.species_id;
            pokemonBaseDataIsFound = true;
            break;
        }
    }

    if (!pokemonBaseDataIsFound) { // in case it wasn't found
        mvprintw(23, 0, "Pokemon with id %d was not found", this->id);
        refresh();
        getch(); // don't take input, just allows me to see the issue
    }

    // get all possible moves
    std::unordered_set<int> possibleMovesSet;
    do {
        possibleMovesSet.clear();
        for (const auto &row : wm.pokemonMovesCsv.pokemonMovesCsvData) {
            if (row.pokemon_id == this->speciesId && row.pokemon_move_method_id == 1 && row.level <= this->level) {
                possibleMovesSet.insert(row.move_id);
            }
        }
        if(possibleMovesSet.size() < 1 && this->level < 100) { // up the level to potentially gain access to more moves (cap at level 100 in case it has no moves?)
            this->level++;
        }
    } while (possibleMovesSet.size() < 1 && this->level < 100);

    std::vector<int> possibleMoves(possibleMovesSet.begin(), possibleMovesSet.end());
    if (possibleMoves.empty()) { // if no moves
        // add struggle (id = 165)
        for (const auto &row : wm.movesCsv.movesCsvData) {
            if (row.id == 165) {
                this->pokemonMoves.push_back(row);
                break;
            }
        }
    } else {
        for(int i = possibleMoves.size() - 1; i > 0; i--) { // simple Fisher-Yates array shuffle
            int j = std::rand() % (i + 1);
            std::swap(possibleMoves[i], possibleMoves[j]);
        }
        int totalPossibleMoveCount = std::min(2, (int) possibleMoves.size());

        for(int i = 0; i < totalPossibleMoveCount; i++) { // add our 2 random moves to the pokemon's moveset
            for (const auto &row : wm.movesCsv.movesCsvData) {
                if (row.id == possibleMoves[i]) { // if id's match
                    this->pokemonMoves.push_back(row); // get our move :D
                    break;
                }
            }
        }
    }

    // load base stats from CSV
    // Info for my dumbass: stats.csv describes what each stat id goes. Pokemon stat maps the id with a base stat (i.e. stats tells us 1 = hp, and pokemonStats tells us the actual value for the pokemon)
    for(const auto &row : wm.pokemonStatsCsv.pokemonStatsCsvData) { // for each vector "row"
        if(row.pokemon_id != this->speciesId) continue; // we need it to match our pokemons id

        switch(row.stat_id) {
            case 1: this->baseHp = row.base_stat; break; // hp
            case 2: this->baseAttack = row.base_stat; break; // attack
            case 3: this->baseDefense = row.base_stat; break; // defense
            case 4: this->baseSpAttack = row.base_stat; break; // spAttack
            case 5: this->baseSpDefense = row.base_stat; break; // spDefense
            case 6: this->baseSpeed = row.base_stat; break; // speed
        }
    }

    // get the base for each stat
    this->hpIV = rand() % 16;
    this->attackIV = rand() % 16;
    this->defenseIV = rand() % 16;
    this->speedIV = rand() % 16;
    this->spAttackIV = rand() % 16;
    this->spDefenseIV = rand() % 16;

    // debug just in case
    this->attack = -1;
    this->defense = -1;
    this->speed = -1;
    this->spAttack = -1;
    this->spDefense = -1;

    // compute the pokemon's individual stats
    this->hp = computeHp();
    this->currentHp = this->hp;
    computeOtherStat(this->baseAttack, this->attackIV, this->attack);
    computeOtherStat(this->baseDefense, this->defenseIV, this->defense);
    computeOtherStat(this->baseSpeed, this->speedIV, this->speed);
    computeOtherStat(this->baseSpAttack, this->spAttackIV, this->spAttack);
    computeOtherStat(this->baseSpDefense, this->spDefenseIV, this->spDefense);
}

/**
Pokemon's destructor.
*/
Pokemon::~Pokemon() { }

/**
Computes a pokemon's hp.

Return: the pokemon's calculated hp.
*/
int Pokemon::computeHp() {
    return ((((this->baseHp + this->hpIV) * 2) * this->level) / 100) + this->level + 10;
}

/**
Computes the rest of the pokemon's stats.

Input:  "base" for the base stat.
        "iv" for the individual value.
        "result" to get the resulting level.
*/
void Pokemon::computeOtherStat(int base, int iv, int &result) {
    result = (((base + iv) * 2 * this->level) / 100) + 5;
}