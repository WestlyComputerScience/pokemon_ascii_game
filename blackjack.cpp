#include <ncurses.h>
#include <cstdio>
#include <cstring>
#include <string>
#include <unistd.h>
#include <vector>
#include "global_vars.h"
#include "blackjack.h"
#include "input.h"
#include "player.h"

/**
With regard to the input class (which also contains UI), I'd like this class to contain all the UI elements and game logic for black jack and the slot machine.

Author: Westly Orr
Last Updated: 4/26/2026
*/

// NOTE: worst case player can draw 9 cards. Thus, each card must be (81 - 2) / 9 = 8 floored. So 8 spaces for UI cards.
// Dealer and player starts with card both face up. Player draws card, both face up and dealer draws card face down. Player plays, then dealer can draw a card if below 16 or MUST STAY if 17+.

static int blackJackGameScreenSize = 24;

char listOfSlotMachineSymbols[] = {'$', '*', '#', '!'};
int slotMachineListLength = 4;

/**
Constructor for Black Jack.

Input:  "pc" for player resource access.
        "wm" for resource access.
*/
BlackJack::BlackJack(Player &pc, WorldMap &wm) : pc(pc), wm(wm) {
    Input input;
}

/**
Black Jack destructor.
*/
BlackJack::~BlackJack() = default;

/**
Distinguishes a card's face value in black jack given the enum CardRank.

Input:  "rank" is the enum to convert.
Return: the face value of the card.
*/
int BlackJack::get_card_by_value(CardRank rank) {
    switch (rank) {
        case CardRank::TWO:     return 2;
        case CardRank::THREE:   return 3;
        case CardRank::FOUR:    return 4;
        case CardRank::FIVE:    return 5;
        case CardRank::SIX:     return 6;
        case CardRank::SEVEN:   return 7;
        case CardRank::EIGHT:   return 8;
        case CardRank::NINE:    return 9;
        case CardRank::TEN:     return 10;
        case CardRank::JACK:    return 10;
        case CardRank::QUEEN:   return 10;
        case CardRank::KING:    return 10;
        case CardRank::ACE:     return 11; // this case handled elsewhere
    }
    return -1; // error if this occurs
}

/**
Draws the entire card.

Input:  "rank" is the rank of the card.
        "suit" is the card's suit.
        "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "isHidden" to handle if the card should show it's face.
*/
void BlackJack::UI_draw_card(CardRank rank, Suit suit, int lBound, int printRow, bool isHidden) {
    if (isHidden) {
        print_hidden_card(lBound, printRow, suit);
        return;
    }
    switch (rank) {
        case CardRank::TWO: draw_card_2(lBound, printRow, suit); break;
        case CardRank::THREE: draw_card_3(lBound, printRow, suit); break;
        case CardRank::FOUR: draw_card_4(lBound, printRow, suit); break;
        case CardRank::FIVE: draw_card_5(lBound, printRow, suit); break;
        case CardRank::SIX: draw_card_6(lBound, printRow, suit); break;
        case CardRank::SEVEN: draw_card_7(lBound, printRow, suit); break;
        case CardRank::EIGHT: draw_card_8(lBound, printRow, suit); break;
        case CardRank::NINE: draw_card_9(lBound, printRow, suit); break;
        case CardRank::TEN: draw_card_10(lBound, printRow, suit); break;
        case CardRank::JACK: draw_card_jack(lBound, printRow, suit); break;
        case CardRank::QUEEN: draw_card_queen(lBound, printRow, suit); break;
        case CardRank::KING: draw_card_king(lBound, printRow, suit); break;
        case CardRank::ACE: draw_card_ace(lBound, printRow, suit); break;
    }
}

/**
Draws the card's border frame.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
*/
void BlackJack::draw_card_frame(int lBound, int printRow) {
    int rBound = lBound + 14;
    for (int i = lBound; i <= rBound; i++) {
        if (i == lBound) {
            mvaddch(printRow, i, '+');
            mvaddch(printRow + 16, i, '+');
        } else if (i == rBound) {
            mvaddch(printRow, i, '+');
            mvaddch(printRow + 16, i, '+');
        } else {
            mvaddch(printRow, i, '-');
            mvaddch(printRow + 16, i, '-');
        }
    }

    for (int i = printRow + 1; i <= printRow + 15; i++) {
        mvaddch(i, lBound, '|');
        mvaddch(i, rBound, '|');
    }
}

