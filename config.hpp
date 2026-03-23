#pragma once
#include <climits>
#include <cstdlib>

// GRID DIMENSIONS
#define GW 80  // Grid Width (columns)
#define GH 21  // Grid Height (rows)
#define GA 1680  // Grid Area

// ROOM BOUNDARY MODIFIERS
#define XM 5  // X-boundary margin
#define YM 5  // Y-boundary margin

// CONSTANTS
#define INF INT_MAX
#define SAVE_PATH "/.rlg327/dungeon"
#define MONSTER_DESC_PATH "/.rlg327/monster_desc.text"
#define FILE_NAME "dungeon"

// OPERATION MODES
enum operation {
    operation_rt,
    operation_rb,
    operation_wt,
    operation_wb
};

// <------------- DUNGEON SAVE DATA ------------------ >
char file_type[18] = "RLG327-S2025";  // File type marker
int version = 0;                      // Version number
int file_size = 0;                    // File size
int room_count = 0;                   // Room count
int validcount = 0;                   // Count of valid generated rooms
int upcase_count = 0;                 // Upward stairs
int downcase_count = 0;               // Downward stairs

// GRID STORAGE
char Grid[GH][GW];                    // Map characters
char RGrid[GH][GW];
int dist[GH][GW];                     // Distance map

// CHARACTER SET FOR MONSTERS
char charMap[16] = {
    'A', 'B', 'C', 'D',
    'E', 'F', 'G', 'H',
    'I', 'J', 'K', 'L',
    'M', 'N', 'O', 'P'
};

// MONSTER CONFIGURATION
int monster_count = 10;

// RNG UTIL
int randomZN() {
    return rand() % 2;
}

// FLOOR TRACKING
int floor_tracker = 0;  // Current floor index
int floor_pointer = 0;  // Points to a floor index in floor memory
int floor_counter = 1;  // Counts how many total floors have been generated

