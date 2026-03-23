#include <ncurses.h>

WINDOW* map_win;
WINDOW* monster_list;
WINDOW* inventory_list;
WINDOW* equipment_list;

// Global variables
// Menus
// 1 - Monster List
// 3 - Inventory List [Carry Slots = 10 Any]
// ANY ITEMS 0 - 9
// 4 - Equipment List [Equipment Slots = 12 : 
// a - l
// WEAPON, OFFHAND, RANGED, ARMOR, HELMET, 
// CLOAK, GLOVES, BOOTS, AMULET, LIGHT, RING, RING
int mode = 0; // 0 Standard | 1 Monster List | 2 Teleop | 3 Inspect Item | 4 Equipment | 6 Target Mode
int fow = 0;
int monster_list_mode = 0;
int inventory_mode = 0;
int equipment_mode = 0;
int scroll_offset = 0;

void init_ncurses() {
    initscr();
    start_color();
    cbreak();
    noecho();
    curs_set(0);

    if (GH < 21 || GW < 80) {
        endwin();
        printf("Terminal must be at least 82x25 characters\n");
        exit(1);
    }

    map_win = newwin(GH, GW, 5, 1);
    box(map_win, 1, 1);
    keypad(map_win, TRUE);

    monster_list = newwin(GH, GW, 5, 1);
    box(monster_list, 1, 1);
    keypad(monster_list, TRUE);

    keypad(equipment_list, TRUE);
}

void cleanup_ncurses() {
    delwin(map_win);
    delwin(monster_list);
    delwin(inventory_list);
    delwin(equipment_list);
    endwin();
}

#include <unordered_map>

// Utility function to map string color names to ncurses color constants
int get_color_pair(const std::string& color_name) {
    // Array of color name and ncurses color constant pairs
    static const std::pair<std::string, int> color_map[] = {
        {"BLACK", COLOR_BLACK},
        {"RED", COLOR_RED},
        {"GREEN", COLOR_GREEN},
        {"YELLOW", COLOR_YELLOW},
        {"BLUE", COLOR_BLUE},
        {"MAGENTA", COLOR_MAGENTA},
        {"CYAN", COLOR_CYAN},
        {"WHITE", COLOR_WHITE},
        {"GRAY", COLOR_WHITE},  // Use WHITE for GRAY as ncurses doesn't have a GRAY constant
        {"BROWN", COLOR_YELLOW}, // Use YELLOW for BROWN as ncurses doesn't have a BROWN constant
        {"PURPLE", COLOR_MAGENTA}, // Use MAGENTA for PURPLE
        {"SILVER", COLOR_WHITE} // Use WHITE for SILVER
    };

    // Iterate through the array to find the matching color
    for (const auto& color_pair : color_map) {
        if (color_pair.first == color_name) {
            int color = color_pair.second;
            init_pair(color, color, COLOR_BLACK); // Initialize the color pair
            return color;
        }
    }

    // Default to white if the color is not found
    init_pair(COLOR_WHITE, COLOR_WHITE, COLOR_BLACK);
    return COLOR_WHITE;
}

// General rendering function for entities with color
void render_entity_with_color(WINDOW* win, int y, int x, char symbol, const std::string& color_name) {
    int color_pair = get_color_pair(color_name);

    // Turn on the color attribute
    wattron(win, COLOR_PAIR(color_pair));
    mvwaddch(win, y, x, symbol); // Render the symbol at the specified position
    wattroff(win, COLOR_PAIR(color_pair)); // Turn off the color attribute
}