/**
Draws the 2 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_2(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"2", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 6, printRow + 2);
        print_heart(lBound + 6, printRow + 15);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 6, printRow + 2);
        print_diamond(lBound + 6, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 6, printRow + 2);
        print_clubs(lBound + 6, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 6, printRow + 2);
        print_spades(lBound + 6, printRow + 14);
    }
}

/**
Draws the 3 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_3(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"3", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 6, printRow + 2);
        print_heart(lBound + 6, printRow + 8);
        print_heart(lBound + 6, printRow + 15);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 6, printRow + 2);
        print_diamond(lBound + 6, printRow + 8);
        print_diamond(lBound + 6, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 6, printRow + 2);
        print_clubs(lBound + 6, printRow + 8);
        print_clubs(lBound + 6, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 6, printRow + 2);
        print_spades(lBound + 6, printRow + 8);
        print_spades(lBound + 6, printRow + 14);
    }
}

/**
Draws the 4 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_4(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"4", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 3);
        print_diamond(lBound + 10, printRow + 3);
        print_diamond(lBound + 2, printRow + 13);
        print_diamond(lBound + 10, printRow + 13);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 2, printRow + 13);
        print_clubs(lBound + 10, printRow + 13);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 2, printRow + 13);
        print_spades(lBound + 10, printRow + 13);
    }
}

/**
Draws the 5 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_5(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"5", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 6, printRow + 8);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 3);
        print_diamond(lBound + 10, printRow + 3);
        print_diamond(lBound + 6, printRow + 8);
        print_diamond(lBound + 2, printRow + 13);
        print_diamond(lBound + 10, printRow + 13);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 6, printRow + 8);
        print_clubs(lBound + 2, printRow + 13);
        print_clubs(lBound + 10, printRow + 13);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 6, printRow + 8);
        print_spades(lBound + 2, printRow + 13);
        print_spades(lBound + 10, printRow + 13);
    }
}

/**
Draws the 6 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_6(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"6", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 2, printRow + 8);
        print_heart(lBound + 10, printRow + 8);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 3);
        print_diamond(lBound + 10, printRow + 3);
        print_diamond(lBound + 2, printRow + 8);
        print_diamond(lBound + 10, printRow + 8);
        print_diamond(lBound + 2, printRow + 13);
        print_diamond(lBound + 10, printRow + 13);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 2, printRow + 8);
        print_clubs(lBound + 10, printRow + 8);
        print_clubs(lBound + 2, printRow + 13);
        print_clubs(lBound + 10, printRow + 13);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 2, printRow + 8);
        print_spades(lBound + 10, printRow + 8);
        print_spades(lBound + 2, printRow + 13);
        print_spades(lBound + 10, printRow + 13);
    }
}

/**
Draws the 7 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_7(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"7", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 6, printRow + 6);
        print_heart(lBound + 2, printRow + 8);
        print_heart(lBound + 10, printRow + 8);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 3);
        print_diamond(lBound + 10, printRow + 3);
        print_diamond(lBound + 6, printRow + 6);
        print_diamond(lBound + 2, printRow + 8);
        print_diamond(lBound + 10, printRow + 8);
        print_diamond(lBound + 2, printRow + 13);
        print_diamond(lBound + 10, printRow + 13);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 6, printRow + 6);
        print_clubs(lBound + 2, printRow + 8);
        print_clubs(lBound + 10, printRow + 8);
        print_clubs(lBound + 2, printRow + 13);
        print_clubs(lBound + 10, printRow + 13);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 6, printRow + 6);
        print_spades(lBound + 2, printRow + 8);
        print_spades(lBound + 10, printRow + 8);
        print_spades(lBound + 2, printRow + 13);
        print_spades(lBound + 10, printRow + 13);
    }
}

/**
Draws the 8 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_8(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"8", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 6, printRow + 6);
        print_heart(lBound + 2, printRow + 8);
        print_heart(lBound + 10, printRow + 8);
        print_heart(lBound + 6, printRow + 12);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 3);
        print_diamond(lBound + 10, printRow + 3);
        print_diamond(lBound + 6, printRow + 6);
        print_diamond(lBound + 2, printRow + 8);
        print_diamond(lBound + 10, printRow + 8);
        print_diamond(lBound + 6, printRow + 11);
        print_diamond(lBound + 2, printRow + 13);
        print_diamond(lBound + 10, printRow + 13);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 6, printRow + 6);
        print_clubs(lBound + 2, printRow + 8);
        print_clubs(lBound + 10, printRow + 8);
        print_clubs(lBound + 6, printRow + 11);
        print_clubs(lBound + 2, printRow + 13);
        print_clubs(lBound + 10, printRow + 13);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 6, printRow + 6);
        print_spades(lBound + 2, printRow + 8);
        print_spades(lBound + 10, printRow + 8);
        print_spades(lBound + 6, printRow + 11);
        print_spades(lBound + 2, printRow + 13);
        print_spades(lBound + 10, printRow + 13);
    }
}

/**
Draws the 9 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_9(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"9", lBound, printRow);

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 2, printRow + 7);
        print_heart(lBound + 10, printRow + 7);
        print_heart(lBound + 6, printRow + 9);
        print_heart(lBound + 2, printRow + 10);
        print_heart(lBound + 10, printRow + 10);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 3);
        print_diamond(lBound + 10, printRow + 3);
        print_diamond(lBound + 2, printRow + 7);
        print_diamond(lBound + 10, printRow + 7);
        print_diamond(lBound + 6, printRow + 9);
        print_diamond(lBound + 2, printRow + 10);
        print_diamond(lBound + 10, printRow + 10);
        print_diamond(lBound + 2, printRow + 14);
        print_diamond(lBound + 10, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 2, printRow + 7);
        print_clubs(lBound + 10, printRow + 7);
        print_clubs(lBound + 6, printRow + 9);
        print_clubs(lBound + 2, printRow + 10);
        print_clubs(lBound + 10, printRow + 10);
        print_clubs(lBound + 2, printRow + 14);
        print_clubs(lBound + 10, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 2, printRow + 7);
        print_spades(lBound + 10, printRow + 7);
        print_spades(lBound + 6, printRow + 9);
        print_spades(lBound + 2, printRow + 10);
        print_spades(lBound + 10, printRow + 10);
        print_spades(lBound + 2, printRow + 14);
        print_spades(lBound + 10, printRow + 14);
    }
}

/**
Draws the 10 card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_10(int lBound, int printRow2, Suit suit) {
    draw_card_frame(lBound, printRow2);
    print_edges((char *)"10", lBound, printRow2);

    int printRow = printRow2;

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 2, printRow + 3);
        print_heart(lBound + 10, printRow + 3);
        print_heart(lBound + 2, printRow + 7);
        print_heart(lBound + 10, printRow + 7);
        print_heart(lBound + 6, printRow + 5);
        print_heart(lBound + 6, printRow + 12);
        print_heart(lBound + 2, printRow + 10);
        print_heart(lBound + 10, printRow + 10);
        print_heart(lBound + 2, printRow + 14);
        print_heart(lBound + 10, printRow + 14);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 2, printRow + 2);
        print_diamond(lBound + 10, printRow + 2);
        print_diamond(lBound + 2, printRow + 6);
        print_diamond(lBound + 10, printRow + 6);
        print_diamond(lBound + 6, printRow + 4);
        print_diamond(lBound + 6, printRow + 11);
        print_diamond(lBound + 2, printRow + 9);
        print_diamond(lBound + 10, printRow + 9);
        print_diamond(lBound + 2, printRow + 13);
        print_diamond(lBound + 10, printRow + 13);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 2, printRow + 3);
        print_clubs(lBound + 10, printRow + 3);
        print_clubs(lBound + 2, printRow + 7);
        print_clubs(lBound + 10, printRow + 7);
        print_clubs(lBound + 6, printRow + 5);
        print_clubs(lBound + 6, printRow + 12);
        print_clubs(lBound + 2, printRow + 10);
        print_clubs(lBound + 10, printRow + 10);
        print_clubs(lBound + 2, printRow + 14);
        print_clubs(lBound + 10, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 2, printRow + 3);
        print_spades(lBound + 10, printRow + 3);
        print_spades(lBound + 2, printRow + 7);
        print_spades(lBound + 10, printRow + 7);
        print_spades(lBound + 6, printRow + 5);
        print_spades(lBound + 6, printRow + 12);
        print_spades(lBound + 2, printRow + 10);
        print_spades(lBound + 10, printRow + 10);
        print_spades(lBound + 2, printRow + 14);
        print_spades(lBound + 10, printRow + 14);
    }
}

/**
Draws the jack card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_jack(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"J", lBound, printRow);

    mvaddstr(printRow + 5, lBound + 6,  "/\\");
    mvaddstr(printRow + 6, lBound + 5, "/  \\");
    mvaddstr(printRow + 7, lBound + 4, "| -- |");
    mvaddstr(printRow + 8, lBound + 4, "| () |");
    mvaddstr(printRow + 9, lBound + 5, "\\__/"); 
    mvaddstr(printRow + 10, lBound + 6,   "||"); 
    mvaddstr(printRow + 11, lBound + 5,  "/||\\");

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 6, printRow + 2);
        print_heart(lBound + 6, printRow + 15);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 6, printRow + 2);
        print_diamond(lBound + 6, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 6, printRow + 2);
        print_clubs(lBound + 6, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 6, printRow + 2);
        print_spades(lBound + 6, printRow + 14);
    }
}

/**
Draws the queen card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_queen(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"Q", lBound, printRow);

    mvaddstr(printRow + 5, lBound + 5,  "/\\  /\\");
    mvaddstr(printRow + 6, lBound + 4, "/  \\/  \\");
    mvaddstr(printRow + 7, lBound + 4, "|  --  |");
    mvaddstr(printRow + 8, lBound + 4, "|  ()  |");
    mvaddstr(printRow + 9, lBound + 5, "\\____/"); 
    mvaddstr(printRow + 10, lBound + 6,   "/||\\"); 
    mvaddstr(printRow + 11, lBound + 7,  "||");

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 6, printRow + 2);
        print_heart(lBound + 6, printRow + 15);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 6, printRow + 2);
        print_diamond(lBound + 6, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 6, printRow + 2);
        print_clubs(lBound + 6, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 6, printRow + 2);
        print_spades(lBound + 6, printRow + 14);
    }
}

/**
Draws the king card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_king(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"K", lBound, printRow);

    mvaddstr(printRow + 5, lBound + 5,  "/\\_/\\");
    mvaddstr(printRow + 6, lBound + 4, "/  ^  \\");
    mvaddstr(printRow + 7, lBound + 4, "|  --  |");
    mvaddstr(printRow + 8, lBound + 4, "| (==) |");
    mvaddstr(printRow + 9, lBound + 5, "\\____/"); 
    mvaddstr(printRow + 10, lBound + 6,   "/||\\"); 
    mvaddstr(printRow + 11, lBound + 7,  "||");

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 6, printRow + 2);
        print_heart(lBound + 6, printRow + 15);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 6, printRow + 2);
        print_diamond(lBound + 6, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 6, printRow + 2);
        print_clubs(lBound + 6, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 6, printRow + 2);
        print_spades(lBound + 6, printRow + 14);
    }
}

/**
Draws the ace card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::draw_card_ace(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);
    print_edges((char *)"A", lBound, printRow);

    mvaddstr(printRow + 7,  lBound + 6,   "//\\\\");
    mvaddstr(printRow + 8,  lBound + 5,  "//  \\\\");
    mvaddstr(printRow + 9,  lBound + 4, "//----\\\\");
    mvaddstr(printRow + 10, lBound + 3, "//      \\\\");
    mvaddstr(printRow + 11, lBound + 3, "||      ||");

    if (suit == Suit::HEARTS) {
        print_heart(lBound + 6, printRow + 2);
        print_heart(lBound + 6, printRow + 15);
    } else if (suit == Suit::DIAMONDS) {
        print_diamond(lBound + 6, printRow + 2);
        print_diamond(lBound + 6, printRow + 14);
    } else if (suit == Suit::CLUBS) {
        print_clubs(lBound + 6, printRow + 2);
        print_clubs(lBound + 6, printRow + 14);
    } else if (suit == Suit::SPADES) {
        print_spades(lBound + 6, printRow + 2);
        print_spades(lBound + 6, printRow + 14);
    }
}

/**
Prints a card's number/letter edges.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "num" is the card's symbol.
*/
void BlackJack::print_edges(char *num, int lBound, int printRow) {
    mvaddstr(printRow + 1, lBound + 1, num);
    mvaddstr(printRow + 15, lBound + 1, num);
    if (strlen(num) > 1) {
        mvaddstr(printRow + 1, lBound + 12, num);
        mvaddstr(printRow + 15, lBound + 12, num);
    } else {
        mvaddstr(printRow + 1, lBound + 13, num);
        mvaddstr(printRow + 15, lBound + 13, num);
    }
}

