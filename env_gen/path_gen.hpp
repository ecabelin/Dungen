#pragma once
#include "./heap.hpp"

int dx[] = {-1, 1, 0, 0, -1, -1, 1, 1}; // GLOBAL
int dy[] = {0, 0, -1, 1, -1, 1, -1, 1}; // GLOBAL

void printMap(int dist[GH][GW], int px, int py) {
    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            if (i == py && j == px) {
                printf("@");
            } else if (dist[i][j] == INF) {
                printf(" ");
            } else {
                printf("%d", dist[i][j] % 10);
            }
        }
        printf("\n");
    }
}

// Distance Map - non-tunnelers
void pathgen_nontunnel(Cell celllog[GH][GW], int px, int py) {
    MinHeap *heap = create_min_heap(GW * GH, 0); 

    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            dist[i][j] = INF; 
            //printf("Cel @ %d, %d: Current Dist %d\n", i, j, dist[i][j]);
        }
    }
        
    dist[py][px] = 0; 
    insert(heap, px, py, 0);

    while (!is_empty(heap)) {
        Node current = extract_min(heap); //current node with the minimum distance
        int x1 = current.x;
        int y1 = current.y;
        int d1 = current.dist; 

        // Render Nearby Neighbors / Expand heap.
        for (int i = 0; i < 8; i++) {
            // Adjust Coords to Neighbors
            int x2 = x1 + dx[i]; 
            int y2 = y1 + dy[i];

            if (x2 >= 0 && y2 >= 0 && x2 < GW && y2 < GH) {
                if (celllog[y2][x2].hardness == 0) {  // Floor Cells
                    int d2 = d1 + 1; 
                    // printf("Starting Cell @ %d, %d -> Neighbor Cell @ %d, %d: New Dist %d vs. Current Dist %d\n", current.x, current.y, x2, y2, d2, d1);
                    if (d2 < dist[y2][x2]) {
                        dist[y2][x2] = d2;
                        insert(heap, x2, y2, d2);
                    }
                    // printf("Cel @ %d, %d: New Dist %d\n", x2, y2, d2);
                }
            }
        }
        // printf("Cel @ %d, %d: Current Dist %d\n", x1, y1, d1);
    }

    //Print non-tunneling distance map
    //printf("\nNon-Tunneling Distance Map:\n");
    //printMap(dist, px, py);
    free(heap->nodes);
    free(heap);
}

// Distance Map - non-tunnelers
void pathgen_tunnel(Cell celllog[GH][GW], int px, int py) {
    MinHeap *heap = create_min_heap(GH * GW, 0);
    
    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            dist[i][j] = INF;
        }
    }

    dist[py][px] = 0;
    insert(heap, px, py, 0);
    celllog[py][px].state = 1;
    
    while (!is_empty(heap)) {
        Node current = extract_min(heap); // Extract Cell
        int x1 = current.x;
        int y1 = current.y;        
        celllog[y1][x1].state = 0; 

        // Render Nearby Neighbors / Expand heap.
        for (int i = 0; i < 8; i++) {
            // Adjust Coords to Neighbors
            int x2 = x1 + dx[i]; 
            int y2 = y1 + dy[i];

            // Out of bounds
            if (x2 < 0 || x2 >= GW || y2 < 0 || y2 >= GH) {
                continue;
            }

            int new_dist = current.dist + celllog[y1][x1].weight;
            // printf("Cell @ %d, %d: Weight = %d\n", cx, cy, celllog[cy][cx].weight);

            // Check for shorter path at neightboring cell
            if (new_dist < dist[y2][x2]) {
                dist[y2][x2] = new_dist;

                // If neighbor is not in heap, insert.
                if (!celllog[y2][x2].state) {
                    insert(heap, x2, y2, new_dist);
                    celllog[y2][x2].state = 1;
                } else {
                    decrease_key(heap, x2, y2, new_dist);
                }
            }
            
        }
    }

    //printf("\nTunneling Distance Map:\n");
    //printMap(dist, px, py);

    free(heap->nodes);
    free(heap);
}
