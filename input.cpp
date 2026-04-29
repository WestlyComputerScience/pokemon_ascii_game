#include <ncurses.h>
#include <cstdio>
#include <unistd.h>
#include <cstring>
#include <cstdlib>
#include <climits>
#include "input.h"
#include "global_vars.h"
#include "player.h"
#include "terrain_generator.h"
#include "trainer.h"
#include "world_map.h"
#include "pokemon.h"
#include "blackjack.h"

/**
Handles the ncurses input for our game and handles UI (idk just kinda did overtime, lol).

Author: Westly Orr
Last Updated: 4/27/2026
*/

double getTypeMultiplier[NUM_TYPES][NUM_TYPES] = { // I tried to find a pokemon table for type multipliers. I hope this is relevant-ish.
    // N    F    Fl   P    G    R    B    Gh   St   Fi   Wa   Gr   El   Ps   Ic   Dr   Da   Fa
    {1,   1,   1,   1,   1,   0.5, 1,   0,   0.5, 1,   1,   1,   1,   1,   1,   1,   1,   1},    // NORMAL
    {2,   1,   0.5, 0.5, 1,   2,   0.5, 0,   2,   1,   1,   1,   1,   0.5, 2,   1,   2,   0.5},  // FIGHTING
    {1,   2,   1,   1,   1,   0.5, 2,   1,   0.5, 1,   1,   2,   0.5, 1,   1,   1,   1,   1},    // FLYING
    {1,   1,   1,   0.5, 0.5, 0.5, 1,   0.5, 0,   1,   1,   2,   1,   1,   1,   1,   1,   2},    // POISON
    {1,   1,   0,   2,   1,   2,   0.5, 1,   2,   2,   1,   0.5, 2,   1,   1,   1,   1,   1},    // GROUND
    {1,   0.5, 2,   1,   0.5, 1,   2,   1,   0.5, 2,   1,   1,   1,   1,   2,   1,   1,   1},    // ROCK
    {1,   0.5, 0.5, 0.5, 1,   1,   1,   0.5, 0.5, 0.5, 1,   2,   1,   2,   1,   1,   2,   0.5},  // BUG
    {0,   1,   1,   1,   1,   1,   1,   2,   1,   1,   1,   1,   1,   2,   1,   1,   0.5, 1},    // GHOST
    {1,   1,   1,   1,   1,   2,   1,   1,   0.5, 0.5, 0.5, 1,   0.5, 1,   2,   1,   1,   2},    // STEEL
    {1,   1,   1,   1,   1,   0.5, 2,   1,   2,   0.5, 0.5, 2,   1,   1,   2,   0.5, 1,   1},    // FIRE
    {1,   1,   1,   1,   2,   2,   1,   1,   1,   2,   0.5, 0.5, 1,   1,   1,   0.5, 1,   1},    // WATER
    {1,   1,   0.5, 0.5, 2,   2,   0.5, 1,   0.5, 0.5, 2,   0.5, 1,   1,   1,   0.5, 1,   1},    // GRASS
    {1,   1,   2,   1,   0,   1,   1,   1,   1,   1,   2,   0.5, 0.5, 1,   1,   0.5, 1,   1},    // ELECTRIC
    {1,   2,   1,   2,   1,   1,   1,   1,   0.5, 1,   1,   1,   1,   0.5, 1,   1,   0,   1},    // PSYCHIC
    {1,   1,   2,   1,   2,   1,   1,   1,   0.5, 0.5, 0.5, 1,   1,   1,   0.5, 2,   1,   1},    // ICE
    {1,   1,   1,   1,   1,   1,   1,   1,   0.5, 1,   1,   1,   1,   1,   1,   2,   1,   0},    // DRAGON
    {1,   0.5, 1,   1,   1,   1,   1,   2,   1,   1,   1,   1,   1,   2,   1,   1,   0.5, 0.5},  // DARK
    {1,   2,   1,   0.5, 1,   1,   1,   1,   0.5, 0.5, 1,   1,   1,   1,   1,   2,   2,   1}     // FAIRY
};

/**
Initializes the input mechanics for ncurses (basically makes the game a game, lol).

Return: if program successful.
*/
Input::Input() {
    initscr(); // turns ncurses on
    start_color();
    raw(); // Disables line buffering
    noecho(); // don't print the things I type into terminal
    curs_set(0); // don't display blinking cursor in terminal
    keypad(stdscr, TRUE); // turn the standard screen's keypad on (i.e. we don't want ^[[A going as input)

    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_BLUE, COLOR_BLACK);
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(6, COLOR_CYAN, COLOR_BLACK);
}

/**
Destroys the ncurses input.

Return: if program successful.
*/
Input::~Input() {
    endwin(); // get rid of curses
}

/*
Helper function for player movement in perform_action_on_input(), updates pc->newX and pc->newY.

Input:  "pc" is the player to check the move for.
        "dx" and "dy" is where the player wants to move.
Return: If move was successful (1) or not (0).
*/
int Input::is_move_in_bounds(WorldMap &wm, Player *pc, int dx, int dy, bool *didTraverse) {
    int newX = pc->x + dx;
    int newY = pc->y + dy;
    bool isNorthGate = (newX == 0 && newY == pc->m->northGate);
    bool isSouthGate = (newX == HEIGHT - 1 && newY == pc->m->southGate);
    bool isWestGate = (newX == pc->m->westGate && newY == 0);
    bool isEastGate = (newX == pc->m->eastGate && newY == WIDTH - 1);
    bool inBounds = (newX > 0 && newX < HEIGHT - 1 && newY > 0 && newY < WIDTH - 1);

    if(inBounds) {
        if(pc->Player::symbol_value_checker(pc->m->mapTerrain[newX][newY]) == -1) { // invalid move
            return 0;
        }
        pc->newX = newX;
        pc->newY = newY;
        return 1;
    } else if(isNorthGate || isSouthGate || isWestGate || isEastGate) { // if player tried to move in one of the gates
        if(isNorthGate) {
            wm.WorldMap::move_maps(pc, wm.worldMapGrid[wm.x][wm.y]->northGate, -1, -1, -1, didTraverse);
        } else if(isSouthGate) {
            wm.WorldMap::move_maps(pc, -1, wm.worldMapGrid[wm.x][wm.y]->southGate, -1, -1, didTraverse);
        } else if(isWestGate) {
            wm.WorldMap::move_maps(pc, -1, -1, wm.worldMapGrid[wm.x][wm.y]->westGate, -1, didTraverse);
        } else { // east gate
            wm.WorldMap::move_maps(pc, -1, -1, -1, wm.worldMapGrid[wm.x][wm.y]->eastGate, didTraverse);
        }
    } else {
        char *errorMessage = (char *) "You cannot leave the boundaries of the map.";
        move(0, 0);
        clrtoeol();
        for(int j = 0; (errorMessage[j]); j++) { // print the error message for the player to see
            mvaddch(0, j, errorMessage[j]);
        }
    }
    return 0;
}

/**
Gets the name of the trainer.

Input:  "type" is the type of trainer symbol
Return: the trainer's name in string format.
*/
char *Input::get_trainer_name(char type) {
    switch(type) {
        case 'r':
            return (char *)"rival";
        case 'h':
            return (char *)"hiker";
        case 'i':
            return (char *)"swimmer";
        case 'e':
            return (char *)"explorer";
        case 'p':
            return (char *)"pacer";
        case 'w':
            return (char *)"wanderer";
        case 's':
            return (char *)"sentry";
    }
    return (char *)"Not Found";
}

/*
Prints the trainer UI.

Input:  "m" is the map we're referring to print the info for.
        "pc" is the player to get a distance from.
*/
void Input::print_trainer_map_information(Map *m, Player *pc) {
    int i, j, x, y, t, pressedEscape, input, topViewWindow, botViewWindow;
    const char title[] = "----------------Welcome to the trainer map information interface!---------------";
    const char quit[] =  "-------------------------------Press ESC to quit!-------------------------------";
    const char s[] = "\\|/-";
    char tempChar;
    char xDir[6];
    char yDir[6];

    for(i = 0; i < 320; i++) {
        clear();
        usleep(15625);
        for(int j = 0; j < i / 4; j++) {
            mvaddch(0, j, title[j]);
        }
        mvaddch(0, i/4, s[i % 4]);
        refresh();
    }
    
    // get a list of the trainer information
    char **trainerInfo = new char*[m->mapTrainers.size()];

    t = 0; // keep track of trainerInfo array indice
    for(i = 0; i < HEIGHT * WIDTH; i++) {
        if(m->mapTrainers[i] != NULL) {
            trainerInfo[t] = new char[WIDTH];
            x = pc->x - m->mapTrainers[i]->x;
            y = pc->y - m->mapTrainers[i]->y;

            if(x > 0) {
                sprintf(xDir, "north");
            } else if(x < 0) {
                sprintf(xDir, "south");
            } else { // x == 0
                xDir[0] = '\0';
            }

            if(y > 0) {
                sprintf(yDir, "west");
            } else if(y < 0) {
                sprintf(yDir, "east");
            } else { // y == 0
                yDir[0] = '\0';
            }
            int written;
            if(xDir[0] != '\0' && yDir[0] != '\0') {
                written = sprintf(trainerInfo[t], "trainer #%08d %s is currently %d %s and %d %s of the player", m->mapTrainers[i]->sequenceNumber, get_trainer_name(static_cast<char>(m->mapTrainers[i]->trainerType)), abs(x), xDir, abs(y), yDir); // converts expression to a string
            } else if(yDir[0] != '\0') {
                written = sprintf(trainerInfo[t], "trainer #%08d %s is currently %d %s of the player", m->mapTrainers[i]->sequenceNumber, get_trainer_name(static_cast<char>(m->mapTrainers[i]->trainerType)), abs(y), yDir); // converts expression to a string
            } else if(xDir[0] != '\0') {
                written = sprintf(trainerInfo[t], "trainer #%08d %s is currently %d %s of the player", m->mapTrainers[i]->sequenceNumber, get_trainer_name(static_cast<char>(m->mapTrainers[i]->trainerType)), abs(x), xDir); // converts expression to a string
            } // else shouldn't happen
            t++;
            if(written >= WIDTH) {
                snprintf(trainerInfo[t], WIDTH, "ERROR: message too long!");
            }
        }
    }

    topViewWindow = 0;
    botViewWindow = HEIGHT - 2; // -2 for title screen and quit information

    // initial bootup of the screan
    clear();
    for(j = 0; j < WIDTH; j++) { // title
        mvaddch(0, j, title[j]);
    }
    for(i = topViewWindow; i < botViewWindow && i < t; i++) {
        for(j = 0; (tempChar = trainerInfo[i][j]); j++) {
            mvaddch(i - topViewWindow + 1, j, tempChar); // + 1 so it starts below the title
        }
    }
    for(j = 0; j < WIDTH; j++) { // footer
        mvaddch(HEIGHT - 1, j, quit[j]);
    }
    refresh();

    pressedEscape = 0;
    while(!pressedEscape) {
        input = getch();
        clear();
        if(input == 27) {
            pressedEscape = 1;
        } else if(input == KEY_UP) { // scroll up
            if(topViewWindow > 0) {
                topViewWindow--;
                botViewWindow--;
            }
        } else if(input == KEY_DOWN) { // scroll down
            if(botViewWindow < t) {
                topViewWindow++;
                botViewWindow++;
            }
        }
        for(j = 0; j < WIDTH; j++) {
            mvaddch(0, j, title[j]);
        }
        for(i = topViewWindow; i < botViewWindow && i < t; i++) {
            for(j = 0; (tempChar = trainerInfo[i][j]); j++) {
                mvaddch(i - topViewWindow + 1, j, tempChar); // + 1 so it starts below the title
            }
        }
        for(j = 0; j < WIDTH; j++) { // footer
            mvaddch(HEIGHT - 1, j, quit[j]);
        }
        refresh();
    }

    for(i = 0; i < t; i++) {
        delete[] trainerInfo[i];
    }
    delete[] trainerInfo;
}