/**
Draws hearts on the card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
*/
void BlackJack::print_heart(int lBound, int printRow) {
    mvaddch(printRow - 1,       lBound,         '/');
    mvaddch(printRow - 1,       lBound + 1,     'v');
    mvaddch(printRow - 1,       lBound + 2,     '\\');
    mvaddch(printRow,   lBound,         '\\');
    mvaddch(printRow,   lBound + 1,     '_');
    mvaddch(printRow,   lBound + 2,     '/');
}

/**
Draws diamonds on the card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
*/
void BlackJack::print_diamond(int lBound, int printRow) {
    mvaddch(printRow - 1,       lBound + 1,     '^');
    mvaddch(printRow,   lBound,         '/');
    mvaddch(printRow,   lBound + 2,     '\\');
    mvaddch(printRow + 1,   lBound,         '\\');
    mvaddch(printRow + 1,   lBound + 2,     '/');
    mvaddch(printRow + 1,   lBound + 1,     '_');
}

/**
Draws clubs on the card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
*/
void BlackJack::print_clubs(int lBound, int printRow) {
    mvaddch(printRow - 1,       lBound + 1,     'o');
    mvaddch(printRow,   lBound,         'o');
    mvaddch(printRow,   lBound + 1,     'o');
    mvaddch(printRow,   lBound + 2,     'o');
    mvaddch(printRow + 1,   lBound + 1,     '|');
}

/**
Draws spades on the card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
*/
void BlackJack::print_spades(int lBound, int printRow) {
    mvaddch(printRow - 1,       lBound + 1,     '^');
    mvaddch(printRow,   lBound,         '^');
    mvaddch(printRow,   lBound + 1,     '^');
    mvaddch(printRow,   lBound + 2,     '^');
    mvaddch(printRow + 1,   lBound + 1,     '|');
}

/**
Prints the hidden card.

Input:  "lBound" is the mvaddstr() to help draw borders in the right place.
        "printRow" also helps border drawing.
        "suit" is the card's suit.
*/
void BlackJack::print_hidden_card(int lBound, int printRow, Suit suit) {
    draw_card_frame(lBound, printRow);

    int k = printRow + 1;
    while (k <= printRow + 15) {
        for (int i = lBound + 1; i < lBound + 14; i++) {
            if (k % 2 == 0) {
                if (i % 2 == 0) {
                    mvaddch(k, i, ':');
                }
            } else {
                if (i % 2 != 0) {
                    mvaddch(k, i, ':');
                }
            }
        }
        k++;
    }
}

