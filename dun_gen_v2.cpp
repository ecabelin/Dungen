// Ethan Cabelin - Dungeon Generator
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <cstring>
#include <climits>
#include <sys/stat.h>
#include <sys/types.h>
#include <cstdint>
#include <cstdint>
#include <fstream>
#include <set>
#include <iterator>
#include <sstream>
#include <map>
#include <ncurses.h>

// Config Headers
#include "./config.hpp"

// Objects
#include "./objects/cell.hpp"
#include "./objects/room.hpp"
#include "./objects/stair.hpp"

// Util
#include "./util_gen/dice.hpp"

// Environment Gen Headers
#include "./env_gen/grid_gen.hpp"  // #include <stdio.h>
#include "./env_gen/room_gen.hpp"  

// Items
#include "./objects/item.hpp"

// Entities
#include "./npc_gen/npc.hpp"
#include "./npc_gen/player.hpp"
#include "./npc_gen/monster.hpp"

// Distance Maps
#include "./env_gen/path_gen.hpp"

// Floors
#include "./objects/floor.hpp"

// Globals
Cell celllog[GH][GW];

// Monster Logs
std::vector<Monster> monsterlog;
std::vector<MonsterDescription> monster_templates;
int live_count;

// Item Logs
std::vector<Item> itemlog;
std::vector<ItemDescription> item_templates;

// Envinronment Logs
Room* roomlog = nullptr;
Stair* stairlog = nullptr;
Floor* floorlog = nullptr;
Floor current_floor;

// Player Logs
Player player1 = Player();

// Data Gen Headers
#include "./data_gen/save_gen.hpp"
#include "./data_gen/load_gen.hpp"

void dun_gen(Room* roomlog, Stair* stairlog, int& room_count) {
    for (int i = 0; i < room_count; ++i) {
        int result = generateRooms(roomlog, room_count, i, Grid);
        if (result == 0) {
            room_count = i;
            break;
        }
    }
    corridorGen(roomlog, room_count, Grid);
    stairGen(roomlog, stairlog, room_count, Grid);
    initializeCells(Grid, celllog);
    player1.insert(roomlog, 0, Grid);
}

void log_realloc(Room*& roomlog, Stair*& stairlog, int room_count) {
    roomlog = (Room*) realloc(roomlog, room_count * sizeof(Room));
    stairlog = (Stair*) realloc(stairlog, room_count * sizeof(Stair));
}

void log_malloc(Room*& roomlog, Stair*& stairlog, Monster*& monsterlog, int room_count, int monster_count) {
    roomlog = (Room*) malloc(room_count * sizeof(Room));
    stairlog = (Stair*) malloc((downcase_count + upcase_count) * sizeof(Stair));
    monsterlog = (Monster*) malloc(monster_count * sizeof(Monster));
}

void dungeon_reset(Room*& roomlog, Stair*& stairlog, Cell celllog[GH][GW], int room_count) {
    log_realloc(roomlog, stairlog, room_count);
    initializeRooms(roomlog, room_count, floor_tracker);
    initializeStairs(roomlog, stairlog, room_count);
    initializeCells(Grid, celllog);
}

// Simulator 
// Floor Generations
#include "./move_gen/floor_gen.hpp"
#include "./ui_gen/ncurse.hpp"
#include "./move_gen/sim_gen.hpp"

