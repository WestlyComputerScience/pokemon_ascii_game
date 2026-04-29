#include <fstream>
#include <cstdio>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <climits> // for INT_MAX
#include "csv_reader.h"

/**
CsvReader first establishes one of three file paths, as specified, and then prints the csv data to terminal if desired.

Author: Westly Orr
Last Updated: 4/2/2026
*/

/**
The constructor for our CsvReader. First tries to establish a path, then reads the specified data and stores the objects in 1/9 vectors.

Input:  Name of csv to find in pokedex.
*/
CsvReader::CsvReader(char *pokedexStatCsvPath) {
    locateCsvFile(pokedexStatCsvPath);
    std::string path = pokedexStatCsvPath;

    if (path == "pokemon") {
        this->type = CsvType::Pokemon;
    } else if (path == "moves") {
        this->type = CsvType::Moves;
    } else if (path == "pokemon_moves") {
        this->type = CsvType::PokemonMoves;
    } else if (path == "pokemon_species") {
        this->type = CsvType::PokemonSpecies;
    } else if (path == "experience") {
        this->type = CsvType::Experience;
    } else if (path == "type_names") {
        this->type = CsvType::TypeNames;
    } else if (path == "pokemon_stats") {
        this->type = CsvType::PokemonStats;
    } else if(path == "stats") {
        this->type = CsvType::Stats;
    } else if (path == "pokemon_types") {
        this->type = CsvType::PokemonTypes;
    } else {
        std::cout << "Please enter one of the valid csv types: pokemon, moves, pokemon_moves, pokemon_species, experience, type_names, pokemon_stats, stats, or pokemon_types" << std::endl;
    }
    this->readCsvData(); // reads one of the csv files
}

/**
Destructor for our CsvReader
*/
CsvReader::~CsvReader() {}

/**
Locates the build path for the desired csv to read. Checks one of 3 ways (2 specified, the third for me).

Input:  "pokedexStatCsvPath" is the name of the csv in the pokedex you desire to read.
Return: if the file path is valid.
*/
bool CsvReader::locateCsvFile(char *pokedexStatCsvPath) {
    // TRIAL 1
    std::string buildPathEnd = "/pokedex/pokedex/data/csv/" + std::string(pokedexStatCsvPath) + ".csv";
    std::ifstream fileAttempt1("/share/cs327" + std::string(buildPathEnd));
    if(fileAttempt1) {
        this->csvFilePath = "/share/cs327" + std::string(buildPathEnd);
        return true;
    }

    char *home = getenv("HOME");
    if(home) {
        // TRIAL 2
        std::ifstream fileAttempt2(std::string(home) + "/.poke327/" + std::string(buildPathEnd));
        if(fileAttempt2) {
            this->csvFilePath = std::string(home) + "/.poke327/" + std::string(buildPathEnd);
            return true;
        }

        // TRIAL 3
        std::ifstream westlyFileLocation(std::string(home) + "/coms3270/projects/pokedexFiles" + std::string(buildPathEnd));
        if(westlyFileLocation) {
            // std::cout << "file path 3 success!" << std::endl;
            this->csvFilePath = std::string(home) + "/coms3270/projects/pokedexFiles" + std::string(buildPathEnd);
            return true;
        }
    } else {
        std::cout << "getenv() failed" << std::endl;
    }
    std::cout << "failed to find the file in specified location" << std::endl;
    return false;
}

