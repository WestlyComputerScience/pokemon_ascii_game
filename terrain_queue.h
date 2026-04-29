#include <stdio.h>

/**
My queue interface for my terrain seed generation.

Author: Westly Orr
Last Updated: 3/15/2026
*/

#ifndef TERRAIN_QUEUE_H
#define TERRAIN_QUEUE_H

struct TerrainQueueItem {
    int x;
    int y;
    char symbolVal; // value of terrain symbol
    TerrainQueueItem *next;
    TerrainQueueItem *previous;
};

class TerrainQueue {
    public:
        int size;
        TerrainQueueItem *dummyHead;
        TerrainQueueItem *dummyTail;

        // Constructor/Destructor
        TerrainQueue();
        ~TerrainQueue();

        void add(int x, int y, char symbolVal);
        int remove(int *x, int *y, char *symbolVal);
        int get_size(int *size);
};

#endif