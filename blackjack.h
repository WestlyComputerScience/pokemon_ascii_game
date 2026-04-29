/**
The header for my black jack cpp.

Author: Westly Orr
Last Updated: 4/27/2026
*/

#ifndef BLACK_JACK_H
#define BLACK_JACK_H

#include <vector>
#include "input.h"
#include "player.h"

class WorldMap;

/**
Enum of a deck of cards.
*/
enum class CardRank {
    TWO = 0,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
};

/**
Suit handles the suit types for a deck of cards.
*/
enum class Suit {
    HEARTS = 0,
    DIAMONDS,
    CLUBS,
    SPADES
};

/**
Stores a card's suit and rank.
*/
class Card {
    public:
        Suit suit;
        CardRank rank;
};

class BlackJack {
    private:
        std::vector<Card> playerCards;
        std::vector<Card> dealerCards;
        Input input;
        bool allPossibleCards[52];
        std::vector<bool> isAceForPlayerCards;
        std::vector<bool> isAceForDealerCards;
        Player &pc;
        WorldMap &wm;

    public:
        BlackJack(Player &pc, WorldMap &wm);
        ~BlackJack();

        // Logistics
        int get_card_by_value(CardRank rank);

        // Core Black Jack Logic
        void start_black_jack_game_loop();
        void draw_physical_card(std::vector<Card> &v, std::vector<bool> &isAce);

        // UI
        void UI_draw_card(CardRank rank, Suit suit, int lBound, int printRow, bool isHidden);
        void print_black_jack_intro_screen();
        void display_cards(std::vector<Card> &v, int start, int lBound, bool isHidden);
        void display_progress_meter(int rangeMeter);
        void start_player_black_jack_loop();
        void draw_player_rounds(int displayCardsMeter, int playerCardSumTotal, int k);
        void simulate_dealer_rounds(int k, int dealerCardSumTotal, int playerCardSumTotal, int displayCardsMeter);
        void draw_dealer_rounds(int displayCardsMeter, int playerCardSumTotal, int dealerCardSumTotal, int k);
        void draw_player_lost_screen(int dealerCardSumTotal, int playerCardSumTotal);
        void draw_player_won_screen(int dealerCardSumTotal, int playerCardSumTotal);
        void draw_player_tied_screen(int dealerCardSumTotal, int playerCardSumTotal);
        
        // Card Specifics UI (W redundancy)
        void draw_card_frame(int lBound, int printRow);
        void print_edges(char *num, int lBound, int printRow);
        void draw_card_2(int lBound, int printRow, Suit suit);
        void draw_card_3(int lBound, int printRow, Suit suit);
        void draw_card_4(int lBound, int printRow, Suit suit);
        void draw_card_5(int lBound, int printRow, Suit suit);
        void draw_card_6(int lBound, int printRow, Suit suit);
        void draw_card_7(int lBound, int printRow, Suit suit);
        void draw_card_8(int lBound, int printRow, Suit suit);
        void draw_card_9(int lBound, int printRow, Suit suit);
        void draw_card_10(int lBound, int printRow2, Suit suit);
        void draw_card_jack(int lBound, int printRow, Suit suit);
        void draw_card_queen(int lBound, int printRow, Suit suit);
        void draw_card_king(int lBound, int printRow, Suit suit);
        void print_hidden_card(int lBound, int printRow, Suit suit);
        void draw_card_ace(int lBound, int printRow, Suit suit);
        void print_heart(int lBound, int printRow);
        void print_diamond(int lBound, int printRow);
        void print_clubs(int lBound, int printRow);
        void print_spades(int lBound, int printRow);

        // Slot Machine UI
        void start_slot_machine_loop();
        void spin_the_slot_machine(char c1, char c2, char c3, bool isLeverLeft);

        // Slot Machine Logic
        void slot_machine_win_check(char c1, char c2, char c3);
        void slot_machine_win_check_and_display_output(char c1, char c2, char c3, bool &isATie);
};

#endif