#pragma once

// Stair struct to easily store Stair data
struct Stair {
    int x, y;
    Room room;
    floor_type ft;
};

// Function to assign rooms to be in a specified config
void assignStair(Stair* Stair, int x, int y, Room* Room, floor_type ft) {
    Stair->x = x;
    Stair->y = y;
    Stair->room = *Room;
    if (ft == UP) {
        upcase_count += 1;
    }
    else if (ft == DOWN) {
        downcase_count += 1;
    }
    Stair->ft = ft;
}

// Function to load stairs into inputted room
void loadStair(Stair* Stair, int x, int y, Room* Room, floor_type ft) {
    Stair->x = x;
    Stair->y = y;
    Stair->room = *Room;
    Stair->ft = ft;
}

// Function to initialize all stairs to be in a non-placed state
void initializeStairs(Room* roomlog, Stair* stairlog, int room_count) {
    for (int i = 0; i < room_count; i++) {
        assignStair(&stairlog[i], 0, 0, &roomlog[i], FLAT);
    }
}

void printStair(Stair* stairlog, int i) {
    printf("Stair Details %d:\n", i);
    printf("  Coordinates: (x = %d, y = %d) inside Room %d\n",
           stairlog[i].x, stairlog[i].y, stairlog[i].room.id);

    switch (stairlog[i].ft) {
        case UP:
            printf("  Floor Type: UP\n");
            break;
        case FLAT:
            printf("  Floor Type: FLAT\n");
            break;
        case DOWN:
            printf("  Floor Type: DOWN\n");
            break;
        default:
            printf("  Floor Type: UNKNOWN\n");
    }

    printf("\n");
}

void printStairs(Stair* stairlog, int room_count) {
    for (int i = 0; i < room_count; i++) {
        printStair(stairlog, i);
    }
}