/**
Handles input actions and UI calls.

Input:  "pc" is the player to handle events with.
        "didMove" checks if the input moved at all.
*/
int Input::perform_action_on_input(WorldMap &wm, Player *pc, int *didMove) {
    int input, successfulInput;

    successfulInput = 0;
    while(!successfulInput) { // keep reading input until valid player move or valid player action
        bool didTraverse = false; // if we traversed the map
        input = getch(); // wait until input key recieved
        switch(input) {
            case '7': // move one upper-left
            case 'y':
                if(is_move_in_bounds(wm, pc, -1, -1, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '8': // move one up
            case 'k':
                if(is_move_in_bounds(wm, pc, -1, 0, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '9': // move one upper-right
            case 'u':
                if(is_move_in_bounds(wm, pc, -1, 1, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '6': // move one right
            case 'l':
                if(is_move_in_bounds(wm, pc, 0, 1, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '3': // move one lower right
            case 'n':
                if(is_move_in_bounds(wm, pc, 1, 1, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '2': // move one down
            case 'j':
                if(is_move_in_bounds(wm, pc, 1, 0, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '1': // move one lower left
            case 'b':
                if(is_move_in_bounds(wm, pc, 1, -1, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '4': // move one left
            case 'h':
                if(is_move_in_bounds(wm, pc, 0, -1, &didTraverse)) {
                    successfulInput = 1;
                }
                *didMove = 1;
                if(didTraverse) {
                    *didMove = 0;
                }
                break;
            case '>': // enter a pokimart/pokicenter (only if standing on the building), exit with <
                if(pc->symbolPlayerOverrode == 'C') {
                    print_pokicenter_interface(wm, 'C');
                    if (wm.pc->playersPokemon.size() == 0 && wm.pc->playersReservePokemon.size() == 0) { // the player has lost the entire game
                        endGame();
                        return 1;
                    }
                } else if(pc->symbolPlayerOverrode == 'M') {
                    print_pokicenter_interface(wm, 'M');
                    if (wm.pc->playersPokemon.size() == 0 && wm.pc->playersReservePokemon.size() == 0) { // the player has lost the entire game
                        endGame();
                        return 1;
                    }
                }
                successfulInput = 1;
                break;
            case '5': // rest for a turn, npc's still move (rests as long as the terrain type the player is standing on)
            case ' ':
                pc->newX = pc->x; // just in case since the player starts with newX = newY = -1;
                pc->newY = pc->y; 
                successfulInput = 1;
                *didMove = 1;
                break;
            case 't': // display a list of trainers on the map, with their symbol and position relative to PC (i.e. "r, 2 north and 14 west")
                print_trainer_map_information(pc->m, pc);
                successfulInput = 1;
                break;
            case 'q': // quit the game
                return 1; // signifies to quit the game
            // maybe add an auto move key for the player
            case 'a': // auto move key for the player
                pc->Player::move(); // auto updates the omve for the player.
                successfulInput = 1;
                *didMove = 1;
                break;
            case 'B':
                applyBagToolsInMapUI(wm);
                *didMove = 0;
                successfulInput = 1;
                break;
            case 'f': { // player wants to fly to (X, Y) on the world_map
                int flyX = 999;
                int flyY = 999;
                mvprintw(0, 0, (char *)"Enter 2 integers (-200 to 200): ");
                echo();      // shows user input
                curs_set(1); // shows the cursor
                refresh();
                char buffer[100];
                while(flyX < -200 || flyX > 200 || flyY < -200 || flyY > 200) {
                    move(0, 32); // if user types in an out of bounds command
                    clrtoeol();
                    refresh();
                    getstr(buffer);
                    if(sscanf(buffer, "%d %d", &flyX, &flyY) != 2) {
                        flyX = 999;
                        flyY = 999;
                    }
                    // mvprintw(1, 0, "Parsed: %d %d", flyX, flyY);
                    // refresh();
                }

                wm.y = flyX + 200; // update world map coords
                wm.x = 200 - flyY;
                if(wm.worldMapGrid[wm.x][wm.y] == nullptr) {
                    wm.generate_map(wm.x, wm.y, wm.generate_num_of_trainers()); // creates our new map
                    // mvprintw(2, 0, (char *)"Map has been generated!");
                    // refresh();
                }
                pc->m = wm.worldMapGrid[wm.x][wm.y]; // update player's map
                pc->Player::spawn_after_fly_command(pc->m);

                // pc->m->Map::paint_board(pc, true);
                // refresh();

                // mvprintw(2, 0, (char *)"We spawned in another map!");
                noecho();    // turns off user input
                curs_set(0); // hides cursor
                successfulInput = 1;
                break;
            }
            default: // tell the player it was an invalid input
                break;
        }
    }

    if(*didMove) {
        if(wm.worldMapGrid[wm.x][wm.y]->mapTerrain[pc->x][pc->y] == ':') { // we should trigger a wild pokemon scene!
            int spawnWildPokemon = (int) (rand() % 10);
            if(spawnWildPokemon == 0) { // 10% chance to spawn in tall grass
                this->print_wild_pokimon_encounter_ui_and_spawn_pokemon(wm.worldMapGrid[wm.x][wm.y]->pokemonLevel, wm);
            }
        }
    }

    return 0;
}

/**
A UI animation helper to do the cool box drawing.

Input: "top", "left", "bottom", and "right" are all the coordinates to draw the line till max width.
*/
void Input::draw_ui_box_for_animation(int top, int left, int bottom, int right) {
    for(int i = left; i <= right; i++) { // top/bottom
        mvaddch(top, i, '-');
        mvaddch(bottom, i, '-');
    }

    for(int i = top; i <= bottom; i++) { // sides
        mvaddch(i, left, '|');
        mvaddch(i, right, '|');
    }

    mvaddch(top, left, '+'); // corners
    mvaddch(top, right, '+');
    mvaddch(bottom, left, '+');
    mvaddch(bottom, right, '+');
}

/**
Simple helper for redundant animation code.
*/
void Input::default_box_animation() {
    clear();
    // typical animation shenanigans :D
    int centerX = (WIDTH - 1) / 2;
    int centerY = (HEIGHT - 1) / 2;
    for (int i = 2; i < 44; i++) {
        int halfY = (int) i / 4;
        int halfX = i;
        int top = centerY - halfY;
        int bottom = centerY + halfY;
        int left = centerX - halfX;
        int right = centerX + halfX;

        top = std::max(0, top);
        left = std::max(0, left);
        bottom = std::min(HEIGHT - 1, bottom);
        right = std::min(WIDTH - 1, right);

        clear();
        draw_ui_box_for_animation(top, left, bottom, right);
        refresh();
        usleep(10000);
    }
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
}

/**
Helper for UI to print a centered message.

Input:  "totalScreenWidth" to keep message in bounds.
        "message" is the message to center.

Return: a reference to the new message.
*/
std::string &Input::print_center_helper(int totalScreenWidth, std::string &message) {
    int messageLength = message.length();
    if(messageLength < totalScreenWidth) {
        int totalPadding = totalScreenWidth - messageLength;
        int leftPadding = totalPadding / 2;
        int rightPadding = totalPadding - leftPadding;
        message = std::string(leftPadding, ' ') + message + std::string(rightPadding, ' ');
    }
    return message;
}

/**
Prints the end game message.
*/
void Input::endGame() {
    int totalScreenWidth = 78;
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    std::string endEntireGameMsg = "With no pokemon left...it appears the adventure has come to an end";
    endEntireGameMsg = print_center_helper(totalScreenWidth, endEntireGameMsg);
    mvaddstr(1, 1, endEntireGameMsg.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press escape to end your journey";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();
    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }
}

/**
Temporary UI for pokicenter's and pokimarts. Includes some animations!

Input:  "wm" is the WorldMap to pull data from. 
        "buildingType" is the type of building we're entering.
*/
void Input::print_pokicenter_interface(WorldMap &wm, char buildingType) {
    const char spinner[] = "\\|/-";
    const int ANIMATION_FRAMES = 320;
    const int FRAME_DELAY = 15625;

    std::string pad1;
    if (buildingType == 'C') {
        pad1 = "-------------------------Welcome to the Pokemon Center!-------------------------";
    } else {
        pad1 = "--------------------------Welcome to the Pokemon Mart!--------------------------";
    }

    // // == TEST == 
    // Pokemon tmp1(2, wm);
    // Pokemon tmp2(2, wm);
    // Pokemon tmp3(2, wm);
    // Pokemon tmp4(2, wm);
    // Pokemon tmp5(2, wm);
    // Pokemon tmp6(2, wm);
    // Pokemon tmp7(2, wm);
    // Pokemon tmp8(2, wm);
    // wm.pc->playersReservePokemon.push_back(tmp1);
    // wm.pc->playersReservePokemon.push_back(tmp2);
    // wm.pc->playersReservePokemon.push_back(tmp3);
    // wm.pc->playersReservePokemon.push_back(tmp4);
    // wm.pc->playersReservePokemon.push_back(tmp5);
    // wm.pc->playersReservePokemon.push_back(tmp6);
    // wm.pc->playersReservePokemon.push_back(tmp7);
    // wm.pc->playersReservePokemon.push_back(tmp8);
    // wm.pc->playersReservePokemon.push_back(tmp1);
    // wm.pc->playersReservePokemon.push_back(tmp2);
    // wm.pc->playersReservePokemon.push_back(tmp3);
    // wm.pc->playersReservePokemon.push_back(tmp4);
    // wm.pc->playersReservePokemon.push_back(tmp5);
    // wm.pc->playersReservePokemon.push_back(tmp6);
    // wm.pc->playersReservePokemon.push_back(tmp7);
    // wm.pc->playersReservePokemon.push_back(tmp8);
    // // ==      ==

    size_t len1 = pad1.size();

    for (int i = 0; i < ANIMATION_FRAMES; i++) {
        clear();
        usleep(FRAME_DELAY);

        size_t progress = i / 4;

        for (size_t j = 0; j < progress && j < len1; j++) {
            mvaddch(0, j, pad1[j]);
        }

        if (progress < len1) {
            mvaddch(0, progress, spinner[i % 4]);
        }
        refresh();
    }

    std::string pad2;
    int totalScreenWidth = WIDTH - 2;
    std::string centeredPad3;
    if (buildingType == 'C') {
        pad2 = "Press 1 to heal all pokemon, < to quit!";
        std::string pad3 = "2 to swap current pokemon for reserves (if you have any)";
        centeredPad3 = print_center_helper(totalScreenWidth, pad3);
    } else {
        pad2 = "Press 1 for +5 potions, 2 for +5 revives, 3 for +5 pokeballs, < to quit!";
        std::string pad3 = "4 for the SECRET room...";
        centeredPad3 = print_center_helper(totalScreenWidth, pad3);
    }

    std::string centeredPad2 = print_center_helper(totalScreenWidth, pad2);

    clear();

    for (size_t j = 0; j < len1 && j < WIDTH; j++) {
        mvaddch(0, j, pad1[j]);
    }

    mvaddstr(4, 1, centeredPad2.c_str());
    mvaddstr(5, 1, centeredPad3.c_str());
    refresh();

    if (buildingType == 'C') { // pokecenter
        bool choiceSelected = false;
        while (!choiceSelected) {
            int input = getch();
            if (input == '<') {
                choiceSelected = true;
            } else if (input == '1') { // heal all pokemon
                for (auto &row : wm.pc->playersPokemon) {
                    row.currentHp = row.hp;
                }
                choiceSelected = true;
            } else if (input == '2') {
                // allow player to swap pokemon!
                
                if (wm.pc->playersReservePokemon.size() > 0) {
                    swap_players_pokemon(wm);
                } else {
                    clear();
                    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
                    std::string introMessage = "Sorry! You don't appear to have any pokemon in reserve";
                    introMessage = print_center_helper(totalScreenWidth, introMessage);
                    mvaddstr(1, 1, introMessage.c_str());
                    for(int i = 1; i <= WIDTH - 2; i++) {
                        mvaddch(2, i, '-');
                    }

                    for(int i = 1; i <= WIDTH - 2; i++) {
                        mvaddch(18, i, '-');
                    }
                    std::string exitUiMessage = "Press escape to continue!";
                    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
                    mvaddstr(19, 1, exitUiMessage.c_str());
                    refresh();
                    bool pressedEscape = false;
                    while(!pressedEscape) {
                        int input = getch();
                        if(input == 27) {
                            pressedEscape = true;
                        }
                    }
                }
                choiceSelected = true;
            }
        }
    } else { // pokemart
        bool choiceSelected = false;
        while (!choiceSelected) {
            int input = getch();
            if (input == '<') {
                choiceSelected = true;
            } else if (input == '1') { // +5 potions
                wm.pc->potionCount += 5;
                choiceSelected = true;
            }  else if (input == '2') { // +5 revives
                wm.pc->reviveCount += 5;
                choiceSelected = true;
            }  else if (input == '3') { // +5 pokeballs
                wm.pc->pokeballCount += 5;
                choiceSelected = true;
            } else if (input == '4') {
                BlackJack b(*wm.pc, wm);
                b.print_black_jack_intro_screen();
                choiceSelected = true;
            }
        }
    }
}

/**
Handles swapping the player's pokemon.

Input:  "wm" for accessing player resources.
*/
void Input::swap_players_pokemon(WorldMap &wm) {
    int totalScreenWidth = 78;
    if (wm.pc->playersPokemon.size() == 6) {
        clear();
        draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
        std::string introMessage = "Select a pokemon to swap!";
        introMessage = print_center_helper(totalScreenWidth, introMessage);
        mvaddstr(1, 1, introMessage.c_str());
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }

        int printRow = 0;
        for (int i = 0; i < (int) wm.pc->playersPokemon.size(); i++) {
            std::string playerPokemonDisplay = "Option " + std::to_string(printRow + 1) + ": " + wm.pc->playersPokemon[i].name + " with level " + std::to_string(wm.pc->playersPokemon[i].level);
            playerPokemonDisplay = print_center_helper(totalScreenWidth, playerPokemonDisplay);
            mvaddstr(3 + printRow, 1, playerPokemonDisplay.c_str());
            printRow++;
        }

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(18, i, '-');
        }
        std::string exitUiMessage = "Press 1-6 to swap (if present) to continue";
        exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(19, 1, exitUiMessage.c_str());
        refresh();

        bool pressedEscape = false;
        int swapIndex = -1;
        while(!pressedEscape) {
            int input = getch();
            if(input == '1' && wm.pc->playersPokemon.size() >= 1) {
                pressedEscape = true;
                swapIndex = 0;
            } else if (input == '2' && wm.pc->playersPokemon.size() >= 2) {
                pressedEscape = true;
                swapIndex = 1;
            } else if (input == '3' && wm.pc->playersPokemon.size() >= 3) {
                pressedEscape = true;
                swapIndex = 2;
            } else if (input == '4' && wm.pc->playersPokemon.size() >= 4) {
                pressedEscape = true;
                swapIndex = 3;
            } else if (input == '5' && wm.pc->playersPokemon.size() >= 5) {
                pressedEscape = true;
                swapIndex = 4;
            } else if (input == '6' && wm.pc->playersPokemon.size() >= 6) {
                pressedEscape = true;
                swapIndex = 5;
            }
        }
        handle_reserve_swap(wm, true, swapIndex);
    } else {
        handle_reserve_swap(wm, false, -1);
    }
}

/**
Handles swapping the player's pokemon.

Input:  "wm" for accessing player resources.
        "isSwap" if the player is at max bag capacity.
        "swapIndex" is the desired index the player wants to swap.
*/
void Input::handle_reserve_swap(WorldMap &wm, bool isSwap, int swapIndex) {
    int scrollBottom = 0;
    while (true) {
        std::string title = "Select a pokemon from the pokecenter!";
        draw_pokemon_center_reserve_menu(wm, title, scrollBottom);
        int input = getch();
        int choice = input - '1';
        if (choice >= 0 && choice < 9) {
            int idx = scrollBottom + choice;
            if (idx < (int) wm.pc->playersReservePokemon.size()) {
                if (!isSwap) {
                    wm.pc->playersPokemon.push_back(wm.pc->playersReservePokemon[idx]);
                    wm.pc->playersReservePokemon.erase(wm.pc->playersReservePokemon.begin() + idx);
                } else {
                    Pokemon tmp = wm.pc->playersPokemon[swapIndex];
                    wm.pc->playersPokemon[swapIndex] = wm.pc->playersReservePokemon[idx];
                    wm.pc->playersReservePokemon[idx] = tmp;
                }
                break;
            }
        } else if (input == KEY_UP) {
            if (scrollBottom > 0) scrollBottom--;
        } else if (input == KEY_DOWN) {
            if (scrollBottom + 9 < (int) wm.pc->playersReservePokemon.size()) scrollBottom++;
        }
    }
}

/**
Draws the reserve center pokemon list.

Input:  "wm" for accessing player resources.
        "title" is the title to display.
        "scrollBottom" to keep track of scrolling feature.
*/
void Input::draw_pokemon_center_reserve_menu(WorldMap &wm, std::string &title, int scrollBottom) {
    int totalScreenWidth = 78;
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    std::string msg = print_center_helper(totalScreenWidth, title);
    mvaddstr(1, 1, msg.c_str());
    for (int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    for (int i = 0; i < 9 && (scrollBottom + i) < (int) wm.pc->playersReservePokemon.size(); i++) {
        auto &p = wm.pc->playersReservePokemon[scrollBottom + i];
        std::string line = "Option " + std::to_string(i + 1 + scrollBottom) + ": " + p.name + " lvl " + std::to_string(p.level) + " (press " + std::to_string(i + 1) + " to add)";
        line = print_center_helper(totalScreenWidth, line);
        mvaddstr(6 + i, 1, line.c_str());
    }
    for (int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitMsg = "Press 1-9 to swap, up arrow and down arrow to scroll";
    exitMsg = print_center_helper(totalScreenWidth, exitMsg);
    mvaddstr(19, 1, exitMsg.c_str());
    refresh();
}

/**
My overly drawn out method for the intro to battle UI screen, lol.

Input:  "pokemonLevel" for the pokemon's level.
        "wm" for world map access to csvreaders etc.
*/
void Input::print_wild_pokimon_encounter_ui_and_spawn_pokemon(int pokemonLevel, WorldMap &wm) {
    Pokemon newPokemon(pokemonLevel, wm);

    std::string pokemonFightMessage = "You've stumbled upon a wild " + newPokemon.name + ". It's expecting a fight!";
    std::string exitUiMessage = "Press any option 1-6 for which you have a slotted pokemon to continue";
    int totalScreenWidth = 78; // for this use-case
    pokemonFightMessage = print_center_helper(totalScreenWidth, pokemonFightMessage);
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);

    default_box_animation();
    mvaddstr(1, 1, pokemonFightMessage.c_str()); // needs const char * as input!
    for(int i = 1; i < WIDTH - 1; i++) {
        mvaddch(2, i, '-');
    }

    std::string pokemonHeaderMessage = newPokemon.name + " has the following stats:";
    mvaddstr(3, 1, pokemonHeaderMessage.c_str()); // header
    std::string newPokemonLevel = "level: " + std::to_string(newPokemon.level);
    mvaddstr(4, 3, newPokemonLevel.c_str());
    mvaddstr(5, 1, "stats: ");

    // === STATS ROW 1 ===
    std::string hpMessage = "hp:" + std::to_string(newPokemon.hp);
    std::string attackMessage = "attack:" + std::to_string(newPokemon.attack);
    std::string defenseMessage = "defense:" + std::to_string(newPokemon.defense);

    int maxTextWidthForStats = 72;
    int totalWidthForStatsOne = hpMessage.size() + attackMessage.size() + defenseMessage.size();
    int totalPaddingForStatsOne = std::max(0, maxTextWidthForStats - totalWidthForStatsOne);
    int paddingPerGapForStatsOne = totalPaddingForStatsOne / 4;
    int extraPaddingForStatsOne = totalPaddingForStatsOne % 4; // for the extra bit

    std::string leftPadOne = std::string(paddingPerGapForStatsOne + (extraPaddingForStatsOne > 0), ' ');
    std::string midPadOneOne = std::string(paddingPerGapForStatsOne + (extraPaddingForStatsOne > 1), ' ');
    std::string midPadOneTwo = std::string(paddingPerGapForStatsOne + (extraPaddingForStatsOne > 2), ' ');
    std::string rightPadOne = std::string(paddingPerGapForStatsOne, ' ');

    std::string totalMessageForStatsOne = leftPadOne + hpMessage + midPadOneOne + attackMessage + midPadOneTwo + defenseMessage + rightPadOne;

    mvaddstr(6, 3, totalMessageForStatsOne.c_str());

    // ===================

    // === STATS ROW 2 ===
    std::string speedMessage = "speed:" + std::to_string(newPokemon.speed);
    std::string spAttackMessage = "spAttack:" + std::to_string(newPokemon.spAttack);
    std::string spDefenseMessage = "spDefense:" + std::to_string(newPokemon.spDefense);

    int totalWidthForStatsTwo = speedMessage.size() + spAttackMessage.size() + spDefenseMessage.size();
    int totalPaddingForStatsTwo = maxTextWidthForStats - totalWidthForStatsTwo;
    int paddingPerGapForStatsTwo = totalPaddingForStatsTwo / 4;
    int extraPaddingForStatsTwo = totalPaddingForStatsTwo % 4; // for the extra bit

    std::string leftPadTwo = std::string(paddingPerGapForStatsTwo + (extraPaddingForStatsTwo > 0), ' ');
    std::string midPadTwoOne = std::string(paddingPerGapForStatsTwo + (extraPaddingForStatsTwo > 1), ' ');
    std::string midPadTwoTwo = std::string(paddingPerGapForStatsTwo + (extraPaddingForStatsTwo > 2), ' ');
    std::string rightPadTwo = std::string(paddingPerGapForStatsTwo, ' ');

    std::string totalMessageForStatsTwo = leftPadTwo + speedMessage + midPadTwoOne + spAttackMessage + midPadTwoTwo + spDefenseMessage + rightPadTwo;

    mvaddstr(7, 3, totalMessageForStatsTwo.c_str());

    // ===================

    mvaddstr(8, 1, (char *)"Moves: ");
    int tmpMoveCounter = 9;
    for (const auto &row : newPokemon.pokemonMoves) { // we want to print each of it's moves
        if (row.power != INT_MAX && row.accuracy != INT_MAX) {
            std::string accuracyMessage = "accuracy: " + std::to_string(row.accuracy);
            std::string powerMessage = "power: " + std::to_string(row.power);
            std::string moveMessage = row.identifier + " with " + powerMessage + ", " + accuracyMessage;
            mvaddstr(tmpMoveCounter++, 3, moveMessage.c_str());
        } else if (row.power != INT_MAX) {
            std::string powerMessage = "power: " + std::to_string(row.power);
            std::string moveMessage = row.identifier + " with " + powerMessage;
            mvaddstr(tmpMoveCounter++, 3, moveMessage.c_str());
        } else if (row.accuracy != INT_MAX) {
            std::string accuracyMessage = "accuracy: " + std::to_string(row.accuracy);
            std::string moveMessage = row.identifier + " with " + accuracyMessage;
            mvaddstr(tmpMoveCounter++, 3, moveMessage.c_str());
        } else {
            std::string moveMessage = row.identifier;
            mvaddstr(tmpMoveCounter++, 3, moveMessage.c_str());
        }
    }

    std::string selectPokemonToFightMessage = "Please Select One of Your Pokemon:";
    mvaddstr(tmpMoveCounter++, 1, selectPokemonToFightMessage.c_str());

    int k = 1;
    for (auto &row : wm.pc->playersPokemon) { // should be limited to 6, lol
        if (row.currentHp < 0) {
            row.currentHp = 0;
        }
        std::string pokemonOption = "Option " + std::to_string(k++) + ": " + row.name + " with " + std::to_string(row.currentHp) + "/" + std::to_string(row.hp) + " (hp)";
        mvaddstr(tmpMoveCounter++, 3, pokemonOption.c_str());
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();
    
    start_pokemon_fight_cycle(wm, nullptr, &newPokemon);
}

/**
The start UI for the player to choose their pokemon.

Input:  "wm" is the world map for access to csv readers and player.
*/
void Input::start_screen_and_let_player_choose_pokemon(WorldMap &wm) {
    clear();
    // more animation, peak
    int centerX = (WIDTH - 1) / 2;
    int centerY = (HEIGHT - 1) / 2;
    int top = centerY - 1;
    int bottom = centerY + 1;
    int left = centerX - 1;
    int right = centerX + 1;
    bool isHorizontalGrow = false;
    int count = 0;
    for(int i = 2; i < 44; i++) {

        if(isHorizontalGrow) {
            left -= 2;
            right += 2;
            count++;
            if (count == 4) {
                count = 0;
                isHorizontalGrow = false;
            }
        } else {
            top -= 1;
            bottom += 1;
            count++;
            if (count == 4) {
                count = 0;
                isHorizontalGrow = true;
            }
        }

        // cap the boundaries
        top = std::max(0, top);
        left = std::max(0, left);
        bottom = std::min(HEIGHT - 1, bottom);
        right = std::min(WIDTH - 1, right);

        clear();
        draw_ui_box_for_animation(top, left, bottom, right);
        refresh();
        usleep(10000);
    }
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);

    int totalScreenWidth = 78; // for this use-case

    std::string introMessage = "Welcome to THE GAME";
    introMessage = print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    std::string authorMessage = "Author: Westly (the goat)";
    authorMessage = print_center_helper(totalScreenWidth, authorMessage);
    mvaddstr(3, 1, authorMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(4, i, '-');
    }

    std::string starterPokemonInfo = "Please Select Your Starter Pokemom:";
    mvaddstr(5, 1, starterPokemonInfo.c_str());

    // summon 3 pokemon (must be level 1!!!)
    Pokemon option1(1, wm);
    while(option1.level != 1) {
        Pokemon option1(1, wm);
    }
    Pokemon option2(1, wm);
    while(option1.level != 1) {
        Pokemon option2(1, wm);
    }
    Pokemon option3(1, wm);
    while(option1.level != 1) {
        Pokemon option3(1, wm);
    }

    // print all 3 pokemon stats
    // *****************************
    std::string pokemonChoice1Line1 = "Option 1: " + option1.name + " with " + std::to_string(option1.hp) + " (hp), " + std::to_string(option1.attack) + " (attack), " + std::to_string(option1.defense) + " (defense), ";
    mvaddstr(7, 5, pokemonChoice1Line1.c_str());
    std::string pokemonChoice1Line2 = std::to_string(option1.speed) + " (speed), " + std::to_string(option1.spAttack) + " (spAttack), " + std::to_string(option1.spDefense) + " (spDefense).";
    mvaddstr(8, 15, pokemonChoice1Line2.c_str());
    std::string pokemonChoice1Line3 = "Move(s): ";
    for(size_t i = 0; i < option1.pokemonMoves.size(); i++) {
        pokemonChoice1Line3 += option1.pokemonMoves[i].identifier;
        if(i != option1.pokemonMoves.size() - 1) {
            pokemonChoice1Line3 += ", ";
        }
    }
    mvaddstr(9, 15, pokemonChoice1Line3.c_str());
    
    std::string pokemonChoice2Line1 = "Option 2: " + option2.name + " with " + std::to_string(option2.hp) + " (hp), " + std::to_string(option2.attack) + " (attack), " + std::to_string(option2.defense) + " (defense), ";
    mvaddstr(11, 5, pokemonChoice2Line1.c_str());
    std::string pokemonChoice2Line2 = std::to_string(option2.speed) + " (speed), " + std::to_string(option2.spAttack) + " (spAttack), " + std::to_string(option2.spDefense) + " (spDefense).";
    mvaddstr(12, 15, pokemonChoice2Line2.c_str());
    std::string pokemonChoice2Line3 = "Move(s): ";
    for(size_t i = 0; i < option2.pokemonMoves.size(); i++) {
        pokemonChoice2Line3 += option2.pokemonMoves[i].identifier;
        if(i != option2.pokemonMoves.size() - 1) {
            pokemonChoice2Line3 += ", ";
        }
    }
    mvaddstr(13, 15, pokemonChoice2Line3.c_str());

    std::string pokemonChoice3Line1 = "Option 3: " + option3.name + " with " + std::to_string(option3.hp) + " (hp), " + std::to_string(option3.attack) + " (attack), " + std::to_string(option3.defense) + " (defense), ";
    mvaddstr(15, 5, pokemonChoice3Line1.c_str());
    std::string pokemonChoice3Line2 = std::to_string(option3.speed) + " (speed), " + std::to_string(option3.spAttack) + " (spAttack), " + std::to_string(option3.spDefense) + " (spDefense).";
    mvaddstr(16, 15, pokemonChoice3Line2.c_str());
    std::string pokemonChoice3Line3 = "Move(s): ";
    for(size_t i = 0; i < option3.pokemonMoves.size(); i++) {
        pokemonChoice3Line3 += option3.pokemonMoves[i].identifier;
        if(i != option3.pokemonMoves.size() - 1) {
            pokemonChoice3Line3 += ", ";
        }
    }
    mvaddstr(17, 15, pokemonChoice3Line3.c_str());
    // *****************************
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    std::string helpfulUIMessage = "Press 1-3 to continue";
    helpfulUIMessage = print_center_helper(totalScreenWidth, helpfulUIMessage);
    mvaddstr(19, 1, helpfulUIMessage.c_str());
    refresh();

    bool isValidChoice = false;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            wm.pc->playersPokemon.push_back(option1);
            isValidChoice = true;
        } else if (input == '2') {
            wm.pc->playersPokemon.push_back(option2);
            isValidChoice = true;
        } else if (input == '3') {
            wm.pc->playersPokemon.push_back(option3);
            isValidChoice = true;
        }
    }

    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);

    std::string exitStartMessage = "Congrats On Selecting Your First Pokemon!";
    exitStartMessage = print_center_helper(totalScreenWidth, exitStartMessage);

    std::string pcFirstPokemon = "*" + wm.pc->playersPokemon[0].name + "*";
    pcFirstPokemon = print_center_helper(totalScreenWidth, pcFirstPokemon);

    mvaddstr(9, 1, exitStartMessage.c_str());
    mvaddstr(11, 1, pcFirstPokemon.c_str());
    
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }

    refresh();
}

/**
Simulates the player/trainer battle mechanic.

Input:  "wm" is the world map for access to csvreaders.
        "t" is the trainer the user is fighting.
*/
void Input::simulate_trainer_battle(WorldMap &wm, Trainer &t) {
    default_box_animation();

    int totalScreenWidth = 78;
    std::string introMessage = std::string("A ") + get_trainer_name(static_cast<char>(t.trainerType)) + " has challenged you to a duel";
    introMessage = print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    mvaddstr(3, 1, std::string("They Have the Following Pokemon:").c_str());

    size_t i;
    int printRowCount = 5;
    for (i = 0; i < t.trainersPokemon.size(); i++) {
        totalScreenWidth = 76;
        std::string trainerPokemonInfo = t.trainersPokemon[i].name + " is level " + std::to_string(t.trainersPokemon[i].level) + " has " + std::to_string(t.trainersPokemon[i].hp) + " (hp) " 
                                          + std::to_string(t.trainersPokemon[i].attack) + " (atk) " + std::to_string(t.trainersPokemon[i].defense) + " (def) ";
        std::string trainerPokemonInfo2 = std::to_string(t.trainersPokemon[i].speed) + " (sp) " + std::to_string(t.trainersPokemon[i].spAttack) + " (spAtk) " 
                                          + std::to_string(t.trainersPokemon[i].spDefense) + " (spDef) ";
        trainerPokemonInfo = print_center_helper(totalScreenWidth, trainerPokemonInfo);
        trainerPokemonInfo2 = print_center_helper(totalScreenWidth, trainerPokemonInfo2);
        mvaddstr(printRowCount++, 3, trainerPokemonInfo.c_str());
        mvaddstr(printRowCount++, 3, trainerPokemonInfo2.c_str());
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }
    refresh();

    // now make the player choose their pokemon!
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    std::string choosePlayerPokemonIntroMessage = "Please select 1 of your pokemon to duel";
    choosePlayerPokemonIntroMessage = print_center_helper(totalScreenWidth, choosePlayerPokemonIntroMessage);
    mvaddstr(1, 1, choosePlayerPokemonIntroMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    int printCounter = 4;
    int k = 1;
    for (auto const &row : wm.pc->playersPokemon) {
        std::string playerPokemonInfo = "Option " + std::to_string(k) + ": " + row.name + " is level " + std::to_string(row.level) + " has " + std::to_string(row.currentHp) + "/" + std::to_string(row.hp) + " (hp) " 
                                          + std::to_string(row.attack) + " (atk) " + std::to_string(row.defense) + " (def) ";
        std::string playerPokemonInfo2 = std::to_string(row.speed) + " (sp) " + std::to_string(row.spAttack) + " (spAtk) " 
                                          + std::to_string(row.spDefense) + " (spDef) ";
        mvaddstr(printCounter++, 3, playerPokemonInfo.c_str());
        mvaddstr(printCounter++, 13, playerPokemonInfo2.c_str());
        k++;
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage2 = "Press 1-6 to select any filled pokemon slot and continue";
    exitUiMessage2 = print_center_helper(totalScreenWidth, exitUiMessage2);
    mvaddstr(19, 1, exitUiMessage2.c_str());

    start_pokemon_fight_cycle(wm, &t, nullptr);
}

/**
Controls the pokemon's fight cycle.

Input:  "wm" is the world map for access to csv data.
        "t" is the trainer the user is fighting.
        "wildPokemon" is the wild pokemon the user is fighting.
*/
void Input::start_pokemon_fight_cycle(WorldMap &wm, Trainer *t, Pokemon *wildPokemon) {
    bool isWildPokemon = wildPokemon ? true : false;
    bool failedWildPokemonCatch = false;
    bool doesPlayerHaveAnyPokemonWithHp = false; // ensures fight starts when player has a pokemon able to fight
    for (auto const &row : wm.pc->playersPokemon) {
        if (row.currentHp > 0) {
            doesPlayerHaveAnyPokemonWithHp = true;
            break;
        }
    }

    if (!doesPlayerHaveAnyPokemonWithHp) { // fights will not initiate then
        pokemonFightEndUI(false, isWildPokemon, wildPokemon, true, false);
        return;
    }
    flushinp(); // clears any old input bug
    bool isValidChoice = false;
    int pokemonChoice = -1;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            if (wm.pc->playersPokemon.size() >= 1 && wm.pc->playersPokemon[0].currentHp > 0) { // Note: pokemon must have > 0 HP to actually fight, lol
                isValidChoice = true;
                pokemonChoice = 0;
            }
        } else if (input == '2') {
            if (wm.pc->playersPokemon.size() >= 2 && wm.pc->playersPokemon[1].currentHp > 0) {
                isValidChoice = true;
                pokemonChoice = 1;
            }
        } else if (input == '3') {
            if (wm.pc->playersPokemon.size() >= 3 && wm.pc->playersPokemon[2].currentHp > 0) {
                isValidChoice = true;
                pokemonChoice = 2;
            }
        } else if (input == '4') {
            if (wm.pc->playersPokemon.size() >= 4 && wm.pc->playersPokemon[3].currentHp > 0) {
                isValidChoice = true;
                pokemonChoice = 3;
            }
        } else if (input == '5') {
            if (wm.pc->playersPokemon.size() >= 5 && wm.pc->playersPokemon[4].currentHp > 0) {
                isValidChoice = true;
                pokemonChoice = 4;
            }
        } else if (input == '6') {
            if (wm.pc->playersPokemon.size() >= 6 && wm.pc->playersPokemon[5].currentHp > 0) {
                isValidChoice = true;
                pokemonChoice = 5;
            }
        }
    }

    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalScreenWidth = 78;
    std::string introMessage = "You've sent " + wm.pc->playersPokemon[pokemonChoice].name + " to fight";
    introMessage = print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    int trainerRandPokemon = -1;
    if (t) {
        trainerRandPokemon = rand() % t->trainersPokemon.size();
    }
    Pokemon *enemy;
    if (wildPokemon) {
        enemy = wildPokemon;
    } else {
        enemy = &t->trainersPokemon[trainerRandPokemon];
    }

    // ======= COMBAT LOOP =======
    bool aRosterHasBeenFullyExhausted = false;
    bool didWin = false;
    bool didFlee = false;
    int attempsToFleeCount = 0;
    while (!aRosterHasBeenFullyExhausted && !didFlee && !failedWildPokemonCatch) {
        while (wm.pc->playersPokemon[pokemonChoice].currentHp > 0 && enemy->currentHp > 0) {
            pokemonFightRoundLoop(wm, *enemy, pokemonChoice, isWildPokemon, didFlee, attempsToFleeCount, failedWildPokemonCatch);
            if (didFlee) {
                break;
            }
            if (failedWildPokemonCatch) {
                pokemonFightEndUI(didWin, isWildPokemon, wildPokemon, didFlee, failedWildPokemonCatch);
                return;
            }
        }
        if (wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
            wm.pc->playersPokemon[pokemonChoice].currentHp = 0;
        }
        if (didFlee) {
            break;
        }

        if (enemy->currentHp <= 0) { // player wins this battle
            if (!t) { // wildPokemon, so no "roster"
                aRosterHasBeenFullyExhausted = true;
            } else { // Adjust trainer's lineup
                if (!t->trainersPokemon.empty() && trainerRandPokemon != -1) {
                    t->trainersPokemon.erase(t->trainersPokemon.begin() + trainerRandPokemon);

                    if (t->trainersPokemon.empty()) {
                        aRosterHasBeenFullyExhausted = true;
                    } else { // select a new pokemon
                        trainerRandPokemon = rand() % t->trainersPokemon.size();
                        enemy = &t->trainersPokemon[trainerRandPokemon];

                        clear();
                        draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
                        std::string trainerNewPokemonIntro = "You may have won the battle, but the war continues";
                        trainerNewPokemonIntro = print_center_helper(totalScreenWidth, trainerNewPokemonIntro);
                        mvaddstr(1, 1, trainerNewPokemonIntro.c_str());
                        for(int i = 1; i <= WIDTH - 2; i++) {
                            mvaddch(2, i, '-');
                        }

                        std::string thePokemonTheTrainerSelectedMessage = "The trainers chooses " + enemy->name;
                        thePokemonTheTrainerSelectedMessage = print_center_helper(totalScreenWidth, thePokemonTheTrainerSelectedMessage);
                        mvaddstr(10, 1, thePokemonTheTrainerSelectedMessage.c_str());

                        for(int i = 1; i <= WIDTH - 2; i++) {
                            mvaddch(18, i, '-');
                        }
                        std::string exitUiMessage3 = "Press escape to continue";
                        exitUiMessage3 = print_center_helper(totalScreenWidth, exitUiMessage3);
                        mvaddstr(19, 1, exitUiMessage3.c_str());
                        refresh();
                        bool pressedEscape = false;
                        while(!pressedEscape) {
                            int input = getch();
                            if(input == 27) {
                                pressedEscape = true;
                            }
                        }
                        clear();
                    }
                }
            }
            didWin = true;
        } else {
            aRosterHasBeenFullyExhausted = true;
            for (auto const &row : wm.pc->playersPokemon) { // check if player still has active pokemon
                if (row.currentHp > 0) {
                    aRosterHasBeenFullyExhausted = false;
                    break;
                }
            }
            if (!aRosterHasBeenFullyExhausted) {
                clear();
                draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
                std::string chooseAnotherPokemonMessage = "It seems the foe has won, but the battle continues";
                std::string chooseYourNextPokemon = "Choose your next healthy pokemon (>0 hp):";
                chooseAnotherPokemonMessage = print_center_helper(totalScreenWidth, chooseAnotherPokemonMessage);
                mvaddstr(1, 1, chooseAnotherPokemonMessage.c_str());
                for(int i = 1; i <= WIDTH - 2; i++) {
                    mvaddch(2, i, '-');
                }
                chooseYourNextPokemon = print_center_helper(totalScreenWidth, chooseYourNextPokemon);
                mvaddstr(3, 1, chooseYourNextPokemon.c_str());

                int printCounter = 4;
                int k = 1;
                for (auto const &row : wm.pc->playersPokemon) {
                    std::string playerPokemonInfo = "Option " + std::to_string(k) + ": " + row.name + " is level " + std::to_string(row.level) + " has " + std::to_string(row.currentHp) + "/" + std::to_string(row.hp) + " (hp) " 
                                                    + std::to_string(row.attack) + " (atk) " + std::to_string(row.defense) + " (def) ";
                    std::string playerPokemonInfo2 = std::to_string(row.speed) + " (sp) " + std::to_string(row.spAttack) + " (spAtk) " 
                                                    + std::to_string(row.spDefense) + " (spDef) ";
                    mvaddstr(printCounter++, 3, playerPokemonInfo.c_str());
                    mvaddstr(printCounter++, 13, playerPokemonInfo2.c_str());
                    k++;
                }
                refresh();

                isValidChoice = false;
                pokemonChoice = -1;
                while (!isValidChoice) {
                    int input = getch();
                    if (input == '1') {
                        if (wm.pc->playersPokemon.size() >= 1 && wm.pc->playersPokemon[0].currentHp > 0) { // Note: pokemon must have > 0 HP to actually fight, lol
                            isValidChoice = true;
                            pokemonChoice = 0;
                        }
                    } else if (input == '2') {
                        if (wm.pc->playersPokemon.size() >= 2 && wm.pc->playersPokemon[1].currentHp > 0) {
                            isValidChoice = true;
                            pokemonChoice = 1;
                        }
                    } else if (input == '3') {
                        if (wm.pc->playersPokemon.size() >= 3 && wm.pc->playersPokemon[2].currentHp > 0) {
                            isValidChoice = true;
                            pokemonChoice = 2;
                        }
                    } else if (input == '4') {
                        if (wm.pc->playersPokemon.size() >= 4 && wm.pc->playersPokemon[3].currentHp > 0) {
                            isValidChoice = true;
                            pokemonChoice = 3;
                        }
                    } else if (input == '5') {
                        if (wm.pc->playersPokemon.size() >= 5 && wm.pc->playersPokemon[4].currentHp > 0) {
                            isValidChoice = true;
                            pokemonChoice = 4;
                        }
                    } else if (input == '6') {
                        if (wm.pc->playersPokemon.size() >= 6 && wm.pc->playersPokemon[5].currentHp > 0) {
                            isValidChoice = true;
                            pokemonChoice = 5;
                        }
                    }
                }
                clear();
            }
            didWin = false;
        }
    }

    clear();
    pokemonFightEndUI(didWin, isWildPokemon, wildPokemon, didFlee, failedWildPokemonCatch);
}

/**
Signals UI to mention who won the fight.

Input:  "wm" is the world map for access to csv data.
        "didWin" signals if the player won.
        "isWildPokemon" signals if the encounter included a wild pokemon.
        "wildPokemon" is the wildPokemon.
        "didFlee" signals if the player fled.
        "failedWildPokemonCatch" signals the player failed to catch the wild pokemon.
*/
void Input::pokemonFightEndUI(bool didWin, bool isWildPokemon, Pokemon *wildPokemon, bool didFlee, bool failedWildPokemonCatch) {
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalScreenWidth = 78;

    if (failedWildPokemonCatch) {
        std::string playerFailedMessage = "The wild " + (*wildPokemon).name + " has fled";
        playerFailedMessage = print_center_helper(totalScreenWidth, playerFailedMessage);
        mvaddstr(1, 1, playerFailedMessage.c_str());
    } else {
        if (!didFlee) {
            // once a roster is exhausted
            if (didWin) {
                std::string playerWinMessage;
                if (isWildPokemon) {
                    // catch sequence
                    playerWinMessage = "The wild pokemon" + wildPokemon->name + "has been defeated!";

                    // TODO: level up player's pokemon maybe? Mention what they're rewarded
                } else {
                    // trainer defeat
                    playerWinMessage = "You have defeated the trainer!";

                    // TODO: level up player's pokemon maybe? Mention what they're rewarded
                }
                playerWinMessage = print_center_helper(totalScreenWidth, playerWinMessage);
                mvaddstr(1, 1, playerWinMessage.c_str());
            } else {
                std::string playerFailedMessage;
                if (isWildPokemon) {    
                    // pokemon gets away
                    playerFailedMessage = "You've been bested..." + wildPokemon->name + " has gotten away";
                } else {
                    // the trainer has won
                    playerFailedMessage = "The trainer has won, the tale is of defeat.";
                }
                playerFailedMessage = print_center_helper(totalScreenWidth, playerFailedMessage);
                mvaddstr(1, 1, playerFailedMessage.c_str());
            }
        } else {
            std::string playerFleeMessage;
            if (isWildPokemon && wildPokemon != nullptr) {
                playerFleeMessage = "You've successfully escaped " + wildPokemon->name;
            } else {
                playerFleeMessage = "None of your pokemon have any hp to fight, the battle is already decided";
            }
            playerFleeMessage = print_center_helper(totalScreenWidth, playerFleeMessage);
            mvaddstr(1, 1, playerFleeMessage.c_str());
        }
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage2 = "Press escape to continue";
    exitUiMessage2 = print_center_helper(totalScreenWidth, exitUiMessage2);
    mvaddstr(19, 1, exitUiMessage2.c_str());

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }
    refresh();
}

/**
Executes a battle round.

Input:  "wm" is the world map for access to csv data.
        "enemy" is the pokemon the user is fighting.
        "ally" is the user's pokemon.
        "wildPokemon" is the wildPokemon.
        "didFlee" signals if the player fled.
        "attempsToFleeCount" keeps track of number of times player tried to flee.
        "failedWildPokemonCatch" signals the player failed to catch the wild pokemon.
*/
void Input::pokemonFightRoundLoop(WorldMap &wm, Pokemon &enemy, int &ally, bool isWildPokemon, bool &didFlee, int &attempsToFleeCount, bool &failedWildPokemonCatch) {
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    // print health bars
    std::string playerPokemonHealth = wm.pc->playersPokemon[ally].name + " health: " + std::to_string(wm.pc->playersPokemon[ally].currentHp) + "/" + std::to_string(wm.pc->playersPokemon[ally].hp);
    std::string enemyPokemonHealth = enemy.name + " health: " + std::to_string(enemy.currentHp) + "/" + std::to_string(enemy.hp);
    mvaddstr(3, 1, playerPokemonHealth.c_str());
    int xRight = WIDTH - enemyPokemonHealth.length() - 1;
    mvaddstr(3, xRight, enemyPokemonHealth.c_str());

    int printCounter = 6;
    int k = 1;
    for (const auto &row : wm.pc->playersPokemon[ally].pokemonMoves) {
        if (row.power != INT_MAX && row.accuracy != INT_MAX) {
            std::string accuracyMessage = "accuracy: " + std::to_string(row.accuracy);
            std::string powerMessage = "power: " + std::to_string(row.power);
            std::string moveMessage = "Option " + std::to_string(k) + ": " + row.identifier + " with " + powerMessage + ", " + accuracyMessage;
            mvaddstr(printCounter++, 3, moveMessage.c_str());
            k++;
        } else if (row.power != INT_MAX) {
            std::string powerMessage = "power: " + std::to_string(row.power);
            std::string moveMessage = "Option " + std::to_string(k) + ": " + row.identifier + " with " + powerMessage;
            mvaddstr(printCounter++, 3, moveMessage.c_str());
            k++;
        } else if (row.accuracy != INT_MAX) {
            std::string accuracyMessage = "accuracy: " + std::to_string(row.accuracy);
            std::string moveMessage = "Option " + std::to_string(k) + ": " + row.identifier + " with " + accuracyMessage;
            mvaddstr(printCounter++, 3, moveMessage.c_str());
            k++;
        } else {
            std::string moveMessage = "Option " + std::to_string(k) + ": " + row.identifier;
            mvaddstr(printCounter++, 3, moveMessage.c_str());
            k++;
        }
    }

    // print out bag stuff ===
    std::string bagMessage = "Bag:";
    std::string potionMessage = "Potions - " + std::to_string(wm.pc->potionCount);
    std::string reviveMessage = "Revives - " + std::to_string(wm.pc->reviveCount);
    std::string pokeballMessage = "Pokeballs - " + std::to_string(wm.pc->pokeballCount);

    // 11-17
    for(int i = WIDTH - 16; i <= WIDTH - 2; i++) {
        mvaddch(12, i, '-');
        mvaddch(14, i, '-');
    }

    mvaddch(12, WIDTH - 16, '+');
    for (int i = 13; i <= 17; i++) {
        mvaddch(i, WIDTH - 16, '|');
    }

    mvaddstr(13, WIDTH - 15, bagMessage.c_str());
    mvaddstr(15, WIDTH - 15, potionMessage.c_str());
    mvaddstr(16, WIDTH - 15, reviveMessage.c_str());
    mvaddstr(17, WIDTH - 15, pokeballMessage.c_str());
    //                    ===
    
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    int totalScreenWidth = 78;
    std::string exitUiMessage = "1-6 filled move, 7 opens bag, 8 to flee (if wild pokemon), 9 switch pokemon";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    int moveChoice = 0;
    bool isValidChoice = false;
    bool isBagAction = false;
    bool triedToFlee = false;
    bool switchedPokemon = false;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            if (wm.pc->playersPokemon[ally].pokemonMoves.size() >= 1) {
                isValidChoice = true;
                moveChoice = 0;
            }
        } else if (input == '2') {
            if (wm.pc->playersPokemon[ally].pokemonMoves.size() >= 2) {
                isValidChoice = true;
                moveChoice = 1;
            }
        } else if (input == '3') {
            if (wm.pc->playersPokemon[ally].pokemonMoves.size() >= 3) {
                isValidChoice = true;
                moveChoice = 2;
            }
        } else if (input == '4') {
            if (wm.pc->playersPokemon[ally].pokemonMoves.size() >= 4) {
                isValidChoice = true;
                moveChoice = 3;
            }
        } else if (input == '5') {
            if (wm.pc->playersPokemon[ally].pokemonMoves.size() >= 5) {
                isValidChoice = true;
                moveChoice = 4;
            }
        } else if (input == '6') {
            if (wm.pc->playersPokemon[ally].pokemonMoves.size() >= 6) {
                isValidChoice = true;
                moveChoice = 5;
            }
        } else if (input == '7') {
            // open the player's bag
            isBagAction = true;
            isValidChoice = true;
        } else if (input == '8') { // player desires to flee
            if (isWildPokemon) { // cannot flee a trainer, must be a wild pokemon
                didFlee = calculateChanceToFlee(wm, enemy, ally, attempsToFleeCount++);
                isValidChoice = true;
                triedToFlee = true;
            }
        } else if (input == '9') { // player desires to switch pokemon
            switchPlayerPokemon(wm, ally);
            switchedPokemon = true;
            isValidChoice = true;
        } else if (input == '0') { // for tester, nukes trainer pokemon
            enemy.currentHp = 0;
            isValidChoice = true;
        }
    }

    Moves playersPokemonMove = wm.pc->playersPokemon[ally].pokemonMoves[moveChoice];

    if (enemy.pokemonMoves.empty()) return;
    
    int trainerMove = (int) rand() % enemy.pokemonMoves.size();

    bool isPlayerTurn = isPlayerTurnOnStart(wm, enemy.pokemonMoves[trainerMove], playersPokemonMove, enemy, ally);

    // Note: bag, flee, and switch action overrides turn priority
    bool usedBagItem = false;
    bool didNotBackOutOfBagItem = true;
    if (!triedToFlee) {
        if (switchedPokemon) { // switched pokemon
            trainerAttackUI(wm, ally, enemy, trainerMove, isWildPokemon);
        } 
        else if (isBagAction) { // used a bag item
            initiateBagUILoop(wm, enemy, usedBagItem, isWildPokemon, didNotBackOutOfBagItem, failedWildPokemonCatch);
            if (failedWildPokemonCatch) {
                return;
            }
            if (didNotBackOutOfBagItem && usedBagItem && enemy.currentHp > 0) {
                trainerAttackUI(wm, ally, enemy, trainerMove, isWildPokemon);
            }
        } 
        else { // regular fighting mechanics
            if (isPlayerTurn) {
                playerAttackUI(wm, ally, enemy, playersPokemonMove);

                if (enemy.currentHp > 0) {
                    trainerAttackUI(wm, ally, enemy, trainerMove, isWildPokemon);
                }
            } else {
                trainerAttackUI(wm, ally, enemy, trainerMove, isWildPokemon);

                if (wm.pc->playersPokemon[ally].currentHp > 0) {
                    playerAttackUI(wm, ally, enemy, playersPokemonMove);
                }
            }
        }
    } 
    else {
        if (!didFlee) { // if player didn't successfully flee
            trainerAttackUI(wm, ally, enemy, trainerMove, isWildPokemon);
        }
    }
    clear();
}

/**
Performs the player's desired attack.

Input:  "wm" is the world map for access to csv data.
        "enemy" is the pokemon the user is fighting.
        "ally" is the user's pokemon.
        "trainerMove" is the desired trainer's move.
        "isWildPokemon" signals if it's a wild pokemon.
*/
void Input::trainerAttackUI(WorldMap &wm, int &ally, Pokemon &enemy, int trainerMove, bool isWildPokemon) {
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalDamage = calculateHealthDamageFromMove(wm, enemy.pokemonMoves[trainerMove], wm.pc->playersPokemon[ally], enemy);
    wm.pc->playersPokemon[ally].currentHp = wm.pc->playersPokemon[ally].currentHp - totalDamage;

    int totalScreenWidth = 78;

    std::string pokemonAttackMessage;
    if (!isWildPokemon) {
        pokemonAttackMessage = "The trainer's pokemon " + enemy.name + " attacked " + wm.pc->playersPokemon[ally].name + " with " + enemy.pokemonMoves[trainerMove].identifier;
    } else {
        pokemonAttackMessage = "The wild pokemon " + enemy.name + " attacked " + wm.pc->playersPokemon[ally].name + " with " + enemy.pokemonMoves[trainerMove].identifier;
    }
    pokemonAttackMessage = print_center_helper(totalScreenWidth, pokemonAttackMessage);
    mvaddstr(1, 1, pokemonAttackMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    std::string moveInfo = "*It did " + std::to_string(totalDamage) + " damage*";
    moveInfo = print_center_helper(totalScreenWidth, moveInfo);
    mvaddstr(10, 1, moveInfo.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }
    refresh();
}

/**
Performs the trainer's desired attack.

Input:  "wm" is the world map for access to csv data.
        "enemy" is the pokemon the user is fighting.
        "ally" is the user's pokemon.
        "playersPokemonMove" is the user's chosen move for their pokemon.
*/
void Input::playerAttackUI(WorldMap &wm, int &ally, Pokemon &enemy, Moves playersPokemonMove) {
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalDamage = calculateHealthDamageFromMove(wm, playersPokemonMove, enemy, wm.pc->playersPokemon[ally]);
    enemy.currentHp = enemy.currentHp - totalDamage;

    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    // === SHOW PLAYER THE DAMAGE DONE! ===
    int totalScreenWidth = 78;
    std::string pokemonAttackMessage = "Your pokemon " + wm.pc->playersPokemon[ally].name + " attacked " + enemy.name + " with " + playersPokemonMove.identifier;
    pokemonAttackMessage = print_center_helper(totalScreenWidth, pokemonAttackMessage);
    mvaddstr(1, 1, pokemonAttackMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    std::string moveInfo = "*It did " + std::to_string(totalDamage) + " damage*";
    moveInfo = print_center_helper(totalScreenWidth, moveInfo);
    mvaddstr(10, 1, moveInfo.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }
    refresh();
}

/**
Upon battle start, checks if it should be the player's move, or the trainers move.

Input:  "wm" is the world map for access to csv data.
        "trainerPokemon" is the pokemon the user is fighting.
        "playerPokemon" is the user's pokemon.
        "trainerPokemonMove", and"playerPokemonMoves" are the trainer and player's pokemon move.
*/
bool Input::isPlayerTurnOnStart(WorldMap &wm, Moves &trainerPokemonMove, Moves &playerPokemonMoves, Pokemon &trainerPokemon, int &playerPokemon) {
    // based off of move priority
    if (trainerPokemonMove.priority > playerPokemonMoves.priority) {
        return false;
    } else if (trainerPokemonMove.priority < playerPokemonMoves.priority) {
        return true;
    } else { // they have the same priority
        // based off of speed
        if (trainerPokemon.speed > wm.pc->playersPokemon[playerPokemon].speed) {
            return false;
        } else if (trainerPokemon.speed < wm.pc->playersPokemon[playerPokemon].speed) {
            return true;
        } else {
            return (((int)(rand() % 2)) > 0);
        }
    }
}

/**
Calculates the damage an attacking pokemon does to a defending pokemon.

Input:  "wm" is the world map for access to csv data.
        "defender" and "attacker" for move calculation based on pokemon.
        "pokemonMove" is the move being used by the attacker.
*/
int Input::calculateHealthDamageFromMove(WorldMap &wm, Moves &pokemonMove, Pokemon &defender, Pokemon &attacker) {
    // random
    double randomPokemonStatCalculation = ((rand() % 16) + 85) / 100.0; // should give uniform dist of values 0.85 to 1
    
    // critical
    bool isCriticalHit = ((rand() % 256) < (attacker.baseSpeed / 2));
    double critical = 1;
    if (isCriticalHit) {
        critical = 1.5;
    }

    // STAB (same type attack bonus)
    double stab = 1;
    for (auto const &row : wm.pokemonTypesCsv.pokemonTypesCsvData) {
        if (attacker.id == row.pokemon_id) {
            int attackerTypeId = row.type_id;
            if (pokemonMove.type_id == attackerTypeId) { // does this solve the dual-type issue?
                stab = 1.5;
            }
        }
    }

    // Type (Note: I wasn't quite sure what to do for unkown/shadow, so they're hard-coded to be 1)
    double type = 1;
    Type moveType = Type::NORMAL;
    if (pokemonMove.type_id <= 18) {
        moveType = static_cast<Type>(pokemonMove.type_id);
    }

    int defender1 = -1;
    int defender2 = -1;
    for (auto const &row : wm.pokemonTypesCsv.pokemonTypesCsvData) {
        if (defender.id == row.pokemon_id) {
            if (defender1 == -1 && row.type_id <= 18) {
                defender1 = row.type_id;
            } else if (defender2 == -1 && row.type_id <= 18) {
                defender2 = row.type_id;
            }
        }
    }
    Type defenderType1 = static_cast<Type>(defender1);
    Type defenderType2 = static_cast<Type>(defender2);

    if (defender1 != -1) {
        type = getTypeMultiplier[(int)moveType][(int)defenderType1];
        if (defender2 != -1) {
            type *= getTypeMultiplier[(int)moveType][(int)defenderType2];
        }
    } // else type = 1

    // Our actual calculation, lol
    if (attacker.attack == INT_MAX || pokemonMove.power == 0 || pokemonMove.power == INT_MAX) {
        return 0;
    }
    if (defender.defense == INT_MAX || defender.defense == 0) {
        defender.defense = 1;
    }
    if (rand() % 100 <= pokemonMove.accuracy) {
        return (int)(((((((2 * attacker.level) / 5) + 2) * pokemonMove.power * ((double) attacker.attack / (double) defender.defense)) / 50) + 2) * critical * randomPokemonStatCalculation * stab * type);
    } else {
        return 0;
    }
}

/**
Opens the Bag UI for the player.

Input:  "wm" is the world map for access to csv data.
        "enemy" is the pokemon the user is fighting.
        "usedBagItem", "isWildPokemon", "didNotBackOutOfBagItem", and "failedWildPokemonCatch" all signal as specified.
*/
void Input::initiateBagUILoop(WorldMap &wm, Pokemon &enemy, bool &usedBagItem, bool isWildPokemon, bool &didNotBackOutOfBagItem, bool &failedWildPokemonCatch) {
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalScreenWidth = 78;
    std::string selectBagItem = "Select an item you wish to use in the fight";
    std::string potionChoice = "Option 1: potions, you currently have " + std::to_string(wm.pc->potionCount);
    std::string reviveChoice = "Option 2: revives, you currently have " + std::to_string(wm.pc->reviveCount);
    std::string pokeballChoice = "Option 3: pokeballs, you currently have " + std::to_string(wm.pc->pokeballCount);
    selectBagItem = print_center_helper(totalScreenWidth, selectBagItem);
    mvaddstr(1, 1, selectBagItem.c_str());
    potionChoice = print_center_helper(totalScreenWidth, potionChoice);
    mvaddstr(9, 1, potionChoice.c_str());
    reviveChoice = print_center_helper(totalScreenWidth, reviveChoice);
    mvaddstr(10, 1, reviveChoice.c_str());
    pokeballChoice = print_center_helper(totalScreenWidth, pokeballChoice);
    mvaddstr(11, 1, pokeballChoice.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press 1, 2 (for a dead pokemon), 3 (if it's a wild pokemon), or 4 to quit";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();
    
    int itemChoice = 0;
    bool isValidChoice = false;
    std::string applyBagItemMessage;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            if (wm.pc->potionCount > 0) { // use potion
                isValidChoice = true;
                itemChoice = 0;
                applyBagItemMessage = "Please select a pokemon you'd like to use a potion on";
                usedBagItem = true;
                bool hasHealablePokemon = false;
                for (const auto &row : wm.pc->playersPokemon) {
                    if (row.currentHp > 0) {
                        hasHealablePokemon = true;
                    }
                }
                if (!hasHealablePokemon) {
                    isValidChoice = false;
                    usedBagItem = false;
                }
            }
        } else if (input == '2') { // use revive
            if (wm.pc->reviveCount > 0) {
                bool hasDeadPokemon = false;
                for (const auto &row : wm.pc->playersPokemon) { // player must have a dead pokemon to fill this
                    if (row.currentHp <= 0) {
                        hasDeadPokemon = true;
                    }
                }
                if (hasDeadPokemon) {
                    isValidChoice = true;
                    itemChoice = 1;
                    applyBagItemMessage = "Please select a pokemon you'd like to use a revive on";
                    usedBagItem = true;
                }
            }
        } else if (input == '3') { // use pokeball
            if (isWildPokemon) {
                isValidChoice = true;
                itemChoice = 2;
                usedBagItem = true;
            }
        } else if (input == '4') { // quit this menu
            // go back to the fight menu
            usedBagItem = false;
            didNotBackOutOfBagItem = false;
            return;
        }
    }
    clear();

    if (itemChoice == 0 || itemChoice == 1) { // it's a player's pokemon decision
        draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);

        applyBagItemMessage = print_center_helper(totalScreenWidth, applyBagItemMessage);
        mvaddstr(1, 1, applyBagItemMessage.c_str());

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }

        int printRowTracker = 3;
        int k = 1;
        for (auto const &row : wm.pc->playersPokemon) {
            std::string pokemonOptionHeader = "Option " + std::to_string(k++) + ":";
            pokemonOptionHeader = print_center_helper(totalScreenWidth, pokemonOptionHeader);
            mvaddstr(printRowTracker++, 1, pokemonOptionHeader.c_str());
            
            int totalScreenWidth2 = 70;
            std::string pokemonHealthInfo = row.name + "with hp: " + std::to_string(row.currentHp) + "/" + std::to_string(row.hp);
            pokemonHealthInfo = print_center_helper(totalScreenWidth2, pokemonHealthInfo);
            mvaddstr(printRowTracker++, 5, pokemonHealthInfo.c_str());

            printRowTracker++;
        }

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(18, i, '-');
        }
        exitUiMessage = "Press 1-6 for a filled pokemon slot to apply the item to";
        exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(19, 1, exitUiMessage.c_str());
        refresh();

        isValidChoice = false;
        int pokemonChoice = -1;
        while (!isValidChoice) {
            int input = getch();
            if (input == '1') {
                if (wm.pc->playersPokemon.size() >= 1) {
                    isValidChoice = true;
                    pokemonChoice = 0;
                    if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                        isValidChoice = false;
                    }
                }
            } else if (input == '2') {
                if (wm.pc->playersPokemon.size() >= 2) {
                    isValidChoice = true;
                    pokemonChoice = 1;
                    if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                        isValidChoice = false;
                    }
                }
            } else if (input == '3') {
                if (wm.pc->playersPokemon.size() >= 3) {
                    isValidChoice = true;
                    pokemonChoice = 2;
                    if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                        isValidChoice = false;
                    }
                }
            } else if (input == '4') {
                if (wm.pc->playersPokemon.size() >= 4) {
                    isValidChoice = true;
                    pokemonChoice = 3;
                    if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                        isValidChoice = false;
                    }
                }
            } else if (input == '5') {
                if (wm.pc->playersPokemon.size() >= 5) {
                    isValidChoice = true;
                    pokemonChoice = 4;
                    if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                        isValidChoice = false;
                    }
                }
            } else if (input == '6') {
                if (wm.pc->playersPokemon.size() >= 6) {
                    isValidChoice = true;
                    pokemonChoice = 5;
                    if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                        isValidChoice = false;
                    }
                }
            }
        }

        if (itemChoice == 0) { // potion
            wm.pc->potionCount--;
            wm.pc->playersPokemon[pokemonChoice].currentHp += 20;
            if(wm.pc->playersPokemon[pokemonChoice].currentHp > wm.pc->playersPokemon[pokemonChoice].hp) {
                wm.pc->playersPokemon[pokemonChoice].currentHp = wm.pc->playersPokemon[pokemonChoice].hp;
            }
        } else { // revive
            wm.pc->reviveCount--;
            wm.pc->playersPokemon[pokemonChoice].currentHp = wm.pc->playersPokemon[pokemonChoice].hp / 2;
        }

        clear();
        draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
        std::string pokemonHealedMessage = wm.pc->playersPokemon[pokemonChoice].name + " has been healed to " 
                                    + std::to_string(wm.pc->playersPokemon[pokemonChoice].currentHp) + "/" + std::to_string(wm.pc->playersPokemon[pokemonChoice].hp);
        pokemonHealedMessage = print_center_helper(totalScreenWidth, pokemonHealedMessage);
        mvaddstr(1, 1, pokemonHealedMessage.c_str());
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(18, i, '-');
        }
        exitUiMessage = "Press escape to continue";
        exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(19, 1, exitUiMessage.c_str());
        refresh();

        bool pressedEscape = false;
        while(!pressedEscape) {
            int input = getch();
            if(input == 27) {
                pressedEscape = true;
            }
        }
    } else { // they're trying to catch a wild pokemon
        wm.pc->pokeballCount--;
        draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
        std::string catchMessage;
        if (wm.pc->playersPokemon.size() < 6) { // catch succeeds
            catchMessage = "Success! You've caught a wild " + enemy.name;
            Pokemon caught = enemy;
            caught.currentHp = caught.hp;
            wm.pc->playersPokemon.push_back(caught);
            enemy.currentHp = 0;
            didNotBackOutOfBagItem = false; // need to break the outerLoop
        } else { // catch fails
            catchMessage = "Failure..." + enemy.name + " has gotten away";
            didNotBackOutOfBagItem = false;
            failedWildPokemonCatch = true;
        }
        catchMessage = print_center_helper(totalScreenWidth, catchMessage);
        mvaddstr(1, 1, catchMessage.c_str());
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(18, i, '-');
        }
        exitUiMessage = "Press escape to continue";
        exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(19, 1, exitUiMessage.c_str());
        refresh();
        bool pressedEscape = false;
        while(!pressedEscape) {
            int input = getch();
            if(input == 27) {
                pressedEscape = true;
            }
        }
    }
}

