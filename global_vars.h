/**
This class contains all the necessary global variable/class information.

Author: Westly Orr
Last Updated: 3/11/2026
*/

#ifndef GLOBAL_VARS
#define GLOBAL_VARS

constexpr int WIDTH = 80; // width of our board
constexpr int HEIGHT = 21; // height of our board

extern int trainer_sequence_number;

/**
Used to keep track of parents and visited nodes.
*/
struct DijkstraNode {
    int x; // this node's coords (WIDTH)
    int y; // (HEIGHT)
    int parentX; // parent's coords
    int parentY;
    int visited; // if the node was visited in dijkstra's
    int distance; // used for trainer to print the board
};

#endif