/**
Handles the intro to black jack.
*/
void BlackJack::print_black_jack_intro_screen() {
    // start_slot_machine_loop();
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
        input.draw_ui_box_for_animation(top, left, bottom, right);
        refresh();
        usleep(10000);
    }
    clear();
    input.draw_ui_box_for_animation(0, 0, HEIGHT - 1, WIDTH - 1);

    int totalScreenWidth = 78; // for this use-case

    std::string introMessage = "It appears you've entered a dark room";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }

    clear();
    input.draw_ui_box_for_animation(top, left, bottom, right);
    introMessage = "But the lights turn on...";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    std::string dealerIntroMessage = "Do you want to play a game?";
    dealerIntroMessage = input.print_center_helper(totalScreenWidth, dealerIntroMessage);
    mvaddstr(10, 1, dealerIntroMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    exitUiMessage = "Press y (yes) or n (no) to continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 'y') {
            pressedEscape = true;
        } else if (input == 'n') {
            pressedEscape = true;
            return; // player doesn't want to play :(
        }
    }

    clear();
    input.draw_ui_box_for_animation(top, left, bottom, right);
    introMessage = "In the dealers hands, a deck of cards";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    std::string dealerRuleIntro = "The games black jack, but here's the catch. The currency...it's your pokemon.";
    dealerRuleIntro = input.print_center_helper(totalScreenWidth, dealerRuleIntro);
    mvaddstr(3, 1, dealerRuleIntro.c_str());

    std::string luckQuestion = "Is luck on your side?";
    luckQuestion = input.print_center_helper(totalScreenWidth, luckQuestion);
    mvaddstr(10, 1, luckQuestion.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    exitUiMessage = "Press y (yes) or n (no) to continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 'y') {
            pressedEscape = true;
        } else if (input == 'n') {
            pressedEscape = true;
            return; // player doesn't want to play :(
        }
    }

    clear();
    input.draw_ui_box_for_animation(top, left, bottom, right);
    introMessage = "Would you like an explanation of Black Jack?";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    exitUiMessage = "Press y (yes) or n (no) to continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    pressedEscape = false;
    bool wouldLikeADescription = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 'y') {
            pressedEscape = true;
            wouldLikeADescription = true;
        } else if (input == 'n') {
            pressedEscape = true;
        }
    }

    if (wouldLikeADescription) {
        clear();
        input.draw_ui_box_for_animation(top, left, bottom, right);
        introMessage = "Black Jack description";
        introMessage = input.print_center_helper(totalScreenWidth, introMessage);
        mvaddstr(1, 1, introMessage.c_str());

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }

        std::string ruleHeader = "Here's the rules:";
        mvaddstr(3, 1, ruleHeader.c_str());
        std::string ruleOne = "1.) The goal is to have a hand value closer to 21 than the dealer without";
        std::string ruleOneOne = "    going over 21";
        mvaddstr(4, 1, ruleOne.c_str());
        mvaddstr(5, 1, ruleOneOne.c_str());
        std::string ruleTwo = "2.) Number cards (2-10) are worth their face value";
        mvaddstr(6, 1, ruleTwo.c_str());
        std::string ruleThree = "3.) Face cards (Jack, Queen, King) are worth 10 points each";
        mvaddstr(7, 1, ruleThree.c_str());
        std::string ruleFour = "4.) Aces are worth either 1 or 11, whichever benefits the hand without busting";
        mvaddstr(8, 1, ruleFour.c_str());
        std::string ruleFive = "5.) Both player and dealer are initially dealt two cards; the player's cards";
        std::string ruleFiveFive = "    are fully visible, while the dealer shows one card and hides the other";
        mvaddstr(9, 1, ruleFive.c_str());
        mvaddstr(10, 1, ruleFiveFive.c_str());
        std::string ruleSix = "6.) The player takes actions first and may repeatedly choose to Hit";
        std::string ruleSixSix = "(draw a card) or Stand (end their turn)";
        mvaddstr(11, 1, ruleSix.c_str());
        mvaddstr(12, 1, ruleSixSix.c_str());
        std::string ruleSeven = "7.) If the player's hand exceeds 21 at any time, they bust and lose the round";
        mvaddstr(13, 1, ruleSeven.c_str());
        std::string ruleEight = "8.) After the player stands, the dealer reveals their hidden card and must";
        std::string ruleEightEight = "hit until their hand total is 17 or higher";
        mvaddstr(14, 1, ruleEight.c_str());
        mvaddstr(15, 1, ruleEightEight.c_str());
        std::string ruleNine = "9.) If the dealer busts (goes over 21), the player wins automatically";
        mvaddstr(16, 1, ruleNine.c_str());
        std::string ruleTen = "10.) If neither busts, the hand closest to 21 wins; equal totals result in tie";
        mvaddstr(17, 1, ruleTen.c_str());

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(18, i, '-');
        }

        exitUiMessage = "Press escape to continue";
        exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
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

    clear();
    input.draw_ui_box_for_animation(top, left, bottom, right);
    introMessage = "The dealer smiles";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    std::string playAGameMessage = "Good, but may I remind you...losing all your pokemon results in game over.";
    playAGameMessage = input.print_center_helper(totalScreenWidth, playAGameMessage);
    mvaddstr(9, 1, playAGameMessage.c_str());

    std::string aRewardQuestionMessage = "However, gambling your last pokemon brings the chance of untold fortune.";
    aRewardQuestionMessage = input.print_center_helper(totalScreenWidth, aRewardQuestionMessage);
    mvaddstr(11, 1, aRewardQuestionMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }

    exitUiMessage = "Press escape to continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }

    clear();
    input.draw_ui_box_for_animation(top, left, bottom, right);
    introMessage = "Choose one of your pokemon...as a fee";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    int printRow = 0;
    for (int i = 0; i < (int) wm.pc->playersPokemon.size(); i++) {
        std::string playerPokemonDisplay = "Option " + std::to_string(printRow + 1) + ": " + wm.pc->playersPokemon[i].name + " with level " + std::to_string(wm.pc->playersPokemon[i].level);
        playerPokemonDisplay = input.print_center_helper(totalScreenWidth, playerPokemonDisplay);
        mvaddstr(3 + printRow, 1, playerPokemonDisplay.c_str());
        printRow++;
    }

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(18, i, '-');
    }
    exitUiMessage = "Press 1-6 to give a pokemon and continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(19, 1, exitUiMessage.c_str());
    refresh();

    pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == '1' && wm.pc->playersPokemon.size() >= 1) {
            pressedEscape = true;
            wm.pc->playersPokemon.erase(wm.pc->playersPokemon.begin());
        } else if (input == '2' && wm.pc->playersPokemon.size() >= 2) {
            pressedEscape = true;
            wm.pc->playersPokemon.erase(wm.pc->playersPokemon.begin() + 1);
        } else if (input == '3' && wm.pc->playersPokemon.size() >= 3) {
            pressedEscape = true;
            wm.pc->playersPokemon.erase(wm.pc->playersPokemon.begin() + 2);
        } else if (input == '4' && wm.pc->playersPokemon.size() >= 4) {
            pressedEscape = true;
            wm.pc->playersPokemon.erase(wm.pc->playersPokemon.begin() + 3);
        } else if (input == '5' && wm.pc->playersPokemon.size() >= 5) {
            pressedEscape = true;
            wm.pc->playersPokemon.erase(wm.pc->playersPokemon.begin() + 4);
        } else if (input == '6' && wm.pc->playersPokemon.size() >= 6) {
            pressedEscape = true;
            wm.pc->playersPokemon.erase(wm.pc->playersPokemon.begin() + 5);
        }
    }
    start_black_jack_game_loop();
}