/**
Reads a selected csv (must have associated struct) and stores all lines in the designated class vector.
*/
void CsvReader::readCsvData() {
    std::ifstream file(this->csvFilePath); // open our file
    std::string skipHeader;
    std::getline(file, skipHeader, '\n'); // skips the header of csv
    if (this->type == CsvType::Pokemon) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            pokemon p;

            if(!std::getline(file, field, ',')) break;
            p.id = safe_stoi(field);

            std::getline(file, field, ','); p.identifier = field;
            std::getline(file, field, ','); p.species_id = safe_stoi(field);
            std::getline(file, field, ','); p.height = safe_stoi(field);
            std::getline(file, field, ','); p.weight = safe_stoi(field);
            std::getline(file, field, ','); p.base_experience = safe_stoi(field);
            std::getline(file, field, ','); p.order = safe_stoi(field);
            std::getline(file, field, '\n'); p.is_default = safe_stoi(field);

            this->pokemonCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::Moves) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            Moves p;

            if(!std::getline(file, field, ',')) break;
            p.id = safe_stoi(field);

            std::getline(file, field, ','); p.identifier = field;
            std::getline(file, field, ','); p.generation_id = safe_stoi(field);
            std::getline(file, field, ','); p.type_id = safe_stoi(field);
            std::getline(file, field, ','); p.power = safe_stoi(field);
            std::getline(file, field, ','); p.pp = safe_stoi(field);
            std::getline(file, field, ','); p.accuracy = safe_stoi(field);
            std::getline(file, field, ','); p.priority = safe_stoi(field);
            std::getline(file, field, ','); p.target_id = safe_stoi(field);
            std::getline(file, field, ','); p.damage_class_id = safe_stoi(field);
            std::getline(file, field, ','); p.effect_id = safe_stoi(field);
            std::getline(file, field, ','); p.effect_chance = safe_stoi(field);
            std::getline(file, field, ','); p.contest_type_id = safe_stoi(field);
            std::getline(file, field, ','); p.contest_effect_id = safe_stoi(field);
            std::getline(file, field, '\n'); p.super_contest_effect_id = safe_stoi(field);

            this->movesCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::PokemonMoves) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            pokemon_moves p;
            
            if(!std::getline(file, field, ',')) break;
            p.pokemon_id = safe_stoi(field);

            std::getline(file, field, ','); p.version_group_id = safe_stoi(field);
            std::getline(file, field, ','); p.move_id = safe_stoi(field);
            std::getline(file, field, ','); p.pokemon_move_method_id = safe_stoi(field);
            std::getline(file, field, ','); p.level = safe_stoi(field);
            std::getline(file, field, '\n'); p.order = safe_stoi(field);

            this->pokemonMovesCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::PokemonSpecies) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            pokemon_species p;

            if(!std::getline(file, field, ',')) break;
            p.id = safe_stoi(field);

            std::getline(file, field, ','); p.identifier = field;
            std::getline(file, field, ','); p.generation_id = safe_stoi(field);
            std::getline(file, field, ','); p.evolves_from_species_id = safe_stoi(field);
            std::getline(file, field, ','); p.evolution_chain_id = safe_stoi(field);
            std::getline(file, field, ','); p.color_id = safe_stoi(field);
            std::getline(file, field, ','); p.shape_id = safe_stoi(field);
            std::getline(file, field, ','); p.habitat_id = safe_stoi(field);
            std::getline(file, field, ','); p.gender_rate = safe_stoi(field);
            std::getline(file, field, ','); p.capture_rate = safe_stoi(field);
            std::getline(file, field, ','); p.base_happiness = safe_stoi(field);
            std::getline(file, field, ','); p.is_baby = safe_stoi(field);
            std::getline(file, field, ','); p.hatch_counter = safe_stoi(field);
            std::getline(file, field, ','); p.has_gender_differences = safe_stoi(field);
            std::getline(file, field, ','); p.growth_rate_id = safe_stoi(field);
            std::getline(file, field, ','); p.forms_switchable = safe_stoi(field);
            std::getline(file, field, ','); p.is_legendary = safe_stoi(field);
            std::getline(file, field, ','); p.is_mythical = safe_stoi(field);
            std::getline(file, field, ','); p.order = safe_stoi(field);
            std::getline(file, field, '\n'); p.conquest_order = safe_stoi(field);

            this->pokemonSpeciesCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::Experience) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            experience p;

            if(!std::getline(file, field, ',')) break;
            p.growth_rate_id = safe_stoi(field);

            std::getline(file, field, ','); p.level = safe_stoi(field);
            std::getline(file, field, '\n'); p.experience = safe_stoi(field);

            this->experienceCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::TypeNames) { // only reads english characters in local_language_id 9
        std::string field; // the field we're going to read from the csv
        while(true) {
            type_names p;

            if(!std::getline(file, field, ',')) break;
            p.type_id = safe_stoi(field);

            std::getline(file, field, ','); p.local_language_id = safe_stoi(field);
            std::getline(file, field, '\n'); p.name = field;

            if(p.local_language_id == 9) { // only add to vector if it's english
                this->typeNamesCsvData.push_back(p); // add it to our array
            }
        }
    } else if (this->type == CsvType::PokemonStats) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            pokemon_stats p;

            if(!std::getline(file, field, ',')) break;
            p.pokemon_id = safe_stoi(field);
            
            std::getline(file, field, ','); p.stat_id = safe_stoi(field);
            std::getline(file, field, ','); p.base_stat = safe_stoi(field);
            std::getline(file, field, '\n'); p.effort = safe_stoi(field);

            this->pokemonStatsCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::Stats) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            stats p;

            if(!std::getline(file, field, ',')) break;
            p.id = safe_stoi(field);

            std::getline(file, field, ','); p.damage_class_id = safe_stoi(field);
            std::getline(file, field, ','); p.identifier = field;
            std::getline(file, field, ','); p.is_battle_only = safe_stoi(field);
            std::getline(file, field, '\n'); p.game_index = safe_stoi(field);

            this->statsCsvData.push_back(p); // add it to our array
        }
    } else if (this->type == CsvType::PokemonTypes) {
        std::string field; // the field we're going to read from the csv
        while(true) {
            pokemon_types p;

            if(!std::getline(file, field, ',')) break;
            p.pokemon_id = safe_stoi(field);
            
            std::getline(file, field, ','); p.type_id = safe_stoi(field);
            std::getline(file, field, '\n'); p.slot = safe_stoi(field);

            this->pokemonTypesCsvData.push_back(p); // add it to our array
        }
    }
}

