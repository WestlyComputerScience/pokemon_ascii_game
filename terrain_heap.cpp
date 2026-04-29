#include <cstdio>
#include <cstdlib>
#include "terrain_heap.h" // my heap interface
#include "global_vars.h"

/**
This heap is mainly used for the terrain generation dijkstra algorithm. While it was intended to be a general purpose heap, due to my dijkstra's implementation,
it can really only be used for that purpose.

Author: Westly Orr
Last Updated: 3/16/2026
*/

/**
Initializes our heap.

Input:  "sizeOfHeap" for the size you want the heap to be.
*/
TerrainHeap::TerrainHeap(int sizeOfHeap) { // returns struct since I couldn't find a better way to go about this
    this->size = sizeOfHeap;
    this->elementCount = 0;
    this->heap = new TerrainHeapItem[sizeOfHeap];

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            this->indexMap[i][j] = -1;
        }
    }
}

/**
Destroys our heap.
*/
TerrainHeap::~TerrainHeap() {
    delete[] heap;
}

/**
Swaps the location of 2 items in the heap. This is used for the percolate up and down methods.

Input:  "i" and "j" for the index values.
*/
void TerrainHeap::swap(int i, int j) {
    TerrainHeapItem tmp = this->heap[i];
    this->heap[i] = this->heap[j];
    this->heap[j] = tmp;

    // update the index map
    this->indexMap[this->heap[i].x][this->heap[i].y] = i; // look at new element's (x, y) in 2D array and update it's indice in the heap
    this->indexMap[this->heap[j].x][this->heap[j].y] = j;
}

/**
Basic percolate up heap data structure method.

Input:  "current" for the index in the heap to potentially update.
*/
void TerrainHeap::percolate_up(int current) {
    int parent;

    parent = (current - 1) / 2;
    while(current > 0 && this->heap[current].dist < this->heap[parent].dist) {
        swap(current, parent);
        current = parent;
        parent = (current - 1) / 2;
    }
}

/**
Basic percolate down heap data structure method.

Input:  "th" for the heap you want to use.
        "current" for the index in the heap to potentially update.
*/
void TerrainHeap::percolate_down(int current) {
    int child;

    while((child = current * 2 + 1) < this->elementCount) {
        if(child + 1 < this->elementCount && this->heap[child + 1].dist < this->heap[child].dist) {
            child++;
        }
        if(this->heap[child].dist < this->heap[current].dist) {
            swap(child, current);
            current = child;
        } else {
            break;
        }
    }
}

/**
Basic search to lookup an element on the index map.

Input:  "x" and "y" for the location in the index map.
        "current" for the index in the heap to potentially update.
Return: if the program was successful.
*/
int TerrainHeap::search(int x, int y, int *current) {
    *current = this->indexMap[x][y]; // looks it up on the index map
    if(*current == -1){
        return -1;
    }
    return 0;
}

/**
It was meant for other purposes, but instead it helps update the dijkstra distance in the heap.

Input:  "x" and "y" for the index map.
        "newSymbolValue" for the symbol value to add onto the distance.
        "oldDist" for the old distance of the node next to it.
Return: if the program was successful.
*/
int TerrainHeap::update_heap(int x, int y, int newSymbolValue, int oldDist) {
    int current, foundElement;
    
    foundElement = -1;
    if(TerrainHeap::search(x, y, &current) == -1) { // search our array for the current coord
        return -1;
    }

    if(newSymbolValue + oldDist < this->heap[current].dist) { // compare it to a potential new distance
        this->heap[current].dist = newSymbolValue + oldDist; // update to new distance
        foundElement = 0;
    }

    if(foundElement == -1) {
        return -1; // symbolValue not improved
    }

    percolate_up(current); // fixes position in heap

    return 0; // Note: this means the parent value did update, so we should keep track of this new parent
}

/**
Adds an element to the heap.

Input:  "thi" for heap item you want to add.
*/
void TerrainHeap::add(TerrainHeapItem *thi) {

    if(this->elementCount == this->size) {
        int newSize = this->size * 2;
        TerrainHeapItem *newHeap = new TerrainHeapItem[newSize];
        for(int i = 0; i < elementCount; i++) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
        size = newSize;
    }

    this->heap[this->elementCount] = *thi;
    this->indexMap[thi->x][thi->y] = this->elementCount;
    percolate_up(this->elementCount); // update heap
    this->elementCount++;
}

/**
Remove an element from the heap.

Input:  "x" and "y" for the coordinates (x,y) for the object.
        "oldDist" for the value of the object.
Return: if the program was successful.
*/
int TerrainHeap::remove(int *x, int *y, int *oldDist) { // Note: old element will exist in memory, keep that in mind when debugging!
    TerrainHeapItem tmp;

    if(this->elementCount == 0) {
        return -1;
    }

    tmp = this->heap[0];
    *oldDist = tmp.dist;
    *x = tmp.x;
    *y = tmp.y;

    this->indexMap[*x][*y] = -1; // fixes issue where the node, once removed, has it's old position unvisited

    swap(0, this->elementCount - 1);
    this->elementCount--;
    percolate_down(0);

    return 0;
}

/**
Resizes the heap. Hmm, need to test if this works.
*/
void TerrainHeap::resize() {
    int newSize = (this->size > 0) ? size * 2: 1;

    TerrainHeapItem *newHeap = new TerrainHeapItem[newSize];

    for(int i = 0; i < elementCount; i++) {
        newHeap[i] = heap[i];
    }

    delete[] heap;
    this->heap = newHeap;
    this->size = newSize;

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            this->indexMap[i][j] = -1;
        }
    }
    for(int i = 0; i < elementCount; i++) {
        this->indexMap[this->heap[i].x][this->heap[i].y] = i;
    }
}

/**
Gets the size of the heap.

Return: # of elements in the heap
*/
int TerrainHeap::get_size() {
    return this->elementCount;
}
