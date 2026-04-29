#include <iostream>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include "terrain_generator.h" // my terrain generator
#include "world_map.h" // the 401 X 401 world map 2D array of maps
#include "trainer.h" // base trainer class
#include "global_vars.h" //gives height and width for a map
#include "csv_reader.h"
#include "blackjack.h"

/**
This is the main class for my pokemon game. It contains all the main function calls and keeps the gameplay loop alive.

Author: Westly Orr
Last Updated: 4/6/2026
*/

int trainer_sequence_number = 1; // keeps track of the number of trainers created and is used to break ties

/** 
Main function of the program called to generate terrain.
*/
int main(int argc, char *argv[]) {
    std::srand(std::time(nullptr)); // generates our random seed
    WorldMap *wm = new WorldMap();
    delete wm;
    return 0;
}
