#pragma once

struct Node {
    int x;
    int y;
    int dist;
};

struct MinHeap {
    Node* nodes;
    int size;
    int capacity;
};

// Create a new min-heap with a given capacity
MinHeap* create_min_heap(int capacity, int mode) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    if (mode == 0) {
        heap->nodes = (Node*)malloc(GH * GW * sizeof(Node));
    } else if (mode == 1) {
        heap->nodes = (Node*)malloc(capacity * sizeof(Node));
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void swap(Node* a, Node* b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

// Maintain heap upward
void heapify_up(MinHeap* heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->nodes[index].dist < heap->nodes[parent].dist) {
            swap(&heap->nodes[index], &heap->nodes[parent]);
            index = parent;
        } else {
            break;
        }
    }
}

// Maintain heap downward
void heapify_down(MinHeap* heap, int index) {
    int left, right, smallest;
    while (true) {
        left = 2 * index + 1;
        right = 2 * index + 2;
        smallest = index;

        if (left < heap->size && heap->nodes[left].dist < heap->nodes[smallest].dist) {
            smallest = left;
        }

        if (right < heap->size && heap->nodes[right].dist < heap->nodes[smallest].dist) {
            smallest = right;
        }

        if (smallest != index) {
            swap(&heap->nodes[index], &heap->nodes[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

// Decrease distance (priority)
void decrease_key(MinHeap* heap, int x, int y, int new_dist) {
    for (int i = 0; i < heap->size; i++) {
        if (heap->nodes[i].x == x && heap->nodes[i].y == y) {
            if (new_dist < heap->nodes[i].dist) {
                heap->nodes[i].dist = new_dist;
                heapify_up(heap, i); 
            }
            return;
        }
    }
}

// Insert node into heap
void insert(MinHeap* heap, int x, int y, int dist) {
    if (heap->size >= heap->capacity) {
        return;
    }

    heap->nodes[heap->size] = {x, y, dist};
    heapify_up(heap, heap->size);
    heap->size++;
}

// Extract minimum node
Node extract_min(MinHeap* heap) {
    Node min_node = heap->nodes[0];
    heap->nodes[0] = heap->nodes[--heap->size];
    heapify_down(heap, 0);
    return min_node;
}

// Check if heap is empty
int is_empty(MinHeap* heap) {
    return heap->size == 0;
}
