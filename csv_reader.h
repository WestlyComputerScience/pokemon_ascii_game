#ifndef CSV_READER_H
#define CSV_READER_H

#include <cstring>
#include <vector>
#include <fstream>

/**
Header for CsvReader.

Author: Westly Orr
Last Updated: 4/2/2026
*/

/**
Used to keep track of which csv type the user desires. 
*/
enum class CsvType {
    Pokemon,
    Moves,
    PokemonMoves,
    PokemonSpecies,
    Experience,
    TypeNames,
    PokemonStats,
    Stats,
    PokemonTypes
};

/**
A container for pokemon information from the pokemon.csv for each of it's columns, in order.
*/
struct pokemon {
    int id;
    std::string identifier;
    int species_id;
    int height;
    int weight;
    int base_experience;
    int order;
    int is_default;
};

/**
A container for moves information from the moves.csv for each of it's columns, in order.
*/
struct Moves {
    int id;
    std::string identifier;
    int generation_id;
    int type_id;
    int power;
    int pp;
    int accuracy;
    int priority;
    int target_id;
    int damage_class_id;
    int effect_id;
    int effect_chance;
    int contest_type_id;
    int contest_effect_id;
    int super_contest_effect_id;
};

/**
A container for pokemon_moves information from the pokemon_moves.csv for each of it's columns, in order.
*/
struct pokemon_moves {
    int pokemon_id;
    int version_group_id;
    int move_id;
    int pokemon_move_method_id;
    int level;
    int order;
};

/**
A container for pokemon_species information from the pokemon_species.csv for each of it's columns, in order.
*/
struct pokemon_species {
    int id;
    std::string identifier;
    int generation_id;
    int evolves_from_species_id;
    int evolution_chain_id;
    int color_id;
    int shape_id;
    int habitat_id;
    int gender_rate;
    int capture_rate;
    int base_happiness;
    int is_baby;
    int hatch_counter;
    int has_gender_differences;
    int growth_rate_id;
    int forms_switchable;
    int is_legendary;
    int is_mythical;
    int order;
    int conquest_order;
};

/**
A container for experience information from the experience.csv for each of it's columns, in order.
*/
struct experience {
    int growth_rate_id;
    int level;
    int experience;
};

/**
A container for type_names information from the type_names.csv for each of it's columns, in order.
*/
struct type_names {
    int type_id;
    int local_language_id;
    std::string name;
};

/**
A container for pokemon_stats information from the pokemon_stats.csv for each of it's columns, in order.
*/
struct pokemon_stats {
    int pokemon_id;
    int stat_id;
    int base_stat;
    int effort;
};

/**
A container for stats information from the stats.csv for each of it's columns, in order.
*/
struct stats {
    int id;
    int damage_class_id;
    std::string identifier;
    int is_battle_only;
    int game_index;
};

/**
A container for pokemon_types information from the pokemon_types.csv for each of it's columns, in order.
*/
struct pokemon_types {
    int pokemon_id;
    int type_id;
    int slot;
};

class CsvReader {
    private:
        std::string csvFilePath;
        CsvType type; // type of csv

        void readCsvData(); // fills our vector

        int safe_stoi(const std::string &s);

        std::string to_string_with_check(int i);

    public:

         // All the valid csv's that this class can read, only 1 will be filled per CsvReader
        std::vector<pokemon> pokemonCsvData;
        std::vector<Moves> movesCsvData;
        std::vector<pokemon_moves> pokemonMovesCsvData;
        std::vector<pokemon_species> pokemonSpeciesCsvData;
        std::vector<experience> experienceCsvData;
        std::vector<type_names> typeNamesCsvData;
        std::vector<pokemon_stats> pokemonStatsCsvData;
        std::vector<stats> statsCsvData;
        std::vector<pokemon_types> pokemonTypesCsvData;

        CsvReader(char *pokedexStatCsvPath);
        ~CsvReader();

        bool locateCsvFile(char *pokedexStatCsvPath);

        void printCsvVectorData();
};

#endif