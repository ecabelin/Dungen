#pragma once

#include <limits.h>
#include <stdbool.h>

// Function to check if two rooms overlap
int checkOverlap(Room *room, char Grid[GH][GW]) {
    for (int i = room->y1 + 1; i >= room->y2-1; i--) { // Shift Up
        for (int j = room->x1 - 1; j <= room->x2+1; j++) {
            if (i >= 0 && j >= 0 && i < GH-2 && j < GW-2 && Grid[i][j] != ' ') {
                return 0;
            } 
        }
    }
    return 1;
}

// Function to generate a room and ensure it does not overlap with existing rooms
int generateRooms(Room *roomlog, int room_count, int index, char Grid[GH][GW]) {
    int validgen = 0;
    int attempts = 0;

    int attempt_limit = 100000;
    int width_limit = 5;
    int height_limit = 6;

    int downsize_width = 5000; // Downsize Width gen every x attempts
    int downsize_height = 5000; // Downsize Height gen every x attempts

    while (validgen == 0 && attempts < attempt_limit) {
        // Generate the room at roomlog[index]
        int width = (rand() % width_limit) + 4;  // Room width between 4 and 10
        int height = (rand() % height_limit) + 3;   // Room height between 3 and 6

        roomGen(&roomlog[index], index, height, width, floor_tracker); 
        
        if ((roomlog[index].x2 > GW-XM || roomlog[index].x2 < 0+XM) || (roomlog[index].y2 > GH-YM || roomlog[index].y2 < 0+YM)) {
            // printf("Room %d is out of bounds.\n", index);
            // printRoom(roomlog, index);
            continue; // generate again if the room is out of bounds
        }

        if (checkOverlap(&roomlog[index], Grid)) { // Pre-Check to avoid printing unneeded '.'

            //place '.' in perimeter
            int i, j;
            for (i = roomlog[index].y1; i >= roomlog[index].y2; i--) { // shift up
                for (j = roomlog[index].x1; j <= roomlog[index].x2; j++) { // shift right
                    Grid[i][j] = '.';
                    //printf("[%d, %d]", j, i);
                    //printf("%d, %d", j, i); //
                }
            }        

            //printf("Room %d placed.\n", index);
            //printRoom(roomlog, index);
            validgen = 1; // Validate gen
        }
        attempts++;

        if (attempts % downsize_width == 0 && width_limit != 4){ // Every x attempts downsize
            width_limit -= 1;
            //printf("Downsized rooms width gen @ %d attempts\n", attempts);
        }
        if (attempts % downsize_height == 0 && height_limit != 3){ // Every x attempts downsize
            height_limit -= 1;
            //printf("Downsized room height gen @ %d attempts\n", attempts);
        }
    }

    if (validgen == 0){
        printf("%d Attempts made. Cancelling... \n", attempts);
    }

    return validgen;
}

// Function to generate a room and ensure it does not overlap with existing rooms // NOT SOURCE OF SHIFT DOWN
void loadRoom(Room *roomlog, int room_count, int index, char Grid[GH][GW]) {
    //place '.' in perimeter
    int i, j;
    for (i = roomlog[index].y1; i >= roomlog[index].y2; i--) { // shift up
        for (j = roomlog[index].x1; j <= roomlog[index].x2; j++) { // shift right
            Grid[i][j] = '.';
            //printf("[%d, %d]", j, i);
            //printf("%d, %d", j, i); //
        }
    }

    //printf("Room %d placed.\n", index);
    //printRoom(roomlog, index);
            
}