void draw_ui() {
    mvprintw(0, 0, "Dungeon - Press 'm' for monster list, 'Q' to quit | Current Mode: %d | Fog of War: %d | @ %d, %d", mode, fow, player1.x, player1.y);
    if (mode == 3) {
        mvprintw(2, 0, "Teleop Activated : Move Cursor Around To Target Location [Press g to teleport to coords] [Press r to teleport random]");
    }
    refresh();

    werase(monster_list);
    box(map_win, 0, 0);

    for (int y = 1; y < GH - 1; y++) {
        for (int x = 1; x < GW - 1; x++) {
            char symbol = Grid[y][x];

            if (symbol == '.') {
                render_entity_with_color(map_win, y, x, symbol, "YELLOW"); // Render empty space as a blank character
                continue; // Skip empty spaces
            }
            else if (symbol == '#') {
                render_entity_with_color(map_win, y, x, symbol, "BLUE");
                continue;
            }
            else if (symbol == '@') {
                render_entity_with_color(map_win, y, x, symbol, player1.color); // Render player symbol
                continue;
            }
            // Skip environmental characters or the player symbol
            if (symbol == '<' || symbol == '>' || symbol == ' ' || symbol == '|' || symbol == '-') {  
                // mvwaddch(map_win, y, x, RGrid[y][x]);
                render_entity_with_color(map_win, y, x, symbol, "WHITE");
                continue;
            }
            // Check if the position contains a monster

            bool is_monster = false;
            for (int i = 0; i < monster_count; i++) {
                if (monsterlog[i].x == x && monsterlog[i].y == y && monsterlog[i].alive) {
                    render_entity_with_color(map_win, y, x, monsterlog[i].symbol, monsterlog[i].color);
                    is_monster = true;
                    break;
                }
            }

            // If not a monster, check if the position contains an item
            if (!is_monster) {
                bool is_item = false;
                for (int i = 0; i < (int) itemlog.size(); i++) {
                    if (itemlog[i].x == x && itemlog[i].y == y) {
                        render_entity_with_color(map_win, y, x, itemlog[i].symbol, itemlog[i].color);
                        is_item = true;
                        break;
                    }
                }

                // If not a monster or item, render the default symbol
                if (!is_item) {
                    render_entity_with_color(map_win, y, x, symbol, "WHITE");
                }
            }
        }
        
    }

    wrefresh(map_win);
    
}

void draw_rendered() {
    mvprintw(0, 0, "Dungeon - Press 'm' for monster list, 'Q' to quit | Current Mode: %d | Fog of War: %d", mode, fow);
    refresh();

    werase(monster_list);
    box(map_win, 0, 0);

    for (int y = 1; y < GH - 1; y++) {
        for (int x = 1; x < GW - 1; x++) {
            char symbol = RGrid[y][x];

            if (symbol == '.') {
                render_entity_with_color(map_win, y, x, symbol, "RED"); // Render empty space as a blank character
                continue; // Skip empty spaces
            }
            else if (symbol == '#') {
                render_entity_with_color(map_win, y, x, symbol, "BROWN");
                continue;
            }

            // Skip environmental characters or the player symbol
            if (symbol == '@' || symbol == '<' 
                || symbol == '>' || symbol == ' ' || symbol == '|' || symbol == '-') {  
                // mvwaddch(map_win, y, x, RGrid[y][x]);
                render_entity_with_color(map_win, y, x, symbol, "WHITE");
                continue;
            }
            // Check if the position contains a monster

            bool is_monster = false;
            for (int i = 0; i < monster_count; i++) {
                if (monsterlog[i].x == x && monsterlog[i].y == y && monsterlog[i].alive) {
                    render_entity_with_color(map_win, y, x, monsterlog[i].symbol, monsterlog[i].color);
                    is_monster = true;
                    break;
                }
            }

            // If not a monster, check if the position contains an item
            if (!is_monster) {
                bool is_item = false;
                for (int i = 0; i < (int) itemlog.size(); i++) {
                    if (itemlog[i].x == x && itemlog[i].y == y) {
                        render_entity_with_color(map_win, y, x, itemlog[i].symbol, itemlog[i].color);
                        is_item = true;
                        break;
                    }
                }

                // If not a monster or item, render the default symbol
                if (!is_item) {
                    render_entity_with_color(map_win, y, x, symbol, "WHITE");
                }
            }
        }
    }

    wrefresh(map_win);
}

