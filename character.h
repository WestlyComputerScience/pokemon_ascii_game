/**
Superclass for trainers and players.

Author: Westly Orr
Last Updated: 3/27/2026
*/

#ifndef CHARACTER_H
#define CHARACTER_H

#include <ostream>

class Map;

class Character {
    public:
        int x, y;
        int newX, newY, oldX, oldY;
        Map *m;

        Character() : x(0), y(0), newX(0), newY(0), oldX(0), oldY(0), m(nullptr) {}

        virtual ~Character() {} // so it doesn't call the wrong destructor

        virtual std::ostream &print(std::ostream &o) const = 0; // I implemented this for testing purposes
};

std::ostream &operator<<(std::ostream &o, const Character &c);

#endif