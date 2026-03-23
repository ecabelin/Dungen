#pragma once
using std::string;

class Player : public NPC{

public:
    char symbol;
    int lx; // Last Position of Character
    int ly; 
    int ox; // Original Position of Character
    int oy; 
    int playerid; // Unique Player id

    // Default constructor
    Player() {
        x = y = lx = ly = ox = oy = 0;
        color = "GREEN";
        // NAME DESC COLOR SPEED HP DAM SYMBOL ROOM ID RARITY
        updateStats("John Doe", "No one special", color, 10, 10, 10, -1, 0);
        this->updateEffectiveStats();
        symbol = '@';
        cellsymbol = '.';
        alive = 1;
        roomid = -1;
        playerid = -1;
        id = playerid;
    }

    // Assign player to a starting position
    void assign(int new_x, int new_y, int rid) {
        ox = new_x;
        oy = new_y;
        x = new_x;
        y = new_y;
        lx = x;
        ly = y;
        speed = 10;
        alive = 1;
        roomid = rid;
        playerid = -1;
        id = playerid;
    }

    // Print player details
    void print() const {
        printf("Player Details | Speed: %d | Alive: %d \n", speed, alive);
        printf("Coordinates: (x = %d, y = %d) @ Room %d\n", x, y, roomid);
        printf("Last Coordinates: (%d, %d)\n", lx, ly);
        printf("\n");
    }

    // Move player to a new location
    void moveTo(int nx, int ny) {
        x = nx;
        y = ny;
        lx = x;
        ly = y;
    }

    // Insert player into a room on the grid
    void insert(Room* roomlog, int index, char Grid[GH][GW]) {
        int min_y = roomlog[index].y1;
        int max_y = roomlog[index].y2 - 1;
        int min_x = roomlog[index].x1;
        int max_x = roomlog[index].x2 - 1;

        int roll_x = 0;
        int roll_y = 0;

        // Randomly choose open tile
        do {
            roll_y = rand() % (max_y - min_y + 1) + min_y;
            roll_x = rand() % (max_x - min_x + 1) + min_x;
        } while (Grid[roll_y][roll_x] != '.');

        cellsymbol = Grid[roll_y][roll_x];  // Save original symbol
        Grid[roll_y][roll_x] = '@';         // Place player on grid

        assign(roll_x, roll_y, roomlog[index].id); // Finalize player
    }
};