// <------- GAMESTATE UI --------->
#include "./gamestate_ui.hpp"

// <------- INVENTORY UI --------->
#include "./item_ui.hpp"

// <------- MONSTER UI ----------->
#include "./monster_ui.hpp"

// <------- PLAYER UI ----------->
#include "./player_ui.hpp"

// <------- BATTLE UI ----------->
#include "./battle.hpp"

int handle_input(int ch) {
    mvprintw(1, 0, "Input Detected: %c | %d | Offset = %d | MC: %d | LC: %d | FP @ %d | FT @ %d FC @ %d | EM = %d | IM = %d", 
             ch, ch, scroll_offset, monster_count, live_count, floor_pointer, floor_tracker, floor_counter, equipment_mode, inventory_mode);
    refresh();

    if (mode == 3) { // Item Inspection
        return 0;
    }
    else if (mode == 4) { // Inventory Menu
        return 0; 
    }
    else if (mode == 5) { // Equipment Menu
        return 0;
    }
    else if (mode == 6) { // Target Mode
        return 0;
    }
    else {
        switch (ch) {
            case '7': case 'y': return 8; // Up Left

            case '8': case 'k': return 1; // Up

            case '9': case 'u': return 5; // Up Right

            case '6': case 'l': return 3; // Right

            case '3': case 'n': return 6; // Down Right

            case '2': case 'j': return 2; // Down

            case '1': case 'b': return 7; // Down Left

            case '4': case 'h': return 4; // Left

            case 62: return 9; // >

            case 60: return 10; // <

            case 'f': // Toggle Fog Of War
                if (fow) {
                    fow = 0;
                }
                else {
                    fow = 1;
                }
                return 11; 

            case 'c':
                display_player_details(player1); // Display player details
                break;

            case 'i': case 'x': case 'd': case 'w': case ',': case 'I': // Open Inventory, Expunge Item, Drop Item, Wear Item
                if (inventory_mode == 0) {
                    inventory_mode = 1;

                    if (equipment_mode == 1) {
                        equipment_mode = 0;
                        undraw_equipment(); // Close Equipment Window
                    }

                    if (ch == 'i') {
                        open_inventory_slot(player1.inventory, 0); // Open Inventory Window
                    }
                    else if (ch == ',') { // Pick Up Item | Prompt For Carry Slot | Put Item in Carry Slot
                        item_search(1);
                    }
                    else if (ch == 'x') { // EXPUNGE ITEM
                        open_inventory_slot(player1.inventory, 2); // Open Inventory Window
                    }
                    else if (ch == 'd') { // DROP ITEM
                        int slot = open_inventory_slot(player1.inventory, 3); // Open Inventory Window
                        if (slot >= 0 && slot <= 9) {
                            int status = player1.dropItem(slot, player1.x, player1.y);
                            if (status) {
                                mvprintw(3, 0, "Item dropped from slot %d", slot);
                            } else {
                                mvprintw(2, 0, "Failed to drop item. Slot %d is empty.", slot);
                            }
                        }
                    }
                    else if (ch == 'w') { // WEAR ITEM 
                        int slot = open_inventory_slot(player1.inventory, 4); // Open Inventory Window
                        if (slot >= 0 && slot <= 9) {
                            int status = player1.equipItem(*player1.inventory[slot], slot);
                            if (status) {
                                mvprintw(3, 0, "Item equipped from slot %d", slot);
                            } else {
                                mvprintw(2, 0, "Failed to equip item. Slot %d is empty.", slot);
                            }
                        }
                    }
                    else if (ch == 'I') {
                        int slot = open_inventory_slot(player1.inventory, 5); // Open Inventory Window
                        if (player1.inventory.count(slot) == 0 || player1.inventory[slot] == nullptr) {
                            mvprintw(2, 0, "No item. Slot %d is empty.", slot);
                        } else {
                            mvprintw(2, 0, "Slot %d contains an item: %s", slot, player1.inventory[slot]->name.c_str());

                            if (player1.inventory[slot]->is_default) {
                                mvprintw(3, 0, "Item is default. No description available.");
                            } else {
                                display_item_details(*player1.inventory[slot]); // Display item description
                            }
                            
                        }
                    }
                }
                else if (inventory_mode == 1) {
                    inventory_mode = 0;
                    undraw_inventory(); // Close Inventory Window
                }
                break;
            
            case 'e': case 't':
                if (equipment_mode == 0) {
                    equipment_mode = 1;
                    if (inventory_mode == 1) {
                        inventory_mode = 0;
                        undraw_inventory(); // Close Inventory Window
                    }

                    if (ch =='e') {  // Open Equipment Window
                        open_equipment_slot(player1.equipment, 0); // Open Equipment Window
                    }
                    else if (ch == 't') { // Take Item Off
                        char slot = open_equipment_slot(player1.equipment, 1); // Open Equipment Window
                        player1.unequipItem(slot); // Unequip item from the specified slot
                    }
                    // As of 4/26/25 Closing needs a manual equipment mode off.
                    equipment_mode = 0; // Reset the mode
                }
                else if (equipment_mode == 1){
                    equipment_mode = 0;
                    undraw_equipment(); // Close Equipment Window
                }
                break;
            // <------- MODE SWITCHES -------->
            // 0 Standard | 1 Monster List | 2 Teleop | 3 Inspect Item | 4 Inventory | 5 Equipment | 6 Target Mode
            case 'g': // Toggle Teleop 
                if (mode == 2) {
                    mode = 0;
                }
                else {
                    mode = 2;
                }
                return 12; 
            
            case 'm': // Monster List
                if (monster_list_mode == 0) {
                    monster_list_mode = 1;
                    draw_monster_list(); // Open Monster List Window
                }
                else {
                    monster_list_mode = 0;
                    undraw_monster_list(); // Close Monster List Window
                };
                break;

            case 'r': // Teleport Randomly
                if (mode == 2) {
                    mode = 0;
                }
                return 13;
            
            case 'L':
                if (ch == 'L' && mode == 0) { // Look at a monster
                    int target_x = player1.x;
                    int target_y = player1.y;

                    mvprintw(2, 0, "Targeting Mode: Use arrow keys to move cursor, 't' to select, ESC to cancel.");
                    refresh();

                    while (true) {
                        werase(map_win); // Clear the map window
                        draw_ui(); // Redraw the UI
                        mvwaddch(map_win, target_y, target_x, 'O' | A_BOLD); // Display 'O' at the target position
                        wrefresh(map_win);

                        mvprintw(3, 0, "Targeting @ %d, %d", target_x, target_y);
                        refresh();

                        int input = wgetch(map_win);
                        switch (input) {
                            case KEY_UP:
                                if (target_y > 0) target_y--;
                                break;
                            case KEY_DOWN:
                                if (target_y < GH - 1) target_y++;
                                break;
                            case KEY_LEFT:
                                if (target_x > 0) target_x--;
                                break;
                            case KEY_RIGHT:
                                if (target_x < GW - 1) target_x++;
                                break;
                            case 't': { // Select target
                                bool found_monster = false;
                                for (int i = 0; i < monster_count; i++) {
                                    if (monsterlog[i].x == target_x && monsterlog[i].y == target_y && monsterlog[i].alive) {
                                        display_monster_details(monsterlog[i]); // Display monster details
                                        found_monster = true;
                                        break;
                                    }
                                }
                                if (!found_monster) {
                                    mvprintw(4, 0, "No monster at the selected location.");
                                    refresh();
                                }
                                mode = 0; // Exit targeting mode
                                return 0;
                            }
                            case 27: // ESC to cancel
                                mode = 0; // Exit targeting mode
                                mvprintw(2, 0, "Targeting Mode Aborted.");
                                refresh();
                                return 0;
                        }
                    }
                }
                break;
            
        
        }  
    }

    return 0;
}