/**
Starts the black jack game loop.
*/
void BlackJack::start_black_jack_game_loop() {
    for (int i = 0; i < 52; i++) { // clear the deck
        allPossibleCards[i] = false;
    }
    playerCards.clear(); // clear dealer and player cards
    dealerCards.clear();
    isAceForDealerCards.clear();
    isAceForPlayerCards.clear();

    clear();
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    int totalScreenWidth = 78;
    std::string introMessage = "Black Jack Round 0 (Dealer Draw)";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    // draw 2 cards each
    draw_physical_card(dealerCards, isAceForDealerCards);
    draw_physical_card(dealerCards, isAceForDealerCards);
    draw_physical_card(playerCards, isAceForPlayerCards);
    draw_physical_card(playerCards, isAceForPlayerCards);

    introMessage = "Dealer's Cards";
    introMessage = input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(3, 1, introMessage.c_str());

    display_progress_meter(1);
    display_cards(dealerCards, 0, 3, true);

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }

    std::string exitUiMessage = "Press <,> to display cards, escape to continue";
    exitUiMessage = input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    int displayCardsMeter = 1;
    while (!pressedEscape) {
        int input = getch();
        if (input == 27) {
            pressedEscape = true;
        } else if (input == '<') {
            if (displayCardsMeter > 1) {
                displayCardsMeter--;
                clear();
                introMessage = "Black Jack Round 1";
                introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
                mvaddstr(1, 1, introMessage.c_str());

                for(int i = 1; i <= WIDTH - 2; i++) {
                    mvaddch(2, i, '-');
                }
                display_progress_meter(displayCardsMeter);
                display_cards(dealerCards, displayCardsMeter * 3 - 1, 3, true);
                for(int i = 1; i <= WIDTH - 2; i++) {
                    mvaddch(22, i, '-');
                }

                exitUiMessage = "Press <,> to display cards, escape to continue";
                exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
                mvaddstr(23, 1, exitUiMessage.c_str());
                refresh();
            }
        } else if (input == '>') {
            if (displayCardsMeter < 3 && (int) dealerCards.size() > displayCardsMeter * 3) {
                displayCardsMeter++;
                clear();
                introMessage = "Black Jack Round 1";
                introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
                mvaddstr(1, 1, introMessage.c_str());

                for(int i = 1; i <= WIDTH - 2; i++) {
                    mvaddch(2, i, '-');
                }
                display_progress_meter(displayCardsMeter);
                display_cards(dealerCards, displayCardsMeter * 3 - 1, 3, true);
                for(int i = 1; i <= WIDTH - 2; i++) {
                    mvaddch(22, i, '-');
                }

                exitUiMessage = "Press <,> to display cards, escape to continue";
                exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
                mvaddstr(23, 1, exitUiMessage.c_str());
                refresh();
            }
        }
    }

    start_player_black_jack_loop();
}

/**
Starts the player's turn in black jack.
*/
void BlackJack::start_player_black_jack_loop() {
    // get sum of the dealer cards
    int dealerCardSumTotal = 0;
    for (int i = 0; i < (int) dealerCards.size(); i++) {
        dealerCardSumTotal += get_card_by_value(dealerCards[i].rank);
    }

    if (dealerCardSumTotal > 21) {
        for (int i = 0; i < (int) isAceForDealerCards.size(); i++) {
            if (isAceForDealerCards[i]) {
                dealerCardSumTotal -= 10;
                break;
            }
        }
    }

    int playerCardSumTotal = 0;
    for (int i = 0; i < (int) playerCards.size(); i++) {
        playerCardSumTotal += get_card_by_value(playerCards[i].rank);
    } 

    if (playerCardSumTotal > 21) {
        for (int i = 0; i < (int) isAceForPlayerCards.size(); i++) {
            if (isAceForPlayerCards[i]) {
                playerCardSumTotal -= 10;
                break;
            }
        }
    }

    bool doesPlayerStand = false;
    int k = 1;
    int displayCardsMeter = 1;
    while (!doesPlayerStand && playerCardSumTotal <= 21) {
        draw_player_rounds(displayCardsMeter, playerCardSumTotal, k);
        bool successfulInput = false;
        while (!successfulInput) {
            int input = getch();
            if (input == 's') {
                successfulInput = true;
                doesPlayerStand = true;
            } else if (input == 'h') {
                successfulInput = true;
                draw_physical_card(playerCards, isAceForPlayerCards);
                playerCardSumTotal += get_card_by_value(playerCards[playerCards.size() - 1].rank);
                if (playerCardSumTotal > 21) {
                    for (int i = 0; i < (int) isAceForPlayerCards.size(); i++) {
                        if (isAceForPlayerCards[i]) {
                            playerCardSumTotal -= 10;
                            isAceForPlayerCards[i] = false;
                            if (playerCardSumTotal <= 21) break;
                        }
                    }
                }
            } else if (input == '<') {
                if (displayCardsMeter > 1) {
                    displayCardsMeter--;
                    draw_player_rounds(displayCardsMeter, playerCardSumTotal, k);
                }
            } else if (input == '>') {
                if (displayCardsMeter < 3 && (int) playerCards.size() > displayCardsMeter * 3) {
                    displayCardsMeter++;
                    draw_player_rounds(displayCardsMeter, playerCardSumTotal, k);
                }
            }
        }
        k++;
    }

    if (playerCardSumTotal > 21) {
        // player lost
        clear();
        int totalScreenWidth = 78;
        input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
        std::string introMessage = "Black Jack Round " + std::to_string(k) + " (Player Move)";
        introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
        mvaddstr(1, 1, introMessage.c_str());
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }
        std::string dealerCardSumMessage = "Dealer's Total (with unknown): " + std::to_string(get_card_by_value(dealerCards[0].rank));
        mvaddstr(3, 46, dealerCardSumMessage.c_str());
        display_progress_meter(displayCardsMeter);
        std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
        mvaddstr(4, 65, playerCardSumMessage.c_str());
        int startDisplayCardsIndex = (displayCardsMeter - 1) * 3;
        if (startDisplayCardsIndex >= (int) playerCards.size()) {
            startDisplayCardsIndex = std::max(0, (int) playerCards.size() - 3);
        }
        display_cards(playerCards, startDisplayCardsIndex, 3, false);
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(22, i, '-');
        }
        std::string exitUiMessage = "Press escape to continue";
        exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(23, 1, exitUiMessage.c_str());
        refresh();
        bool pressedEscape = false;
        while(!pressedEscape) {
            int input = getch();
            if(input == 27) {
                pressedEscape = true;
            }
        }
        draw_player_lost_screen(dealerCardSumTotal, playerCardSumTotal);
    } else if (playerCardSumTotal <= 21) {
        // dealer simulated turns
        simulate_dealer_rounds(k, dealerCardSumTotal, playerCardSumTotal, 1);
    }
}

