#pragma once

/*
Header File containing specifications for ROOM Structure
*/

enum connection {
    OFF = 0,
    ON = 1
};

enum floor_type {
    DOWN = 0,
    FLAT = 1, 
    UP = 2
};

// Representation of a Room as a Node in a Graph
struct Room {
    int id;                 // Unique identifier for the room
    int x1, x2, y1, y2;     // Coordinates of the room (if applicable)
    int area;               // Area of the room
    connection con;         // Connection state (ON/OFF)
    floor_type ft;          // Floor type (UP/FLAT/DOWN)
    Room* neighbors[10];    // Array of neighboring rooms 
    int num_neighbors;      // Number of neighboring rooms
    int floor_num;
};

void printRoom(Room* roomlog, int i) {
    printf("Room %d Details:\n", i);
    printf("  Coordinates: (x1 = %d, y1 = %d) to (x2 = %d, y2 = %d)\n", 
            roomlog[i].x1, roomlog[i].y1, roomlog[i].x2, roomlog[i].y2);
    printf("  Area: %d\n", roomlog[i].area);

    switch (roomlog[i].ft) {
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

    if (roomlog[i].con == ON) {
        printf("  Connection: ON\n");
    } else {
        printf("  Connection: OFF\n");
    }

    printf("\n");  
}

void printRoomN(Room* room) {
    printf("Room %d Details:\n", room->id);
    printf("  Coordinates: (x1 = %d, y1 = %d) to (x2 = %d, y2 = %d)\n", 
            room->x1, room->y1, room->x2, room->y2);
    printf("  Area: %d | Floor: %d\n", room->area, room->floor_num);

    switch (room->ft) {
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

    if (room->con == ON) {
        printf("  Connection: ON\n");
    } else {
        printf("  Connection: OFF\n");
    }

    printf("\n");  
}

void printRooms(Room* roomlog, int room_count) {
    for (int i = 0; i < room_count; i++) {
        printRoom(roomlog, i);
    }
}

void assignRoom(Room* room, int id, int x1, int y1, int x2, int y2, int area, connection con, floor_type ft, int floor) {
    room->id = id;
    room->x1 = x1;
    room->y1 = y1;
    room->x2 = x2;
    room->y2 = y2;
    room->area = area;
    room->con = con;
    room->ft = ft;
    room->num_neighbors = 0;
    room->floor_num = floor;
}

void roomGen(Room* room, int id, int height, int width, int floor) {
    room->id = id;
    room->x1 = (rand() % GW - XM) + 1;
    room->y1 = (rand() % GH - YM) + 1;
    room->x2 = room->x1 + width;
    room->y2 = room->y1 - height;
    room->area = (room->x2 - room->x1) * (room->y1 - room->y2);
    room->ft = static_cast<floor_type>(rand() % 3);
    room->num_neighbors = 0;
    room->floor_num = floor;
}

void initializeRooms(Room* roomlog, int room_count, int floor) {
    for (int i = 0; i < room_count; i++) {
        assignRoom(&roomlog[i], i, 0, 0, 0, 0, 0, OFF, FLAT, floor);
    }
}

void addNeighbor(Room* room, Room* neighbor) {
    if (room->num_neighbors < 10) {
        room->neighbors[room->num_neighbors] = neighbor;
        room->num_neighbors++;
    }
}
