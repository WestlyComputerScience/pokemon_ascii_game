#include <cstdio>
#include <cstdlib>
#include <ncurses.h>
#include <ostream>
#include "terrain_generator.h"
#include "player.h"
#include "global_vars.h"

/**
This is the player class.

Author: Westly Orr
Last Updated: 4/16/2026
*/

/*
Creates our player in the game. For assignment-3, it randomly spawns the player in.

Input:  "m" is our map to put the character in.
*/
Player::Player(Map *m) {
    this->x = (std::rand() % 19) + 1;
    this->y = (std::rand() % 78) + 1;

    while(m->mapTerrain[this->x][this->y] != '#') {
        this->x = (std::rand() % 19) + 1;
        this->y = (std::rand() % 78) + 1;
    }

    this->symbolPlayerOverrode = m->mapTerrain[this->x][this->y];

    this->oldX = -1;
    this->oldY = -1;
    this->newX = -1;
    this->newY = -1;

    this->potionCount = 5;
    this->reviveCount = 3;
    this->pokeballCount = 10;

    this->m = m;
}

/**
Destructor for player
*/
Player::~Player() = default;

/**
Calculates the next move for the player.
*/
void Player::move() {
    int tempX, tempY, count, randDir;
    count = 0;
    tempX = this->x + this->oldX;
    tempY = this->y + this->oldY;
    while ((tempX <= 0 || tempX >= HEIGHT - 1 || tempY <= 0 || tempY >= WIDTH - 1 || Player::symbol_value_checker(this->m->mapTerrain[tempX][tempY]) == -1  || this->m->mapTrainers[tempX * WIDTH + tempY] != nullptr) && count != 20) { // keep going until we find a direction to travel
        randDir = (std::rand() % 8) + 1; // one of 8 directions the explorer can choose
        switch(randDir) {
            case 1:
                this->oldX = 1;
                this->oldY = 0;
                break;
            case 2:
                this->oldX = -1;
                this->oldY = 0;
                break;
            case 3:
                this->oldX = 0;
                this->oldY = 1;
                break;
            case 4:
                this->oldX = 0;
                this->oldY = -1;
                break;
            case 5:
                this->oldX = 1;
                this->oldY = 1;
                break;
            case 6:
                this->oldX = -1;
                this->oldY = 1;
                break;
            case 7:
                this->oldX = 1;
                this->oldY = -1;
                break;
            case 8:
                this->oldX = -1;
                this->oldY = -1;
                break;
            default: // in case something went wrong (it shouldn't)
                this->oldX = 0;
                this->oldY = 1;
        }
        tempX = this->x + this->oldX;
        tempY = this->y + this->oldY;
        count++;
    }

    if(count != 20) { // in case we've spawned in a 1 tile region or get boxed in by trainers
        this->newX = this->x + this->oldX;
        this->newY = this->y + this->oldY;
    }
}

/**
Since player is flying to a map, they'll need to spawn somewhere on the road.

Input:  "m" is the map to spawn in.
*/
void Player::spawn_after_fly_command(Map *m) {
    this->x = (std::rand() % 19) + 1;
    this->y = (std::rand() % 78) + 1;

    while(m->mapTerrain[this->x][this->y] != '#' || m->mapTrainers[this->x * WIDTH + this->y] != NULL) {
        this->x = (std::rand() % 19) + 1;
        this->y = (std::rand() % 78) + 1;
    }

    this->symbolPlayerOverrode = m->mapTerrain[this->x][this->y];

    this->oldX = -1;
    this->oldY = -1;
    this->newX = -1;
    this->newY = -1;
}

/**
Prints an error message on line 0 of the terminal if player made an invalid terrain move.

Input: "terrainType" for the type of terrain user tried to cross as player.
*/
void Player::print_terrain_movement_error(char terrainType) {
    char errorMessage[WIDTH];
    const char *terrainTypeDescriptor;
    int j;
    if(terrainType == '~') {
        terrainTypeDescriptor = "water";
    } else if(terrainType == '%') {
        terrainTypeDescriptor = "boulder";
    } else {// it's a tree
        terrainTypeDescriptor = "tree";
    }
    sprintf(errorMessage, "Player cannot move through %s '%c'", terrainTypeDescriptor, terrainType);
    ::move(0, 0);
    clrtoeol();
    for(j = 0; (errorMessage[j]); j++) { // print the error message for the player to see
        mvaddch(0, j, errorMessage[j]);
    }
}

/**
Checks the movement cost of a symbol for the player to potentially cross.

Input:  "symbol" is the terrain type symbol (or trainer).
Return: value of terrain
*/
int Player::symbol_value_checker(char symbol) {
    switch(symbol) {
        case '#': // path
            return 10;
        case '.': // clearing
            return 10;
        case ':': // tall grass
            return 20;
        case '~': // water
            print_terrain_movement_error('~');
            return -1; // cannot go through water
        case '%': // boulder/mountain
            print_terrain_movement_error('%');
            return -1; // cannot go through mountain
        case '^': // tree
            print_terrain_movement_error('^');
            return -1; // cannot go through forest
        case 'M': // pokimart
            return 10; // they're allowed to go through pokimarts and centers
        case 'C': // pokicenter
            return 10;
        case '@':  // player
        case 'h':  // hiker
        case 'r':  // rival
        case 'i':  // swimmer
        case 'p':  // pacer
        case 's':  // sentry
        case 'e':  // explorer
        case 'w':  // wanderer
            return -1;   // cannot take other trainers/player spots
        default:
            return -1; // symbol not found
    }
}

/**
Prints player map information to specified stream.

Input:  "o" is the stream to fill with player information
Return: the updated stream.
*/
std::ostream &Player::print(std::ostream &o) const {
    return o << "Player at coords (" << this->x << "," << this->y << ") in the map";
}