// Utility function to find the vertex with the minimum distance value
int minDistance(int dist[], bool sptSet[], int room_count) {
    int min = INT_MAX, min_index;

    for (int v = 0; v < room_count; v++) {
        if (sptSet[v] == false && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Utility function to print the distance array (debugging purpose)
void printDistances(int dist[], int room_count) {
    printf("Room \t\t Distance from Source\n");
    for (int i = 0; i < room_count; i++) {
        printf("%d \t\t %d\n", i, dist[i]);
    }
}

// Dijkstra's algorithm for finding the shortest path between room centers
void dijkstra(int **graph, int src, int dist[], bool sptSet[], int room_count) {
    // Initialize distances and sptSet[]
    for (int i = 0; i < room_count; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = false;
    }
    dist[src] = 0;

    // Find shortest path for all vertices
    for (int count = 0; count < room_count - 1; count++) {
        int u = minDistance(dist, sptSet, room_count);
        sptSet[u] = true;

        for (int v = 0; v < room_count; v++) {
            // If there is an edge and the total distance is smaller than the current distance
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}

// Generate corridors between rooms using Dijkstra's shortest path
void corridorGen(Room *roomlog, int room_count, char Grid[GH][GW]) {
    // Create adjacency matrix for rooms (graph representation)
    int **graph = (int **)malloc(room_count * sizeof(int *));
    for (int i = 0; i < room_count; i++){
        graph[i] = (int *)malloc(room_count * sizeof(int));
    }

    for (int i = 0; i < room_count; i++) {
        for (int j = i + 1; j < room_count; j++) {
            // Calculate the distance between room centers 
            int x1 = (roomlog[i].x1 + roomlog[i].x2) / 2;
            int y1 = (roomlog[i].y1 + roomlog[i].y2) / 2;
            int x2 = (roomlog[j].x1 + roomlog[j].x2) / 2;
            int y2 = (roomlog[j].y1 + roomlog[j].y2) / 2;

            int distance = abs(x1 - x2) + abs(y1 - y2);
            graph[i][j] = graph[j][i] = distance; // Undirected graph
        }
    }

    // Dijkstra's algorithm to find the shortest path between rooms
    int *dist = (int *)malloc(room_count * sizeof(int));
    bool *sptSet = (bool *)malloc(room_count * sizeof(int));
    
    for (int i = 0; i < room_count; i++) {
        // if (roomlog[i].con == ON) {
        //     continue;
        // }
        dijkstra(graph, i, dist, sptSet, room_count);
        // Debugging: print the distances
        //printf("Shortest paths from Room %d:\n", i);
        //printDistances(dist, room_count);

        // Now generate corridors based on the distances found
        for (int j = 0; j < room_count; j++) {
            //printf("Print J %d \n", j);
            if (roomlog[j].con == ON && roomlog[i].con == ON) { // Currently Dijkstra's Algo creats TOO many corridors. CON can be used to limit these
                continue;
            }

            if (dist[j] != INT_MAX && dist[j] > 0) {
                // Generate corridor between room i and room j

                int x1 = (roomlog[i].x1 + roomlog[i].x2) / 2;
                int y1 = (roomlog[i].y1 + roomlog[i].y2) / 2;
                int x2 = (roomlog[j].x1 + roomlog[j].x2) / 2;
                int y2 = (roomlog[j].y1 + roomlog[j].y2) / 2;

                // Use a simple approach to generate corridors between the rooms
                while (x1 != x2 || y1 != y2) {
                    //printf("PRINT");
                    //int horz = 0;
                    int vert = 0; // -1 = Up -> 1 = Down

                    if (x1 < x2) {
                        // RIGHT SHIFT
                      //  horz = 1;
                        x1++;
                    }
                    else if (x1 > x2){
                        // LEFT SHIFT
                        //horz = -1;
                        x1--;
                    }

                    if (y1 < y2){
                        // DOWN SHIFT
                        vert = 1;
                        y1++;
                    }
                    else if (y1 > y2){
                         // UP SHIFT
                        vert = -1;
                        y1--;
                    }

                    if (Grid[y1][x1] == ' ') {
                        Grid[y1][x1] = '#'; // Mark corridor
                    } // Skip if cell is inside a room

                    if (Grid[y1-vert][x1] == ' '){ // Right Shift - Place Under
                        Grid[y1-vert][x1] = '#';
                    }
                }
                roomlog[i].con = ON;
                roomlog[j].con = ON;
                // printf("Vert Connect For Room %d -> Room %d\n", i, j);
                // printGrid(Grid);
                //printf("Print J %d \n", j);
                //printf("Connect For Room %d -> Room %d\n", i, j);
                //printGrid(Grid);
            }
        }
    }

    // Free dynamically allocated memory
    for (int i = 0; i < room_count; i++) {
        free(graph[i]);  // Free each row of the graph
    }
    free(graph);  // Free the graph
    free(dist);   // Free the dist array
    free(sptSet); // Free the sptSet array
}

void stairGen(Room *roomlog, Stair *stairlog, int room_count, char Grid[GH][GW]) {    
    char c;
    //up stairs
    int stair_counter = 0;
    for (int i = 0; i < room_count; i++) {
        if(roomlog[i].ft == FLAT){
            continue;
        }
        else if(roomlog[i].ft == UP){
            c = '<';
        }
        else if(roomlog[i].ft == DOWN){
            c = '>';
        }

        int min_y = roomlog[i].y2;
        int max_y = roomlog[i].y1 - 1; 
        int min_x = roomlog[i].x1;
        int max_x = roomlog[i].x2 - 1;

        int roll_y = rand() % (max_y - min_y + 1) + min_y;
        int roll_x = rand() % (max_x - min_x + 1) + min_x;
        //printRoomN(&roomlog[i]);
        //printf("Roll Success. Stair Input @ Room %d...\nCoords %d, %d - %c\n", i, roll_x, roll_y, c);
        //printRoom(roomlog, i); // DEBUGGER
        Grid[roll_y][roll_x] = c;
        
        //printGrid(Grid); // DEBUGGER
        assignStair(&stairlog[stair_counter], roll_x, roll_y, &roomlog[i], roomlog[i].ft); // UPDATE STAIR LOG
        //printStair(stairlog, i);
        stair_counter++;
        
    }

}