/**
Dictates whether the player has successfully fled from the wild pokemon.

Input:  "wm" is the world map for access to csv data.
        "enemy" is the pokemon the user is fighting.
        "ally" is the user's pokemon.
        "attempsToFleeCount" keeps track.
*/
bool Input::calculateChanceToFlee(WorldMap &wm, Pokemon &enemy, int &ally, int attempsToFleeCount) {
    int wildPokemonSpeedVar = (enemy.speed / 4) % 256;
    if (wildPokemonSpeedVar <= 0) {
        wildPokemonSpeedVar = 1;
    }

    double oddsOfEscaping = (wm.pc->playersPokemon[ally].speed * 32.0) / wildPokemonSpeedVar + 30 * attempsToFleeCount;

    int roll = rand() % 256;
    return roll < oddsOfEscaping;
}

/**
UI for when the player opens their bag on the map.

Input:  "wm" is the world map for access to csv data.
*/
void Input::applyBagToolsInMapUI(WorldMap &wm) {
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalScreenWidth = 78;

    std::string selectBagItem = "Select an item you wish to use";
    std::string potionChoice = "Option 1: potions, you currently have " + std::to_string(wm.pc->potionCount);
    std::string reviveChoice = "Option 2: revives, you currently have " + std::to_string(wm.pc->reviveCount);
    selectBagItem = print_center_helper(totalScreenWidth, selectBagItem);
    mvaddstr(1, 1, selectBagItem.c_str());
    potionChoice = print_center_helper(totalScreenWidth, potionChoice);
    mvaddstr(9, 1, potionChoice.c_str());
    reviveChoice = print_center_helper(totalScreenWidth, reviveChoice);
    mvaddstr(10, 1, reviveChoice.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press 1, 2 (for a dead pokemon), or 3 to quit!";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    int itemChoice = 0;
    bool isValidChoice = false;
    std::string applyBagItemMessage;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            if (wm.pc->potionCount > 0) { // use potion
                isValidChoice = true;
                itemChoice = 0;
                bool hasHealablePokemon = false;
                for (const auto &row : wm.pc->playersPokemon) {
                    if (row.currentHp > 0) {
                        hasHealablePokemon = true;
                    }
                }
                if (!hasHealablePokemon) {
                    isValidChoice = false;
                }
                applyBagItemMessage = "Please select a pokemon you'd like to use a potion on";
            }
        } else if (input == '2') { // use revive
            if (wm.pc->reviveCount > 0) {
                bool hasDeadPokemon = false;
                for (const auto &row : wm.pc->playersPokemon) { // player must have a dead pokemon to fill this
                    if (row.currentHp <= 0) {
                        hasDeadPokemon = true;
                    }
                }
                if (hasDeadPokemon) {
                    itemChoice = 1;
                    applyBagItemMessage = "Please select a pokemon you'd like to use a revive on";
                    isValidChoice = true;
                }
            }
        } else if (input == '3') { // quit back to map
            clear();
            return;
        }
    }
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    applyBagItemMessage = print_center_helper(totalScreenWidth, applyBagItemMessage);
    mvaddstr(1, 1, applyBagItemMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    int printRowTracker = 3;
    int k = 1;
    for (auto const &row : wm.pc->playersPokemon) {
        std::string pokemonOptionHeader = "Option " + std::to_string(k++) + ":";
        pokemonOptionHeader = print_center_helper(totalScreenWidth, pokemonOptionHeader);
        mvaddstr(printRowTracker++, 1, pokemonOptionHeader.c_str());
        
        int totalScreenWidth2 = 70;
        std::string pokemonHealthInfo = row.name + "with hp: " + std::to_string(row.currentHp) + "/" + std::to_string(row.hp);
        pokemonHealthInfo = print_center_helper(totalScreenWidth2, pokemonHealthInfo);
        mvaddstr(printRowTracker++, 5, pokemonHealthInfo.c_str());

        printRowTracker++;
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    exitUiMessage = "Press 1-6 for a filled pokemon slot to apply the item to";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    isValidChoice = false;
    int pokemonChoice = -1;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            if (wm.pc->playersPokemon.size() >= 1) {
                isValidChoice = true;
                pokemonChoice = 0;
                if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                    isValidChoice = false;
                }
                if (itemChoice == 1 && wm.pc->playersPokemon[pokemonChoice].currentHp > 0) {
                    isValidChoice = false;
                }
            }
        } else if (input == '2') {
            if (wm.pc->playersPokemon.size() >= 2) {
                isValidChoice = true;
                pokemonChoice = 1;
                if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                    isValidChoice = false;
                }
                if (itemChoice == 1 && wm.pc->playersPokemon[pokemonChoice].currentHp > 0) {
                    isValidChoice = false;
                }
            }
        } else if (input == '3') {
            if (wm.pc->playersPokemon.size() >= 3) {
                isValidChoice = true;
                pokemonChoice = 2;
                if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                    isValidChoice = false;
                }
                if (itemChoice == 1 && wm.pc->playersPokemon[pokemonChoice].currentHp > 0) {
                    isValidChoice = false;
                }
            }
        } else if (input == '4') {
            if (wm.pc->playersPokemon.size() >= 4) {
                isValidChoice = true;
                pokemonChoice = 3;
                if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                    isValidChoice = false;
                }
                if (itemChoice == 1 && wm.pc->playersPokemon[pokemonChoice].currentHp > 0) {
                    isValidChoice = false;
                }
            }
        } else if (input == '5') {
            if (wm.pc->playersPokemon.size() >= 5) {
                isValidChoice = true;
                pokemonChoice = 4;
                if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                    isValidChoice = false;
                }
                if (itemChoice == 1 && wm.pc->playersPokemon[pokemonChoice].currentHp > 0) {
                    isValidChoice = false;
                }
            }
        } else if (input == '6') {
            if (wm.pc->playersPokemon.size() >= 6) {
                isValidChoice = true;
                pokemonChoice = 5;
                if (itemChoice == 0 && wm.pc->playersPokemon[pokemonChoice].currentHp <= 0) {
                    isValidChoice = false;
                }
                if (itemChoice == 1 && wm.pc->playersPokemon[pokemonChoice].currentHp > 0) {
                    isValidChoice = false;
                }
            }
        }
    }

    if (itemChoice == 0) { // potion
        wm.pc->potionCount--;
        wm.pc->playersPokemon[pokemonChoice].currentHp += 20;
        if(wm.pc->playersPokemon[pokemonChoice].currentHp > wm.pc->playersPokemon[pokemonChoice].hp) {
            wm.pc->playersPokemon[pokemonChoice].currentHp = wm.pc->playersPokemon[pokemonChoice].hp;
        }
    } else { // revive
        wm.pc->reviveCount--;
        wm.pc->playersPokemon[pokemonChoice].currentHp = wm.pc->playersPokemon[pokemonChoice].hp / 2;
    }

    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    std::string pokemonHealedMessage = wm.pc->playersPokemon[pokemonChoice].name + " has been healed to " 
                                + std::to_string(wm.pc->playersPokemon[pokemonChoice].currentHp) + "/" + std::to_string(wm.pc->playersPokemon[pokemonChoice].hp);
    pokemonHealedMessage = print_center_helper(totalScreenWidth, pokemonHealedMessage);
    mvaddstr(1, 1, pokemonHealedMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    exitUiMessage = "Press escape to continue";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }

    refresh();
}

