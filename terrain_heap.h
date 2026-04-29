#include <stdio.h>

/**
My heap interface for my terrain dijkstra's.

Author: Westly Orr
Last Updated: 3/16/2026
*/

#ifndef TERRAIN_HEAP_H
#define TERRAIN_HEAP_H

struct TerrainHeapItem {
    int dist; // used for dijkstra's
    int x;
    int y;
};

class TerrainHeap {
    public:
    int size;
    int elementCount;
    int indexMap[21][80]; // needed an index map because of how bad performance was with O(N) lookup every time
    TerrainHeapItem *heap; // the actual heap itself

    // Constructor/Destructor
    TerrainHeap(int sizeOfHeap);
    ~TerrainHeap();

    void swap(int i, int j);
    void percolate_up(int current);
    void percolate_down(int current);
    int search(int x, int y, int *current);
    int update_heap(int x, int y, int newSymbolValue, int oldDist);
    void add(TerrainHeapItem *thi);
    int remove(int *x, int *y, int *oldDist);
    int get_size();

    private:
        void resize();
};

#endif