#pragma once
#include "ascii_gen_item.hpp"

void undraw_inventory() {
    werase(inventory_list);
    wrefresh(inventory_list);
    refresh();
}

int open_inventory_slot(const std::map<int, Item*>& inventory, int toggler) {
    const char* msg_header;
    const char* msg_footer;
    if (toggler == 1) {
        msg_header = "Insert Item In slot (0-9):";
        msg_footer = "UP/DOWN to Scroll, 'ENTER' TO SELECT";
    } else if (toggler == 2) {
        msg_header = "Expunge Item In slot (0-9):";
        msg_footer = "UP/DOWN to Scroll, 'ENTER' TO SELECT";
    } else if (toggler == 3) {
        msg_header = "Drop Item In slot (0-9):";
        msg_footer = "UP/DOWN to Scroll, 'ENTER' TO SELECT";
    } else if (toggler == 4) {
        msg_header = "Wear Item In slot (0-9):";
        msg_footer = "UP/DOWN to Scroll, 'ENTER' TO SELECT";
    } else {
        msg_header = "INVENTORY:";
        msg_footer = "Close Inventory Window? (ESC to exit)";
    }
    int box_height = 15; // Adjust height to fit inventory display
    int box_width = 40;  // Adjust width to fit inventory display
    int starty = 8;
    //int starty = 1;
    int startx = 2;

    inventory_list = newwin(box_height, box_width, starty, startx);
    keypad(inventory_list, TRUE);

    int selected_slot = 0; // Start with the first slot selected
    int on = 1;
    werase(inventory_list);
    box(inventory_list, 0, 0);

    while (on) {
        box(inventory_list, 0, 0);
        mvwprintw(inventory_list, 1, 2, "%s", msg_header);

        // Display inventory slots
        int line = 2;
        for (int i = 0; i < 10; i++) {
            std::string item_name = inventory.count(i) ? inventory.at(i)->name : "";
            if (toggler >= 1) {
                if (i == selected_slot) {
                    mvwprintw(inventory_list, line++, 2, "[ x ] %d: %s", i, item_name.c_str());
                } else {
                    mvwprintw(inventory_list, line++, 2, "[   ] %d: %s", i, item_name.c_str());
                }
            } else {
                mvwprintw(inventory_list, line++, 2, "%d: %s", i, item_name.c_str());
            }
        }
        
        mvwprintw(inventory_list, 13, 2, "%s", msg_footer);
        wrefresh(inventory_list);

        if (toggler >= 1) {
            int ch = wgetch(inventory_list);
            switch (ch) {
                case KEY_UP: // Move selection up
                    if (selected_slot > 0) {
                        selected_slot--;
                    }
                    //werase(inventory_list);
                    break;
                case KEY_DOWN: // Move selection down
                    if (selected_slot < 9) {
                        selected_slot++;
                    }
                    //werase(inventory_list);
                    break;
                case 10: // Enter key to select the slot
                    on = 0;
                    break;
                case 27: // ESC key to cancel
                    on = 0;
                    return -1; // Return -1 to indicate cancellation
                    break;
            }
        } else if (toggler == 0) {
            int ch = wgetch(inventory_list);
            switch (ch) {
                case 27: // ESC key to cancel
                    on = 0;
                    break;
            }
            break;
        }
    }

    undraw_inventory();
    inventory_mode = 0; // Reset the mode
    
    return selected_slot; // Return the selected slot
}

void item_search(int mode){
    for (int i = 0; i < (int)itemlog.size(); i++) {
        if (itemlog[i].x == player1.x && itemlog[i].y == player1.y) {
            int slot = open_inventory_slot(player1.inventory, mode);
            if (slot >= 0 && slot <= 9) {
                if (player1.pickupItem(slot, itemlog[i])) {
                    itemlog[i].x = -1;
                    itemlog[i].y = -1;
                    mvprintw(2, 0, "Item picked up and placed in slot %d.", slot);
                } else {
                    mvprintw(2, 0, "Failed to pick up item. Slot %d is occupied.", slot);
                }
            }
            break;
        }
    }
}