/**
Swap the players pokemon during a fight.

Input:  "wm" is the world map for access to csv data.
        "ally" is the user's pokemon.
*/
void Input::switchPlayerPokemon(WorldMap &wm, int &ally) {
    clear();
    draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);
    int totalScreenWidth = 78;
    std::string swapPokemonMessage = "Choose a pokemon to swap to";
    swapPokemonMessage = print_center_helper(totalScreenWidth, swapPokemonMessage);
    mvaddstr(1, 1, swapPokemonMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    int printCounter = 4;
    int k = 1;
    for (auto const &row : wm.pc->playersPokemon) {
        std::string playerPokemonInfo = "Option " + std::to_string(k) + ": " + row.name + " is level " + std::to_string(row.level) + " has " + std::to_string(row.currentHp) + "/" + std::to_string(row.hp) + " (hp) " 
                                        + std::to_string(row.attack) + " (atk) " + std::to_string(row.defense) + " (def) ";
        std::string playerPokemonInfo2 = std::to_string(row.speed) + " (sp) " + std::to_string(row.spAttack) + " (spAtk) " 
                                        + std::to_string(row.spDefense) + " (spDef) ";
        mvaddstr(printCounter++, 3, playerPokemonInfo.c_str());
        mvaddstr(printCounter++, 13, playerPokemonInfo2.c_str());
        k++;
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    std::string exitUiMessage = "Press 1-6 to select pokemon (>0 hp)";
    exitUiMessage = print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool isValidChoice = false;
    while (!isValidChoice) {
        int input = getch();
        if (input == '1') {
            if (wm.pc->playersPokemon.size() >= 1 && wm.pc->playersPokemon[0].currentHp > 0) { // Note: pokemon must have > 0 HP to actually fight, lol
                isValidChoice = true;
                ally = 0;
            }
        } else if (input == '2') {
            if (wm.pc->playersPokemon.size() >= 2 && wm.pc->playersPokemon[1].currentHp > 0) {
                isValidChoice = true;
                ally = 1;
            }
        } else if (input == '3') {
            if (wm.pc->playersPokemon.size() >= 3 && wm.pc->playersPokemon[2].currentHp > 0) {
                isValidChoice = true;
                ally = 2;
            }
        } else if (input == '4') {
            if (wm.pc->playersPokemon.size() >= 4 && wm.pc->playersPokemon[3].currentHp > 0) {
                isValidChoice = true;
                ally = 3;
            }
        } else if (input == '5') {
            if (wm.pc->playersPokemon.size() >= 5 && wm.pc->playersPokemon[4].currentHp > 0) {
                isValidChoice = true;
                ally = 4;
            }
        } else if (input == '6') {
            if (wm.pc->playersPokemon.size() >= 6 && wm.pc->playersPokemon[5].currentHp > 0) {
                isValidChoice = true;
                ally = 5;
            }
        }
    }

    clear();
}