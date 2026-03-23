#pragma once

struct Floor {
    int floor_id;                // Unique identifier for the room
    int floor_above;             // Saves the above floor id.
    int floor_below;             // Saves the below floor id.
    int room_count;
    int upcase_count;
    int downcase_count;
    Room* roomlog;               
    Stair* stairlog;
    Cell celllog[GH][GW]; 
};

void saveFloor(int new_floor, int room_count, int upcase_count, int downcase_count, Floor* gen, Cell celllog[GH][GW]) {
    gen->floor_id = new_floor;
    gen->floor_above = new_floor + 1;
    gen->floor_below = new_floor - 1;
    gen->room_count = room_count;
    gen->upcase_count = upcase_count;
    gen->downcase_count = downcase_count;

    gen->roomlog = (Room*)malloc(room_count * sizeof(Room));
    gen->stairlog = (Stair*)malloc(room_count * sizeof(Stair));

    memcpy(gen->celllog, celllog, sizeof(gen->celllog));
}

void printFloor(Floor* gen) {
    printRooms(gen->roomlog, gen->room_count - 1);
}

void freeFloor(Floor* gen) {
    free(gen->roomlog);
    free(gen->stairlog);
}