void display_item_details(Item item) {
    int box_height = 15;
    int box_width = 50;
    int starty = 8;
    int startx = 2;

    // Create popup window
    WINDOW* detail_win = newwin(box_height, box_width, starty, startx);
    WINDOW* detail_pad = newpad(100, 100);
    keypad(detail_win, TRUE);
    keypad(detail_pad, TRUE);

    int pad_y = 0; 
    int pad_x = 0;

    werase(detail_pad);

    int line = 0;
    int max_width = 0; // Track the maximum width of the content

    // Display ASCII art for the item type
    std::string ascii_art = get_ascii_art(item.type);
    std::istringstream art_stream(ascii_art);
    std::string art_line;
    while (std::getline(art_stream, art_line)) {
        mvwprintw(detail_pad, line++, 0, "%s", art_line.c_str());
        max_width = std::max(max_width, (int)art_line.length());
    }
    line++; // Add a blank line after the ASCII art

    // Populate the pad with item details
    mvwprintw(detail_pad, line++, 0, "%d Item Name: %s", item.itemID, item.name.c_str());
    max_width = std::max(max_width, (int)item.name.length() + 11); // Up date max_width

    std::istringstream desc_stream(item.desc);
    std::string desc_line;
    mvwprintw(detail_pad, line++, 0, "Description:");
    while (std::getline(desc_stream, desc_line)) {
        mvwprintw(detail_pad, line++, 2, "%s", desc_line.c_str());
        max_width = std::max(max_width, (int)desc_line.length() + 2); // Update max_width
    }

    mvwprintw(detail_pad, line++, 0, "Type: %s", item.type.c_str());
    max_width = std::max(max_width, (int)item.type.length() + 6);

    mvwprintw(detail_pad, line++, 0, "Color: %s", item.color.c_str());
    max_width = std::max(max_width, (int)item.color.length() + 7);

    mvwprintw(detail_pad, line++, 0, "Weight: %d", item.weight);
    mvwprintw(detail_pad, line++, 0, "Hit Bonus: %d", item.hit_bonus);
    mvwprintw(detail_pad, line++, 0, "Damage Bonus: %d", item.damage_bonus);
    mvwprintw(detail_pad, line++, 0, "Dodge Bonus: %d", item.dodge_bonus);
    mvwprintw(detail_pad, line++, 0, "Defense Bonus: %d", item.defense_bonus);
    mvwprintw(detail_pad, line++, 0, "Speed Bonus: %d", item.speed_bonus);
    mvwprintw(detail_pad, line++, 0, "Attribute Bonus: %d", item.attribute_bonus);
    mvwprintw(detail_pad, line++, 0, "Value: %d", item.value);
    mvwprintw(detail_pad, line++, 0, "Artifact: %s", item.artifact ? "Yes" : "No");
    mvwprintw(detail_pad, line++, 0, "Rarity: %d", item.rarity);

    int max_y = line; // Track the maximum y value (number of lines written)

    // Initial display of the pad

    box(detail_win, 0, 0);
    wrefresh(detail_win);
    prefresh(detail_pad, pad_y, pad_x, starty + 1, startx + 1, starty + box_height - 2, startx + box_width - 2);

    int ch;
    bool viewing = true;

    // Handle scrolling
    while (viewing) {
        prefresh(detail_pad, pad_y, pad_x, starty + 1, startx + 1, starty + box_height - 2, startx + box_width - 2);
        ch = wgetch(detail_win);
        switch (ch) {
            case KEY_UP:
                if (pad_y > 0) pad_y--; // Prevent scrolling above the top
                break;
            case KEY_DOWN:
                if (pad_y < max_y - box_height + 2) pad_y++; // Prevent scrolling below the bottom
                break;
            case KEY_LEFT:
                if (pad_x > 0) pad_x--; // Prevent scrolling left of the content
                break;
            case KEY_RIGHT:
                if (pad_x < max_width - box_width + 2) pad_x++; // Prevent scrolling right of the content
                break;
            case 27: // ESC
                viewing = false;
                break;
        }
    }

    // Clean up windows
    werase(detail_win);
    wrefresh(detail_win);
    delwin(detail_pad);
    delwin(detail_win);
}