int main(int argc, char* argv[]) {
    std::locale::global(std::locale(""));
    if (argc < 2) {
        printf("Usage: %s --load | --save | --nummon\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "--save") == 0) {
        printf("How many rooms in this dungeon? Input an int\n");
        scanf("%d", &room_count);
        printf("How many monsters in this dungeon? Input an int\n");
        scanf("%d", &monster_count);
    }

    if (strcmp(argv[1], "--nummon") == 0) {
        if (argc < 3 || atoi(argv[2]) == 0) {
            printf("Please input an int, --nummon {integer}\n");
            return 0;
        } else if (atoi(argv[2]) > 20 || atoi(argv[2]) <= 0) {
            printf("Input %d denied, changing monster count to %d\n", atoi(argv[2]), 10);
            monster_count = 10;
        } else {
            monster_count = atoi(argv[2]);
        }
        printf("How many rooms in this dungeon? Input an int\n");
        scanf("%d", &room_count);
    }

    live_count = monster_count;
    saveFloor(floor_pointer, room_count, upcase_count, downcase_count, &current_floor, celllog);

    roomlog = current_floor.roomlog;
    stairlog = current_floor.stairlog;

    initializeRooms(roomlog, room_count, floor_tracker);
    initializeStairs(roomlog, stairlog, upcase_count + downcase_count);
    printStairs(stairlog, room_count);
    initializeCells(Grid, celllog);
    
    floorlog = (Floor*)malloc(floor_counter * sizeof(Floor));

    generateGrid(Grid);

    if (strcmp(argv[1], "--save") == 0 || strcmp(argv[1], "--nummon") == 0 || strcmp(argv[1], "--load") == 0) {
        if (strcmp(argv[1], "--load") == 0) {
            printf("Loading dungeon...\n");
            printGrid(Grid);
            printf("Load Dungeon Option Initialized\n");
            printf("How many monsters in this dungeon? Input an int\n");
            scanf("%d", &monster_count);
            //monsterlog = (Monster*)realloc(monsterlog, monster_count * sizeof(Monster));
        
            loadDungeon(celllog, &roomlog, &stairlog, &player1, 1, Grid);

            floorlog[floor_pointer].room_count = room_count;
            floorlog[floor_pointer].downcase_count = downcase_count;
            floorlog[floor_pointer].upcase_count = upcase_count;
            current_floor.roomlog = roomlog;
            current_floor.stairlog = stairlog;

            printRooms(roomlog, room_count);
            pathgen_nontunnel(celllog, player1.x, player1.y);
            pathgen_tunnel(celllog, player1.x, player1.y);

        } else if (room_count < 6) {
            printf("At least 6 rooms are required!\n");
        } else {
            dun_gen(roomlog, stairlog, room_count);
            initializeCells(Grid, celllog);
        }
    
        // <------- Monster Gen Switch ------->
        int use_file_monsters = 0;
        printf("Use file monsters? 1 : yes | 0 : no\n");
        scanf("%d", &use_file_monsters);
        if (use_file_monsters) {
            std::string mon_path = std::string(getenv("HOME")) + "/.rlg327/monster_desc.txt";
            monster_templates = MonsterDescription::parseFile(mon_path);
            printf("Monster Templates Loaded: %d\n", (int)monster_templates.size());
            monster_count = monster_templates.size();
        } else {
            printf("Using default monster generation.\n");
        }
        // <------- Monster Gen Switch ------->
        monsterlog.resize(monster_count); // Resize vector to new monster count
        live_count = monster_count;

        printf("\n\n\nRoom count: %d\n - Monster count: %d\n", room_count, monster_count);
        for (int m = 0; m < monster_count; m++) {
            int r = rand() % room_count;
            while (r == player1.roomid) {
                r = rand() % room_count;
            }
          
            printf("R = r : %d m : %d\n", current_floor.roomlog[r].id, m);
            //printf("NAME @ Dun_GEN %s\n", monster_templates[m].name.c_str());
            if (use_file_monsters) {
                monster_templates[m].print();
                monsterlog[m] = monster_templates[m].generate();
                monsterlog[m].InsertMonster(&current_floor.roomlog[r], m, Grid);
            } 
            else {
                monsterlog[m].ReinitializeMonster(&current_floor.roomlog[r], m, Grid);
            }

            printMonster(monsterlog, m);
        }
        // <------- Item Gen Switch ------->
        int use_file_items = 0;
        printf("Use file items? 1 : yes | 0 : no\n");
        scanf("%d", &use_file_items);
        if (use_file_items) {
            std::string item_path = std::string(getenv("HOME")) + "/.rlg327/item_desc.txt";
            item_templates = ItemDescription::parseFile(item_path);
            printf("Item Templates Loaded: %d\n", (int)item_templates.size());
            itemlog.resize(item_templates.size()); // Resize vector to new item count
        } else {
            int item_count = 0;
            printf("How many items?\n");
            scanf("%d", &item_count);
            printf("Using default item generation.\n");
            itemlog.resize(item_count); // Resize vector to new item count
        }
        // <------- Item Gen Switch ------->

        printf("\n\n\nRoom count: %d\n - Item count: %d\n", room_count, (int)item_templates.size());
        for (size_t i = 0; i < itemlog.size(); i++) {
            int r = rand() % room_count;

            printf("R = r : %d i : %zu\n", current_floor.roomlog[r].id, i);
            if (use_file_items) {
                item_templates[i].print();
                itemlog[i] = item_templates[i].generate();
                itemlog[i].InsertItem(&current_floor.roomlog[r], itemlog[i].itemID, Grid);
            } else {
                itemlog[i] = Item(&current_floor.roomlog[r], i, Grid);
            }

            itemlog[i].print();
        }

        printGrid(Grid);
        printf("Monster Count %d | Room Count %d | Stair Count %d |\n", monster_count, room_count, upcase_count + downcase_count);
        printf("DUNGEON CREATED!! Begin your adventure...\n");

        pathgen_nontunnel(celllog, player1.x, player1.y);
        pathgen_tunnel(celllog, player1.x, player1.y);

        floorlog[floor_pointer] = current_floor;

        int ncurse = 0;
        printf("Activate ncurse? 1 : yes | 0 : no\n");
        scanf("%d", &ncurse);

        gameLoop(ncurse);
        printGrid(Grid);

        int save_opt;
        printf("Save this dungeon? (0) Don't Save This Dungeon, (1) Save the Dungeon: \n");
        scanf("%d", &save_opt);

        if (save_opt == 1) {
            saveDungeon_bin(roomlog, stairlog, celllog, &player1);
        } else {
            printf("\n DUNGEON CLOSING: NOT SAVED \n");
        }
    }

    for (int i = 0; i < floor_counter; i++) {
        if (floor_counter == 1) {
            free(roomlog);
            free(stairlog);
            break;
        }
        freeFloor(&floorlog[i]);
    }

    if (strcmp(argv[1], "--load") != 0 && strcmp(argv[1], "--save") != 0 && strcmp(argv[1], "--nummon") != 0) {
        printf("Error: Invalid argument. Use --load or --save or --nummon integer.\n");
        return 1;
    }

    return 0;
}