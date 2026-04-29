#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "trainer.h"
#include "trainer_heap.h"

/**
This is a priority queue (min-heap) that trainers/players (both combined in a struct) are cycled through to calculate movements.

Author: Westly Orr
Last Updated: 3/18/2026
*/

/**
Inits a terrain_heap

Input:  "sizeOfHeap" for the amount of elements you want in the heap.
*/
TrainerHeap::TrainerHeap(int sizeOfHeap) {
    if(sizeOfHeap <= 0) {
        sizeOfHeap = 1; // min heap size
    }

    heap = new TrainerHeapItem[sizeOfHeap];
    this->capacity = sizeOfHeap;
    this->elementCount = 0;
}

/**
Destroy's the heap.
*/
TrainerHeap::~TrainerHeap() {
    delete[] heap;
    heap = nullptr;
}

/**
Swaps 2 items in the heap.

Input:  "i" and "j" are the indexes in the heap.
Return: if program successful.
*/
void TrainerHeap::swap(int i, int j) {
    TrainerHeapItem temp = this->heap[i];
    this->heap[i] = this->heap[j];
    this->heap[j] = temp;
}

/**
Percolates items up in the heap.

Input:  "current" is the index of the element you want to percolate up.
*/
void TrainerHeap::percolate_up(int current) {
    int parent;

    // either it's got lower movement cost or a sequence number to break ties
    while(current > 0) {
        parent = (current - 1) / 2;
        if(this->heap[current].movementCost < this->heap[parent].movementCost || 
                (this->heap[current].movementCost == this->heap[parent].movementCost && this->heap[current].sequenceNumber < this->heap[parent].sequenceNumber)) {
            swap(current, parent);
            current = parent;
        } else {
            break;
        }
    }
}

/**
Percoltes down in the heap.

Input:  "current" is the index of the element you want to percolate down.
*/
void TrainerHeap::percolate_down(int current) {
    int child;

    while((child = current * 2 + 1) < this->elementCount) {
        if(child + 1 < this->elementCount &&  (this->heap[child + 1].movementCost < this->heap[child].movementCost || 
                (this->heap[child + 1].movementCost == this->heap[child].movementCost && this->heap[child + 1].sequenceNumber < this->heap[child].sequenceNumber))) {
            child++;
        }

        if((this->heap[child].movementCost < this->heap[current].movementCost || 
                (this->heap[child].movementCost == this->heap[current].movementCost && this->heap[child].sequenceNumber < this->heap[current].sequenceNumber))) {
            swap(child, current);
            current = child;
        } else {
            break;
        }
    }
}

/**
Updates the position, by percolating up or down, for a specific element in the heap.

Input:  "index" of the element in the heap.
        "newMovementCost" is the calculated next movement cost the element is moving (or not) to (not additive, only new symbol value)
        "oldDist" is the old movementCost of the element (additive).
Return: if program successful.
*/
int TrainerHeap::update_heap(int index, int newMovementCost, int oldDist) {
    if(index < 0 || index >= this->elementCount) {
        return -1;
    }

    this->heap[index].movementCost = newMovementCost;

    if(index > 0 && (newMovementCost < this->heap[(index - 1) / 2].movementCost 
            || (this->heap[index].sequenceNumber < this->heap[(index - 1) / 2].sequenceNumber && newMovementCost == this->heap[(index - 1) / 2].movementCost))) { // fixes position in the heap
        percolate_up(index);
    } else {
        percolate_down(index);
    }

    return 0;
}

/**
Adds an element to the heap.
*/
void TrainerHeap::add(TrainerHeapItem *thi) {
    if(this->elementCount == this->capacity) {
        resize();
    }

    this->heap[this->elementCount] = *thi;
    this->elementCount++;
    percolate_up(this->elementCount - 1);
}

/**
Removes an item from the heap

Input:  "thi" is the root element you want removed (min-heap).
Return: if program successful.
*/
int TrainerHeap::remove(TrainerHeapItem *thi) { // only removes root
    if(this->elementCount == 0) {
        return -1; // no elements in heap
    }

    *thi = this->heap[0];

    swap(0, this->elementCount - 1);
    this->elementCount--;
    if(this->elementCount > 0) {
        percolate_down(0);
    }

    return 0;
}

/**
Doubles the memory size of the heap.
*/
void TrainerHeap::resize() {
    int newCapacity = this->capacity * 2;
    if(newCapacity == 0) newCapacity = 1;

    TrainerHeapItem *newHeap = new TrainerHeapItem[newCapacity];

    for(int i = 0; i < this->elementCount; i++) {
        newHeap[i] = heap[i];
    }

    delete[] this->heap;
    this->heap = newHeap;
    this->capacity = newCapacity;
}

/**
Gets the element count inside the heap.

Input:  "size" is the element count in the heap (not including total allocated).
Return: # of elements in the heap.
*/
int TrainerHeap::size() {
    return this->elementCount;
}

/**
Heapify's the heap.
*/
void TrainerHeap::heapify() {
    for(int i = (this->elementCount / 2) - 1; i >= 0; i--) {
        percolate_down(i);
    }
}