void undraw_equipment() {
    werase(equipment_list);
    wrefresh(equipment_list);
    refresh();
}

int open_equipment_slot(const std::map<char, Item*>& equipment, int toggler) {
    const char* msg_header;
    const char* msg_footer;
    if (toggler == 1) {
        msg_header = "Select equipment slot (a-l):";
        msg_footer = "k UP | j DOWN, 'm' TO SELECT";
    } else {
        msg_header = "EQUIPMENT:";
        msg_footer = "Close Equipment Window? (y/n)";
    }
    int box_height = 17; // Adjust height to fit equipment display
    int box_width = 40;  // Adjust width to fit equipment display
    int starty = 8;
    //int starty = 1;
    int startx = 2;

    equipment_list = newwin(box_height, box_width, starty, startx);
    keypad(equipment_list, TRUE);

    int selected_slot_index = 0; // Start with the first slot selected
    const std::string equipment_slots = "abcdefghijklm"; // Equipment slots a-l
    int on = 1;
    werase(equipment_list);
    box(equipment_list, 0, 0);

    while (on) {
        box(equipment_list, 0, 0);
        mvwprintw(equipment_list, 1, 2, "%s", msg_header);

        // Display equipment slots
        int line = 2;
        for (int i = 0; i < (int)equipment_slots.size(); i++) {
            char slot = equipment_slots[i];
            std::string item_name;
            if (equipment.count(slot)) {
                item_name = equipment.at(slot)->name;
            } else {
                item_name = "";
            }
            if (toggler >= 1) {
                if (i == selected_slot_index) {
                    mvwprintw(equipment_list, line++, 2, "[ x ] %c: %s", slot, item_name.c_str());
                } else {
                    mvwprintw(equipment_list, line++, 2, "[   ] %c: %s", slot, item_name.c_str());
                }
            } else {
                mvwprintw(equipment_list, line++, 2, "%c: %s", slot, item_name.c_str());
            }
        }

        mvwprintw(equipment_list, 14, 2, "%s", msg_footer);
        wrefresh(equipment_list);

        if (toggler >= 1) {
            int ch = wgetch(equipment_list);
            switch (ch) {
                case KEY_UP: // Move selection up
                    if (selected_slot_index > 0) {
                        selected_slot_index--;
                    }
                    break;
                case KEY_DOWN: // Move selection down
                    if (selected_slot_index < (int)equipment_slots.size() - 1) {
                        selected_slot_index++;
                    }
                    break;
                case 10: // Enter key to select the slot
                    on = 0;
                    break;
                case 27: // ESC key to cancel
                    on = 0;
                    return -1;
                    break;
            }
        } else if (toggler == 0) {
            int ch = wgetch(equipment_list);
            switch (ch) {
                case 27: // ESC key to cancel
                    on = 0;
                    break;
            }
            break;
        }
    }

    if (toggler >= 1) { // If toggler = 1, Undraw Window
        undraw_equipment();
        inventory_mode = 0; // Reset the mode
    }

    return selected_slot_index < (int)equipment_slots.size() ? equipment_slots[selected_slot_index] : -1; // Return the selected slot
}

// void equip_item(int mode) {
//     for (int i = 0; i < (int)itemlog.size(); i++) {
//         if (itemlog[i].x == player1.x && itemlog[i].y == player1.y) {
//             int slot = open_equipment_slot(player1.equipment, mode);
//             if (slot >= 'a' && slot <= 'l') {
//                 if (player1.equipItem(slot, itemlog[i])) {
//                     itemlog[i].x = -1;
//                     itemlog[i].y = -1;
//                     mvprintw(2, 0, "Item equipped in slot %c.", slot);
//                 } else {
//                     mvprintw(2, 0, "Failed to equip item in slot %c.", slot);
//                 }
//             }
//             break;
//         }
//     }
// }