/**
Prints the data from Csvreaders FILLED vector (not including the empty ones).
*/
void CsvReader::printCsvVectorData() {
    if(this->type == CsvType::Pokemon) {
        for(size_t i = 0; i < pokemonCsvData.size(); i++) {
            std::string line = (to_string_with_check(pokemonCsvData[i].id) + "," + pokemonCsvData[i].identifier + "," + to_string_with_check(pokemonCsvData[i].species_id) + "," +
                to_string_with_check(pokemonCsvData[i].height) + "," + to_string_with_check(pokemonCsvData[i].weight) + "," + to_string_with_check(pokemonCsvData[i].base_experience) + "," +
                to_string_with_check(pokemonCsvData[i].order) + "," + to_string_with_check(pokemonCsvData[i].is_default));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::Moves) {
        for(size_t i = 0; i < movesCsvData.size(); i++) {
            std::string line = (to_string_with_check(movesCsvData[i].id) + "," + movesCsvData[i].identifier + "," + to_string_with_check(movesCsvData[i].generation_id) + "," +
                to_string_with_check(movesCsvData[i].type_id) + "," + to_string_with_check(movesCsvData[i].power) + "," + to_string_with_check(movesCsvData[i].pp) + "," +
                to_string_with_check(movesCsvData[i].accuracy) + "," + to_string_with_check(movesCsvData[i].priority) + "," + to_string_with_check(movesCsvData[i].target_id) + "," +
                to_string_with_check(movesCsvData[i].damage_class_id) + "," + to_string_with_check(movesCsvData[i].effect_id) + "," + to_string_with_check(movesCsvData[i].effect_chance) + "," +
                to_string_with_check(movesCsvData[i].contest_type_id) + "," + to_string_with_check(movesCsvData[i].contest_effect_id) + "," + to_string_with_check(movesCsvData[i].super_contest_effect_id));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::PokemonMoves) {
        for(size_t i = 0; i < pokemonMovesCsvData.size(); i++) {
            std::string line = (to_string_with_check(pokemonMovesCsvData[i].pokemon_id) + "," + to_string_with_check(pokemonMovesCsvData[i].version_group_id) + "," + to_string_with_check(pokemonMovesCsvData[i].move_id) + "," +
                to_string_with_check(pokemonMovesCsvData[i].pokemon_move_method_id) + "," + to_string_with_check(pokemonMovesCsvData[i].level) + "," + to_string_with_check(pokemonMovesCsvData[i].order));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::PokemonSpecies) {
        for(size_t i = 0; i < pokemonSpeciesCsvData.size(); i++) {
            std::string line = (to_string_with_check(pokemonSpeciesCsvData[i].id) + "," + pokemonSpeciesCsvData[i].identifier + "," + to_string_with_check(pokemonSpeciesCsvData[i].generation_id) + "," +
                to_string_with_check(pokemonSpeciesCsvData[i].evolves_from_species_id) + "," + to_string_with_check(pokemonSpeciesCsvData[i].evolution_chain_id) + "," + to_string_with_check(pokemonSpeciesCsvData[i].color_id) + "," +
                to_string_with_check(pokemonSpeciesCsvData[i].shape_id) + "," + to_string_with_check(pokemonSpeciesCsvData[i].habitat_id) + "," + to_string_with_check(pokemonSpeciesCsvData[i].gender_rate) + "," +
                to_string_with_check(pokemonSpeciesCsvData[i].capture_rate) + "," + to_string_with_check(pokemonSpeciesCsvData[i].base_happiness) + "," + to_string_with_check(pokemonSpeciesCsvData[i].is_baby) + "," +
                to_string_with_check(pokemonSpeciesCsvData[i].hatch_counter) + "," + to_string_with_check(pokemonSpeciesCsvData[i].has_gender_differences) + "," + to_string_with_check(pokemonSpeciesCsvData[i].growth_rate_id) + "," + 
                to_string_with_check(pokemonSpeciesCsvData[i].forms_switchable) + "," + to_string_with_check(pokemonSpeciesCsvData[i].is_legendary) + "," + to_string_with_check(pokemonSpeciesCsvData[i].is_mythical) + "," +
                to_string_with_check(pokemonSpeciesCsvData[i].order) + "," + to_string_with_check(pokemonSpeciesCsvData[i].conquest_order));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::Experience) {
        for(size_t i = 0; i < experienceCsvData.size(); i++) {
            std::string line = (to_string_with_check(experienceCsvData[i].growth_rate_id) + "," + to_string_with_check(experienceCsvData[i].level) + "," + to_string_with_check(experienceCsvData[i].experience));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::TypeNames) {
        for(size_t i = 0; i < typeNamesCsvData.size(); i++) {
            std::string line = (to_string_with_check(typeNamesCsvData[i].type_id) + "," + to_string_with_check(typeNamesCsvData[i].local_language_id) + "," + typeNamesCsvData[i].name);
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::PokemonStats) {
        for(size_t i = 0; i < pokemonStatsCsvData.size(); i++) {
            std::string line = (to_string_with_check(pokemonStatsCsvData[i].pokemon_id) + "," + to_string_with_check(pokemonStatsCsvData[i].stat_id) + "," + to_string_with_check(pokemonStatsCsvData[i].base_stat) + "," +
                to_string_with_check(pokemonStatsCsvData[i].effort));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::Stats) {
        for(size_t i = 0; i < statsCsvData.size(); i++) {
            std::string line = (to_string_with_check(statsCsvData[i].id) + "," + to_string_with_check(statsCsvData[i].damage_class_id) + "," + statsCsvData[i].identifier + "," +
                to_string_with_check(statsCsvData[i].is_battle_only) + "," + to_string_with_check(statsCsvData[i].game_index));
            std::cout << line << '\n';
        }
    } else if(this->type == CsvType::PokemonTypes) {
        for(size_t i = 0; i < pokemonTypesCsvData.size(); i++) {
            std::string line = (to_string_with_check(pokemonTypesCsvData[i].pokemon_id) + "," + to_string_with_check(pokemonTypesCsvData[i].type_id) + "," + to_string_with_check(pokemonTypesCsvData[i].slot));
            std::cout << line << '\n';
        }
    }
}

/**
Similar to stoi(), but checks for empty strings or other invalid/out-of-range issues.

Input:  "s" is the string to convert to an integer.
Return: INT_MAX if the string couldn't be converted. Otherwise, returns integer read from the csv.
*/
int CsvReader::safe_stoi(const std::string &s) {
    if (s.empty()) return INT_MAX; // as per assignment specifications for empty cells
    try {
        return std::stoi(s);
    } catch (const std::invalid_argument &) {
        return INT_MAX;
    } catch (const std::out_of_range &) {
        return INT_MAX;
    }
}

/**
Similar to to_string(), but converts any INT_MAX to be the empty string.

Input:  "i" the integer to convert to a string.
Return: the converted string.
*/
std::string CsvReader::to_string_with_check(int i) {
    if (i == INT_MAX) return "";
    return std::to_string(i);
}