/**
Starts the dealer's turn in black jack.

Input:  "k" is used to display black jack rounds.
        "dealerCardSumTotal" is the sum of the dealer's cards.
        "playerCardSumTotal" is the sum of the player's cards.
        "displayCardsMeter" is used to display the sliding bar.
*/
void BlackJack::simulate_dealer_rounds(int k, int dealerCardSumTotal, int playerCardSumTotal, int displayCardsMeter) {
    int totalScreenWidth = 78;
    clear();
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "The Dealer reveals his hand";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    std::string dealerCardSumMessage = "Dealer's Total: " + std::to_string(dealerCardSumTotal);
    mvaddstr(3, 61, dealerCardSumMessage.c_str());
    std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
    mvaddstr(4, 65, playerCardSumMessage.c_str());
    int startDisplayCardsIndex = (displayCardsMeter - 1) * 3;
    if (startDisplayCardsIndex >= (int) dealerCards.size()) {
        startDisplayCardsIndex = std::max(0, (int) dealerCards.size() - 3);
    }
    display_progress_meter(displayCardsMeter);
    display_cards(dealerCards, startDisplayCardsIndex, 3, false);
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
    refresh();

    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }

    while (dealerCardSumTotal < 17) {
        draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);

        pressedEscape = false;
        while(!pressedEscape) {
            int input = getch();
            if(input == 27) {
                pressedEscape = true;
                draw_physical_card(dealerCards, isAceForDealerCards);
                dealerCardSumTotal += get_card_by_value(dealerCards[dealerCards.size() - 1].rank);
                if (dealerCardSumTotal > 21) {
                    for (int i = 0; i < (int) isAceForDealerCards.size(); i++) {
                        if (isAceForDealerCards[i]) {
                            dealerCardSumTotal -= 10;
                            isAceForDealerCards[i] = false;
                            break;
                        }
                    }
                }
                draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);
            } else if (input == '<') {
                if (displayCardsMeter > 1) {
                    displayCardsMeter--;
                    draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);
                }
            } else if (input == '>') {
                if (displayCardsMeter < 3 && (int) dealerCards.size() > displayCardsMeter * 3) {
                    displayCardsMeter++;
                    draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);
                }
            }
        }
        k++;
    }

    draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);
    pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        } else if (input == '<') {
            if (displayCardsMeter > 1) {
                displayCardsMeter--;
                draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);
            }
        } else if (input == '>') {
            if (displayCardsMeter < 3 && (int) dealerCards.size() > displayCardsMeter * 3) {
                displayCardsMeter++;
                draw_dealer_rounds(displayCardsMeter, playerCardSumTotal, dealerCardSumTotal, k);
            }
        }
    }

    if (dealerCardSumTotal > 21) {
        // dealer loses automatically, player wins
        draw_player_won_screen(dealerCardSumTotal, playerCardSumTotal);
    } else if (dealerCardSumTotal > playerCardSumTotal) {
        // dealer wins
        draw_player_lost_screen(dealerCardSumTotal, playerCardSumTotal);
    } else if (dealerCardSumTotal < playerCardSumTotal) {
        // player wins
        draw_player_won_screen(dealerCardSumTotal, playerCardSumTotal);
    } else {
        // they tied, another game, lol
        draw_player_tied_screen(dealerCardSumTotal, playerCardSumTotal);
        start_black_jack_game_loop();
    }
}

/**
Show the dealer's cards.

Input:  "k" is used to display black jack rounds.
        "dealerCardSumTotal" is the sum of the dealer's cards.
        "playerCardSumTotal" is the sum of the player's cards.
        "displayCardsMeter" is used to display the sliding bar.
*/
void BlackJack::draw_dealer_rounds(int displayCardsMeter, int playerCardSumTotal, int dealerCardSumTotal, int k) {
    clear();
    int totalScreenWidth = 78;
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "Black Jack Round " + std::to_string(k) + " (Dealer Move)";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    std::string dealerCardSumMessage = "Dealer's Total: " + std::to_string(dealerCardSumTotal);
    mvaddstr(3, 61, dealerCardSumMessage.c_str());
    display_progress_meter(displayCardsMeter);
    std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
    mvaddstr(4, 65, playerCardSumMessage.c_str());
    int startDisplayCardsIndex = (displayCardsMeter - 1) * 3;
    if (startDisplayCardsIndex >= (int) dealerCards.size()) {
        startDisplayCardsIndex = std::max(0, (int) dealerCards.size() - 3);
    }
    display_progress_meter(displayCardsMeter);
    display_cards(dealerCards, startDisplayCardsIndex, 3, false);
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press <,> to display cards, escape to continue";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
    refresh();
}

/**
Show the player's and partially hidden dealer's cards.

Input:  "k" is used to display black jack rounds.
        "playerCardSumTotal" is the sum of the player's cards.
        "displayCardsMeter" is used to display the sliding bar.
*/
void BlackJack::draw_player_rounds(int displayCardsMeter, int playerCardSumTotal, int k) {
    clear();
    int totalScreenWidth = 78;
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "Black Jack Round " + std::to_string(k) + " (Player Move)";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    std::string dealerCardSumMessage = "Dealer's Total (with unknown): " + std::to_string(get_card_by_value(dealerCards[0].rank));
    mvaddstr(3, 46, dealerCardSumMessage.c_str());
    display_progress_meter(displayCardsMeter);
    std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
    mvaddstr(4, 65, playerCardSumMessage.c_str());
    int startDisplayCardsIndex = (displayCardsMeter - 1) * 3;
    if (startDisplayCardsIndex >= (int) playerCards.size()) {
        startDisplayCardsIndex = std::max(0, (int) playerCards.size() - 3);
    }
    display_cards(playerCards, startDisplayCardsIndex, 3, false);
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press <,> to display cards, h to hit, s to stand and continue";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
    refresh();
}

/**
Draw a card for the dealer or player.

Input:  "v" is the dealer/player vector of cards drawn.
        "isAce" keeps track of aces.
*/
void BlackJack::draw_physical_card(std::vector<Card> &v, std::vector<bool> &isAce) {
    Card card;
    bool foundCard = false;
    while (!foundCard) { // Note: inifinite loop here possible, but game loop should prevent this (aka, we shouldn't be drawing all 52 cards, lol)
        int cardChance = rand() % 13;
        switch (cardChance) {
            case 0: card.rank = CardRank::TWO; break;
            case 1: card.rank = CardRank::THREE; break;
            case 2: card.rank = CardRank::FOUR; break;
            case 3: card.rank = CardRank::FIVE; break;
            case 4: card.rank = CardRank::SIX; break;
            case 5: card.rank = CardRank::SEVEN; break;
            case 6: card.rank = CardRank::EIGHT; break;
            case 7: card.rank = CardRank::NINE; break;
            case 8: card.rank = CardRank::TEN; break;
            case 9: card.rank = CardRank::JACK; break;
            case 10: card.rank = CardRank::QUEEN; break;
            case 11: card.rank = CardRank::KING; break;
            case 12: card.rank = CardRank::ACE; break;
        }
        int suitChance = rand() % 4;
        switch (suitChance) {
            case 0: card.suit = Suit::HEARTS; break;
            case 1: card.suit = Suit::DIAMONDS; break;
            case 2: card.suit = Suit::CLUBS; break;
            case 3: card.suit = Suit::SPADES; break;
        }
        if (!allPossibleCards[(int) card.rank * 4 +  (int) card.suit]) {
            allPossibleCards[(int) card.rank * 4 + (int) card.suit] = true; // mark it being drawn
            foundCard = true;
        }
    }
    if (card.rank == CardRank::ACE) {
        isAce.push_back(true);
    } else {
        isAce.push_back(false);
    }
    v.push_back(card);
}

/**
Display cards in sets of 3.

Input:  "v" is the player/dealer's vector of cards.
        "start" is the display offset.
        "lBound" is used to print based on the frame.
        "isHidden" to display if a card is hidden.
*/
void BlackJack::display_cards(std::vector<Card> &v, int start, int lBound, bool isHidden) {
    if (start >= (int) v.size()) return;
    UI_draw_card(v[start].rank, v[start].suit, lBound, 4, false);
    if (start + 1 < (int) v.size()) {
        UI_draw_card(v[1 + start].rank, v[1 + start].suit, lBound + 16, 4, isHidden);
    }
    if (start + 2 < (int) v.size()) {
        UI_draw_card(v[2 + start].rank, v[2 + start].suit, lBound + 32, 4, false);  
    }
}

