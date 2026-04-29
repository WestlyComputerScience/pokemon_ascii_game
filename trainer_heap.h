#ifndef TRAINER_HEAP_H
#define TRAINER_HEAP_H

/**
This is the trainer_heap's header file.

Author: Westly Orr
Last Updated: 3/16/2026
*/

// ====== Forward Declarations ======
class Trainer;
class Player;

struct TrainerHeapItem {
    int movementCost; // how much cost the trainer's accumulated over time
    // Note: NULL in this case means the node stores a trainer OR a player (exclusive)
    Trainer *t; // the trainer the heap item points to (could be NULL)
    Player *pc; // the player the heap item points to (could be NULL)
    int sequenceNumber;

    TrainerHeapItem() = default;
};

class TrainerHeap {
    public:
        int capacity;
        int elementCount;
        TrainerHeapItem *heap;

        // Constructor/Destructor
        TrainerHeap(int sizeOfHeap);
        ~TrainerHeap();

        // Heap Methods
        void swap(int i, int j);
        void percolate_up(int current);
        void percolate_down(int current);
        int update_heap(int index, int newMovementCost, int oldDist);
        void add(TrainerHeapItem *thi);
        int remove(TrainerHeapItem *thi);
        int size();
        void heapify();

        void dump_heap();

    private:
        void resize();
};

#endif