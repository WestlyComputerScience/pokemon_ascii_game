/**
Superclass for Trainer and Player.

Author: Westly Orr
Last Updated: 3/27/2026
*/

#include <ostream>
#include "character.h"

std::ostream &operator<<(std::ostream &o, const Character &c) {
    return c.print(o);
}