/**
Displays the toggle bar for cycling through cards.

Input:  "rangeMeter" is the offset for the toggle bar.
*/
void BlackJack::display_progress_meter(int rangeMeter) {
    // max 7 cards!
    if (rangeMeter == 1) {
        mvaddstr(21, 20, "[ |-------- ]");
    } else if (rangeMeter == 2) {
        mvaddstr(21, 20, "[ ----|---- ]");
    } else if (rangeMeter == 3) {
        mvaddstr(21, 20, "[ --------| ]");
    }
}

/**
Draws the player losing frame.

Input:  "dealerCardSumTotal" is the sum of the dealer's cards.
        "playerCardSumTotal" is the sum of the player's cards.
*/
void BlackJack::draw_player_lost_screen(int dealerCardSumTotal, int playerCardSumTotal) {
    clear();
    int totalScreenWidth = 78;
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "The Dealer has bested you...";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    std::string dealerCardSumMessage = "Dealer's Total: " + std::to_string(dealerCardSumTotal);
    dealerCardSumMessage = this->input.print_center_helper(totalScreenWidth, dealerCardSumMessage);
    mvaddstr(3, 1, dealerCardSumMessage.c_str());
    std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
    playerCardSumMessage = this->input.print_center_helper(totalScreenWidth, playerCardSumMessage);
    mvaddstr(4, 1, playerCardSumMessage.c_str());

    std::string sadFace = ":(";
    sadFace = this->input.print_center_helper(totalScreenWidth, sadFace);
    mvaddstr(12, 1, sadFace.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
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
Draws the player winning frame, starts the slot machine.

Input:  "dealerCardSumTotal" is the sum of the dealer's cards.
        "playerCardSumTotal" is the sum of the player's cards.
*/
void BlackJack::draw_player_won_screen(int dealerCardSumTotal, int playerCardSumTotal) {
    clear();
    int totalScreenWidth = 78;
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "The Dealer has been defeated...";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    std::string dealerCardSumMessage = "Dealer's Total: " + std::to_string(dealerCardSumTotal);
    dealerCardSumMessage = this->input.print_center_helper(totalScreenWidth, dealerCardSumMessage);
    mvaddstr(3, 1, dealerCardSumMessage.c_str());
    std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
    playerCardSumMessage = this->input.print_center_helper(totalScreenWidth, playerCardSumMessage);
    mvaddstr(4, 1, playerCardSumMessage.c_str());

    std::string slotMachineMessage = "And since you've won, SLOT MACHINE TIME!!!";
    slotMachineMessage = this->input.print_center_helper(totalScreenWidth, slotMachineMessage);
    mvaddstr(12, 1, slotMachineMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
    refresh();
    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }
    start_slot_machine_loop();
}

/**
Draws the player tie frame.

Input:  "dealerCardSumTotal" is the sum of the dealer's cards.
        "playerCardSumTotal" is the sum of the player's cards.
*/
void BlackJack::draw_player_tied_screen(int dealerCardSumTotal, int playerCardSumTotal) {
    clear();
    int totalScreenWidth = 78;
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "You've tied with the Dealer";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    std::string dealerCardSumMessage = "Dealer's Total: " + std::to_string(dealerCardSumTotal);
    dealerCardSumMessage = this->input.print_center_helper(totalScreenWidth, dealerCardSumMessage);
    mvaddstr(3, 1, dealerCardSumMessage.c_str());
    std::string playerCardSumMessage = "Your total: " + std::to_string(playerCardSumTotal);
    playerCardSumMessage = this->input.print_center_helper(totalScreenWidth, playerCardSumMessage);
    mvaddstr(4, 1, playerCardSumMessage.c_str());

    std::string slotMachineMessage = "Only one way to settle this ... AGAIN!";
    slotMachineMessage = this->input.print_center_helper(totalScreenWidth, slotMachineMessage);
    mvaddstr(12, 1, slotMachineMessage.c_str());

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press escape to continue";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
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
Handles the slot machine part of the game (bonus addition, lol).
*/
void BlackJack::start_slot_machine_loop() {
    clear();
    int totalScreenWidth = 78;
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    std::string introMessage = "Welcome to the SLOT MACHINE";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }

    char c1 = listOfSlotMachineSymbols[(int) (rand() % slotMachineListLength)];
    char c2 = listOfSlotMachineSymbols[(int) (rand() % slotMachineListLength)];
    char c3 = listOfSlotMachineSymbols[(int) (rand() % slotMachineListLength)];
    spin_the_slot_machine(c1, c2, c3, true);

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }
    std::string exitUiMessage = "Press escape to spin";
    exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
    mvaddstr(23, 1, exitUiMessage.c_str());
    refresh();
    
    bool pressedEscape = false;
    while(!pressedEscape) {
        int input = getch();
        if(input == 27) {
            pressedEscape = true;
        }
    }

    for (int j = 0; j < 9; j++) {
        clear();
        input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
        introMessage = "The slot machine is spinning.";
        if (j % 3 == 1) {
            introMessage += ".";
        }
        if (j % 3 == 2) {
            introMessage += "..";
        }
        introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
        mvaddstr(1, 1, introMessage.c_str());
        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(2, i, '-');
        }

        c1 = listOfSlotMachineSymbols[(int) (rand() % slotMachineListLength)];
        c2 = listOfSlotMachineSymbols[(int) (rand() % slotMachineListLength)];
        c3 = listOfSlotMachineSymbols[(int) (rand() % slotMachineListLength)];
        spin_the_slot_machine(c1, c2, c3, false);

        for(int i = 1; i <= WIDTH - 2; i++) {
            mvaddch(22, i, '-');
        }
        refresh();
        usleep(1000000);
    }

    clear();
    input.draw_ui_box_for_animation(0, 0, blackJackGameScreenSize, WIDTH - 1);
    introMessage = "The slot machine has finished spinning";
    introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
    mvaddstr(1, 1, introMessage.c_str());
    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(2, i, '-');
    }
    bool isATie = false;
    spin_the_slot_machine(c1, c2, c3, true);
    // == Testing ==
    // c1 = '$';
    // c2 = '$';
    // c3 = '$';
    slot_machine_win_check_and_display_output(c1, c2, c3, isATie);

    for(int i = 1; i <= WIDTH - 2; i++) {
        mvaddch(22, i, '-');
    }

    if (isATie) {
        introMessage = "It's a double!";
        introMessage = this->input.print_center_helper(totalScreenWidth, introMessage);
        mvaddstr(1, 1, introMessage.c_str());
        exitUiMessage = "Press escape to spin again!";
        exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(23, 1, exitUiMessage.c_str());
        refresh();
        pressedEscape = false;
        while(!pressedEscape) {
            int input = getch();
            if(input == 27) {
                pressedEscape = true;
            }
        }
        start_slot_machine_loop(); // go again!
    } else {
        exitUiMessage = "Press escape to continue";
        exitUiMessage = this->input.print_center_helper(totalScreenWidth, exitUiMessage);
        mvaddstr(23, 1, exitUiMessage.c_str());
        refresh();
        pressedEscape = false;
        while(!pressedEscape) {
            int input = getch();
            if(input == 27) {
                pressedEscape = true;
            }
        }
    }
}

