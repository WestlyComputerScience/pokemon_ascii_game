#ifndef INPUT_H
#define INPUT_H

/**
It's the header for the input class.

Author: Westly Orr
Last Updated: 4/27/2026
*/

#include <string>

// ====== FORWARD DECLARATIONS ======
class Player;
class Map;
class WorldMap;
class Trainer;
class Pokemon;
class Moves;

class Input {
    public:
        // Constructor/Destructor
        Input();
        ~Input();

        // Input Handling
        int perform_action_on_input(WorldMap &wm, Player *pc, int *didMove);

        // Public UI
        void start_screen_and_let_player_choose_pokemon(WorldMap &wm);
        void simulate_trainer_battle(WorldMap &wm, Trainer &t);
        void draw_ui_box_for_animation(int top, int left, int bottom, int right);
        std::string &print_center_helper(int totalScreenWidth, std::string &message);

    private:
        // Input Handling
        int is_move_in_bounds(WorldMap &wm, Player *pc, int dx, int dy, bool *didTraverse);
        void endGame();

        // UI
        void print_pokicenter_interface(WorldMap &wm, char buildingType);
        void print_trainer_map_information(Map *m, Player *pc);
        void print_wild_pokimon_encounter_ui_and_spawn_pokemon(int pokemonLevel, WorldMap &wm);
        void default_box_animation();
        void start_pokemon_fight_cycle(WorldMap &wm, Trainer *t, Pokemon *wildPokemon);
        void pokemonFightRoundLoop(WorldMap &wm, Pokemon &enemy, int &ally, bool isWildPokemon, bool &didFlee, int &attempsToFleeCount, bool &failedWildPokemonCatch);
        bool isPlayerTurnOnStart(WorldMap &wm, Moves &trainerPokemonMove, Moves &playerPokemonMoves, Pokemon &trainerPokemon, int &playerPokemon);
        int calculateHealthDamageFromMove(WorldMap &wm, Moves &pokemonMove, Pokemon &defender, Pokemon &attacker);
        void trainerAttackUI(WorldMap &wm, int &ally, Pokemon &enemy, int trainerMove, bool isWildPokemon);
        void playerAttackUI(WorldMap &wm, int &ally, Pokemon &enemy, Moves playersPokemonMove);
        void pokemonFightEndUI(bool didWin, bool isWildPokemon, Pokemon *wildPokemon, bool didFlee, bool failedWildPokemonCatch);
        void initiateBagUILoop(WorldMap &wm, Pokemon &enemy, bool &usedBagItem, bool isWildPokemon, bool &didNotBackOutOfBagItem, bool &failedWildPokemonCatch);
        bool calculateChanceToFlee(WorldMap &wm, Pokemon &enemy, int &ally, int attempsToFleeCount);
        void applyBagToolsInMapUI(WorldMap &wm);
        void switchPlayerPokemon(WorldMap &wm, int &ally);
        void swap_players_pokemon(WorldMap &wm);
        void handle_reserve_swap(WorldMap &wm, bool isSwap, int swapIndex);
        void draw_pokemon_center_reserve_menu(WorldMap &wm, std::string &title, int scrollBottom);

        // Helpers
        char *get_trainer_name(char type);

};

/**
Used to help calculate type damage multiplers. On a side note, I've never played pokemon, so sorry for the mistakes!
*/
enum class Type {
    NORMAL = 0,
    FIGHTING,
    FLYING,
    POISON,
    GROUND,
    ROCK,
    BUG,
    GHOST,
    STEEL,
    FIRE,
    WATER,
    GRASS,
    ELECTRIC,
    PSYCHIC,
    ICE,
    DRAGON,
    DARK,
    FAIRY
};

constexpr int NUM_TYPES = 18;

extern double getTypeMultiplier[NUM_TYPES][NUM_TYPES];

#endif