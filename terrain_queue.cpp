#include <cstdio>
#include <cstdlib>
#include "terrain_queue.h"

/**
Due to the terrain generator implementation, this queue isn't general purpose yet. It can only work with 2D array inputs in regard to a 2D array Board.
Other than that, it's a simple, doubly-linked queue.

Author: Westly Orr
Last Updated: 3/15/2026
*/

/**
Initializes the queue.
*/
TerrainQueue::TerrainQueue() {
    this->dummyHead = new TerrainQueueItem();
    this->dummyTail = new TerrainQueueItem();

    // ====== SET UP DUMMY NODES (SINCE ADD DEPENDS ON NON-NULL) ======
    dummyHead->x = 0; // I personally like dummy nodes when creating data structures, it makes things a lot easier for me
    dummyHead->y = 0;
    dummyHead->symbolVal = '/';
    dummyTail->x = 0;
    dummyTail->y = 0;
    dummyTail->symbolVal = '/';
    dummyHead->previous = nullptr;
    dummyTail->next = nullptr;
    dummyHead->next = dummyTail;
    dummyTail->previous = dummyHead;

    // ===== ADD DUMMY NODES TO THE MAIN QUEUE ======
    dummyHead = dummyHead;
    dummyTail = dummyTail;
    size = 0;
}

/**
Destroys the queue.
*/
TerrainQueue::~TerrainQueue() {
    TerrainQueueItem *tmp;

    // clears out entire queue 1 node at a time
    while(dummyHead->next != dummyTail) {
        tmp = dummyHead->next;
        dummyHead->next = tmp->next;
        tmp->next->previous = dummyHead;
        delete tmp;
    }

    delete dummyTail;
    delete dummyHead;

    size = 0;
    dummyHead = nullptr;
    dummyTail = nullptr;
}

/**
Add a 2D array-like element to the queue.

Input:  "x" and "y" for the 2D array coordinates (x,y).
        "symbolVal" for the value of the terrain symbol.
Return: if the program was successful.
*/
void TerrainQueue::add(int x, int y, char symbolVal) {
    TerrainQueueItem *tmp = new TerrainQueueItem;

    tmp->x = x;
    tmp->y = y;
    tmp->symbolVal = symbolVal;
    tmp->next = dummyTail;
    tmp->previous = dummyTail->previous;
    dummyTail->previous->next = tmp;
    dummyTail->previous = tmp;
    size++;
}

/**
Removes an item from the queue.

Input:  "x" and "y" for the 2D array coordinates (x,y).
        "symbolVal" for the symbol value of the terrain symbol.
Return: if the program was successful.
*/
int TerrainQueue::remove(int *x, int *y, char *symbolVal) {
    if(size == 0) {
        return -1;
    }

    TerrainQueueItem *tmp = dummyHead->next;
    
    *x = tmp->x;
    *y = tmp->y;
    *symbolVal = tmp->symbolVal;

    tmp->next->previous = dummyHead;
    dummyHead->next = tmp->next;

    size--;

    delete tmp;

    return 0;
}

/**
Gets the size of the queue.

Input:  "size" to get the size of the queue.
Return: if the program was successful.
*/
int TerrainQueue::get_size(int *size) {
    *size = this->size;
    return 0;
}