/**
Spins the slot machine with animation and logic.

Input:  "c1", "c2", "c3" are the chars the slot machine starts with.
        "isLeverLeft" used to help display the slot machine.
*/
void BlackJack::spin_the_slot_machine(char c1, char c2, char c3, bool isLeverLeft) {
    if (isLeverLeft) {
        mvaddstr(5, 27,  "++---------------------++"); // 25 wide (81 - 2 - 25) / 2 
        mvaddstr(6, 27,  "||---------------------||");
        mvaddstr(7, 27,  "||    +-----------+    ||");
        mvaddstr(8, 27,  "||    |-----------|    ||");
        std::string tmpMsg = "||    | " + std::string(1, c1) + " | " + std::string(1, c2) + " | " + std::string(1, c3) + " |    ||";
        mvaddstr(9, 27,  tmpMsg.c_str());
        mvaddstr(10, 27,  "||    +-----------+    ||");
        mvaddstr(11, 27,  "||        o            ||");
        mvaddstr(12, 27, "||         \\           ||");
        mvaddstr(13, 27, "||      ---------      ||");
        mvaddstr(14, 27, "+-----------------------+");
    } else {
        mvaddstr(5, 27,  "++---------------------++");
        mvaddstr(6, 27,  "||---------------------||");
        mvaddstr(7, 27,  "||    +-----------+    ||");
        mvaddstr(8, 27,  "||    |-----------|    ||");
        std::string tmpMsg = "||    | " + std::string(1, c1) + " | " + std::string(1, c2) + " | " + std::string(1, c3) + " |    ||";
        mvaddstr(9, 27,  tmpMsg.c_str());
        mvaddstr(10, 27,  "||    +-----------+    ||");
        mvaddstr(11, 27,  "||           o         ||");
        mvaddstr(12, 27, "||          /          ||");
        mvaddstr(13, 27, "||      ---------      ||");
        mvaddstr(14, 27, "+-----------------------+");

        //mvaddstr(7, 3,  "||    | X | X | X |    ||");
    }
}

/**
Handles slot machine logic and win, lose, and tie conditions.

Input:  "c1", "c2", "c3" are the chars the slot machine starts with.
        "isATie" handles if it's a tie case to speak to spin_the_slot_machine().
*/
void BlackJack::slot_machine_win_check_and_display_output(char c1, char c2, char c3, bool &isATie) {
    int totalScreenWidth = 78;
    // '$', '*', '#', '!'
    if (c1 == c2 && c2 == c3) {
        // we have a triple!
        if (c1 == '$') {
            // big win (pokemon, level 30+)
            std::string winMessageHeader;
            if (pc.playersPokemon.size() != 0) {
                winMessageHeader = "WINNER! You've won pokemon:";
                winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
                mvaddstr(15, 1, winMessageHeader.c_str());

                int numOfPokemonAdded = rand() % 4 + 1;
                int printRow = 16;
                for (int i = 0; i < numOfPokemonAdded; i++) {
                    Pokemon tmpPokemon(rand() % 70 + 30, wm);
                    this->pc.playersReservePokemon.push_back(tmpPokemon); // add pokemon to pokecenter!
                    std::string pokemonWonMessage = tmpPokemon.name + " with level " + std::to_string(tmpPokemon.level) + " has been added to your inventory";
                    pokemonWonMessage = this->input.print_center_helper(totalScreenWidth, pokemonWonMessage);
                    mvaddstr(printRow++, 1, pokemonWonMessage.c_str());
                }
            } else {
                winMessageHeader = "As promised, you've been rewarded UNTOLD FORTUNE.";
                winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
                mvaddstr(15, 1, winMessageHeader.c_str());

                std::string rewardMsg = "1000 pokemon have been added to the pokecenter!";
                rewardMsg = this->input.print_center_helper(totalScreenWidth, rewardMsg);
                mvaddstr(16, 1, rewardMsg.c_str());

                for (int i = 0; i < 1000; i++) { // ridiculous, but funny!
                    Pokemon tmpPokemon(rand() % 70 + 30, wm);
                    this->pc.playersReservePokemon.push_back(tmpPokemon); // add pokemon to pokecenter!
                }
            }
        } else if (c1 == '*') {
            // potions + pokeballs
            std::string winMessageHeader = "Congrats! You've won some potions and pokeballs:";
            winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
            mvaddstr(15, 1, winMessageHeader.c_str());
            int potionsWon = (rand() % 10) + 10;
            int pokeballsWon = (rand() % 10) + 2;
            this->pc.potionCount += potionsWon;
            this->pc.reviveCount += pokeballsWon;
            std::string potionMsg = "potions won - " + std::to_string(potionsWon);
            potionMsg = this->input.print_center_helper(totalScreenWidth, potionMsg);
            mvaddstr(16, 1, potionMsg.c_str());
            std::string pokeballMsg = "pokeballs won - " + std::to_string(pokeballsWon);
            pokeballMsg = this->input.print_center_helper(totalScreenWidth, pokeballMsg);
            mvaddstr(17, 1, pokeballMsg.c_str());
        } else if (c1 == '#') {
            // revives
            std::string winMessageHeader = "Congrats! You've won some revives:";
            winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
            mvaddstr(15, 1, winMessageHeader.c_str());
            int revivesWon = (rand() % 10) + 5;
            this->pc.reviveCount += revivesWon;
            std::string reviveMsg = "potions won - " + std::to_string(revivesWon);
            reviveMsg = this->input.print_center_helper(totalScreenWidth, reviveMsg);
            mvaddstr(16, 1, reviveMsg.c_str());
        } else { // c1 == '!'
            // small win (weak pokemon, level 1-15)
            std::string winMessageHeader = "Congrats! You've won a pokemon:";
            winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
            mvaddstr(15, 1, winMessageHeader.c_str());

            Pokemon tmpPokemon(rand() % 15 + 1, wm);
            this->pc.playersReservePokemon.push_back(tmpPokemon); // add pokemon to pokecenter!
            std::string pokemonWonMessage = tmpPokemon.name + " with level " + std::to_string(tmpPokemon.level) + " has been added to your inventory";
            pokemonWonMessage = this->input.print_center_helper(totalScreenWidth, pokemonWonMessage);
            mvaddstr(16, 1, pokemonWonMessage.c_str());
        }
    } else {
        if (c1 == c2 || c1 == c3 || c2 == c3) { // we have a double! Free spin again!
            std::string winMessageHeader = "Ooooh, a double. No winnings, but another chance!";
            winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
            mvaddstr(15, 1, winMessageHeader.c_str());
            isATie = true;
        } else {
            std::string winMessageHeader = "Sorry... Better luck next time!";
            winMessageHeader = this->input.print_center_helper(totalScreenWidth, winMessageHeader);
            mvaddstr(15, 1, winMessageHeader.c_str());
        }
    }
}