void displayMonsterInfo(WINDOW* info_win, Monster* monster) {
    werase(info_win); // Clear the info window
    box(info_win, 0, 0);
    // Handle monster name wrapping if it exceeds the window width
    int max_name_width = getmaxx(info_win) - 2; // Account for borders
    std::string name = monster->name;
    int line_offset = 1; // Start printing from the first line
    while (!name.empty()) {
        std::string line = name.substr(0, max_name_width);
        mvwprintw(info_win, line_offset++, 1, "%s", line.c_str());
        name = name.substr(line.length());
    }

    mvwprintw(info_win, line_offset++, 1, "HP: %d", monster->getEffectiveHP());
    mvwprintw(info_win, line_offset++, 1, "Speed: %d", monster->getEffectiveSpeed());
    mvwprintw(info_win, line_offset++, 1, "Damage: %d", monster->getEffectiveDamage());
    wrefresh(info_win);
}

void openInspectPopup(Player* player, Monster* monster) {
    // Create a pop-up window
    int popup_height = 7;
    int popup_width = 50;
    int popup_starty = (GH - popup_height) / 2; // Center vertically
    int popup_startx = (GW - popup_width) / 2; // Center horizontally
    WINDOW* popup_win = newwin(popup_height, popup_width, popup_starty, popup_startx);
    keypad(popup_win, TRUE); // Enable keypad input for the pop-up window
    box(popup_win, 0, 0);
    mvwprintw(popup_win, 1, 2, "Inspect Options:");

    // Create subwindows for the three options
    WINDOW* inspect_player_win = subwin(popup_win, 3, 12, popup_starty + 2, popup_startx + 2);
    WINDOW* inspect_monster_win = subwin(popup_win, 3, 12, popup_starty + 2, popup_startx + 16);
    WINDOW* inspect_items_win = subwin(popup_win, 3, 12, popup_starty + 2, popup_startx + 30);
    WINDOW* inspect_options[] = {inspect_player_win, inspect_monster_win, inspect_items_win};
    const char* inspect_labels[] = {"PLAYER", "MONSTER", "ITEMS"};
    int inspect_selected = 0;

    // Function to refresh the pop-up options
    auto refreshPopupOptions = [&]() {
        for (int i = 0; i < 3; ++i) {
            werase(inspect_options[i]); // Clear the option window
            if (i == inspect_selected) {
                wattron(inspect_options[i], COLOR_PAIR(1)); // Highlight the selected option
            }
            box(inspect_options[i], 0, 0); // Draw a box around the option
            mvwprintw(inspect_options[i], 1, 1, inspect_labels[i]); // Display the label
            if (i == inspect_selected) {
                wattroff(inspect_options[i], COLOR_PAIR(1)); // Remove the highlight
            }
            wrefresh(inspect_options[i]); // Refresh the option window
        }
        wrefresh(popup_win); // Ensure the popup window is refreshed
    };

    refreshPopupOptions();
    wrefresh(popup_win);

    // Handle input for the pop-up window
    int popup_choice = -1;
    while (popup_choice == -1) {
        int popup_ch = wgetch(popup_win);
        switch (popup_ch) {
            case KEY_LEFT:
                inspect_selected = (inspect_selected - 1 + 3) % 3; // Move left
                refreshPopupOptions();
                wrefresh(popup_win); // Ensure the main popup window is refreshed
                break;
            case KEY_RIGHT:
                inspect_selected = (inspect_selected + 1) % 3; // Move right
                refreshPopupOptions();
                wrefresh(popup_win); // Ensure the main popup window is refreshed
                break;
            case '\n': // Enter key
                popup_choice = inspect_selected;
                break;
            case 27: // ESC to exit the pop-up
                popup_choice = -1;
                break;
        }
    }

    // Perform actions based on the selected option
    if (popup_choice == 0) {
        display_player_details(*player); // Inspect the player
    } else if (popup_choice == 1) {
        display_monster_details(*monster); // Inspect the monster
    } else if (popup_choice == 2) {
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

    // Cleanup the pop-up window
    werase(popup_win);
    wrefresh(popup_win);
    delwin(inspect_player_win);
    delwin(inspect_monster_win);
    delwin(inspect_items_win);
    delwin(popup_win);
}

void openEquipmentPopup(Player* player) {
    // Create a pop-up window
    int popup_height = 7;
    int popup_width = 30;
    int popup_starty = (GH - popup_height) / 2; // Center vertically
    int popup_startx = (GW - popup_width) / 2; // Center horizontally
    WINDOW* popup_win = newwin(popup_height, popup_width, popup_starty, popup_startx);
    keypad(popup_win, TRUE); // Enable keypad input for the pop-up window
    box(popup_win, 0, 0);
    mvwprintw(popup_win, 1, 2, "Inspect Options:");

    // Create subwindows for the two options
    WINDOW* inspect_equip_win = subwin(popup_win, 3, 12, popup_starty + 2, popup_startx + 2);
    WINDOW* inspect_inv_win = subwin(popup_win, 3, 12, popup_starty + 2, popup_startx + 16);
    WINDOW* inspect_options[] = {inspect_equip_win, inspect_inv_win};
    const char* inspect_labels[] = {"INV", "EQUIPPED"};
    int inspect_selected = 0;

    // Function to refresh the pop-up options
    auto refreshPopupOptions = [&]() {
        for (int i = 0; i < 2; ++i) {
            werase(inspect_options[i]); // Clear the option window
            if (i == inspect_selected) {
                wattron(inspect_options[i], COLOR_PAIR(3)); // Highlight the selected option
            }
            box(inspect_options[i], 0, 0); // Draw a box around the option
            mvwprintw(inspect_options[i], 1, 1, inspect_labels[i]); // Display the label
            if (i == inspect_selected) {
                wattroff(inspect_options[i], COLOR_PAIR(3)); // Remove the highlight
            }
            wrefresh(inspect_options[i]); // Refresh the option window
        }
        wrefresh(popup_win); // Ensure the popup window is refreshed
    };

    refreshPopupOptions();
    wrefresh(popup_win);

    // Handle input for the pop-up window
    int popup_choice = -1;
    while (popup_choice == -1) {
        int popup_ch = wgetch(popup_win);
        switch (popup_ch) {
            case KEY_LEFT:
                inspect_selected = (inspect_selected - 1 + 2) % 2; // Move left
                refreshPopupOptions();
                wrefresh(popup_win); // Ensure the main popup window is refreshed
                break;
            case KEY_RIGHT:
                inspect_selected = (inspect_selected + 1) % 2; // Move right
                refreshPopupOptions();
                wrefresh(popup_win); // Ensure the main popup window is refreshed
                break;
            case '\n': // Enter key
                popup_choice = inspect_selected;
                break;
            case 27: // ESC to exit the pop-up
                popup_choice = -1;
                break;
        }
    }

    // Perform actions based on the selected option
    if (popup_choice == 0) {
        int slot = open_inventory_slot(player1.inventory, 4); // Open Inventory Window
        if (slot >= 0 && slot <= 9) {
            int status = player1.equipItem(*player1.inventory[slot], slot);
            if (status) {
                mvprintw(3, 0, "Item equipped from slot %d", slot);
            } else {
                mvprintw(2, 0, "Failed to equip item. Slot %d is empty.", slot);
            }
        }
    } else if (popup_choice == 1) {
        char slot = open_equipment_slot(player1.equipment, 1); // Open Equipment Window 1
        player1.unequipItem(slot); // Unequip item from the specified slot
    }

    // Cleanup the pop-up window
    werase(popup_win);
    wrefresh(popup_win);
    delwin(inspect_equip_win);
    delwin(inspect_inv_win);
    delwin(popup_win);
}


void turnBasedBattle(Player* player, Monster* monster) {
    int starty = 5; // Start just below the top border
    int startx = 1; // Start just inside the left border

    // <--------- PRELIMINARY STAT CHECK ---------->
    monster->updateEffectiveStats(); // Update monster stats
    player->updateEffectiveStats(); // Update player stats

    WINDOW* battle_win = newwin(GH, GW, starty, startx); // Use GH and GW for window size
    box(battle_win, 0, 0);
    keypad(battle_win, TRUE);

    int msg_win_height = 6; // Height of the message window
    int msg_win_width = GW - 10; // Width of the message window
    int msg_win_starty = GH - msg_win_height - 1; // Position it a little above the bottom
    int msg_win_startx = (GW - msg_win_width) / 2; // Center it horizontally

    WINDOW* msg_win = subwin(battle_win, msg_win_height, msg_win_width, msg_win_starty + starty, msg_win_startx + startx);
    box(msg_win, 0, 0);
    wrefresh(msg_win);

    // Dynamically calculate the height and width of the info window based on the monster's name length
    int name_length = monster->name.length();
    int info_win_height = std::max(GH - msg_win_height - 5, 5 + (name_length / (GW / 2 - 22))); // Ensure a minimum height
    int info_win_width = std::max(GW / 2 - 20, 20 + (name_length / 5)); // Ensure a minimum width
    int info_win_starty = starty + 1; // Align with the top of battle_win
    int info_win_startx = GW - info_win_width - 1; // Position to the right of the ASCII art

    WINDOW* info_win = subwin(battle_win, info_win_height, info_win_width, info_win_starty, info_win_startx);
    // Call the method at the placeholder
    displayMonsterInfo(info_win, monster);

    // Create a pad for the battle interface (including ASCII art)
    WINDOW* battle_pad = newpad(100, 100); // Create a pad for scrolling

    // Generate ASCII art for the monster based on its traits
    int trait_sum = monster->traits[3] + 2 * monster->traits[2] + 4 * monster->traits[1] + 8 * monster->traits[0];
    std::string ascii_art = get_monster_ascii(trait_sum);
    std::istringstream art_stream(ascii_art);
    std::string art_line;
    int line = 1; // Start drawing below the top border of the pad
    int max_width = 0;

    // Populate the battle_pad with ASCII art
    while (std::getline(art_stream, art_line)) {
        mvwprintw(battle_pad, line++, 2, "%s", art_line.c_str());
        max_width = std::max(max_width, (int)art_line.length());
    }
    int max_y = line; // Track the maximum y value (number of lines written)

    int pad_y = 0; // Initial vertical scroll position
    int pad_x = 0; // Initial horizontal scroll position

    int status = 1; // Battle status
    while (status) {
        // Display options for the player
        mvwprintw(msg_win, 1, 2, "Choose an action:");

        // Create small boxes for each option using subwindows and box()
        WINDOW* attack_win = subwin(msg_win, 3, 9, msg_win_starty + 2 + starty, msg_win_startx + 2 + startx);
        WINDOW* defend_win = subwin(msg_win, 3, 9, msg_win_starty + 2 + starty, msg_win_startx + 12 + startx);
        WINDOW* dodge_win = subwin(msg_win, 3, 9, msg_win_starty + 2 + starty, msg_win_startx + 22 + startx);
        WINDOW* run_win = subwin(msg_win, 3, 9, msg_win_starty + 2 + starty, msg_win_startx + 32 + startx);
        WINDOW* inspect_win = subwin(msg_win, 3, 9, msg_win_starty + 2 + starty, msg_win_startx + 42 + startx);
        WINDOW* items_win = subwin(msg_win, 3, 9, msg_win_starty + 2 + starty, msg_win_startx + 52 + startx);
        WINDOW* options[] = {attack_win, defend_win, dodge_win, run_win, inspect_win, items_win};
        const char* labels[] = {"ATTACK", "DEFEND", "DODGE", "RUN", "INSPECT", "ITEMS"};
        int num_options = 6; // Update the number of options
        int selected = 0;

        // Function to refresh all option windows
        auto refreshOptions = [&]() {
            werase(msg_win); // Clear the message window
            mvwprintw(msg_win, 1, 2, "Choose an action:"); // Display the action prompt
        
            // Dynamically calculate the visible range of options
            int visible_start = selected / 6 * 6; // Start of the visible range (group of 6 options)
            int visible_end = std::min(visible_start + 6, num_options); // End of the visible range
        
            for (int i = visible_start; i < visible_end; ++i) {
                if (i == selected) {
                    wattron(options[i], COLOR_PAIR(3)); // Highlight the selected option
                }
                box(options[i], 0, 0); // Draw a box around the option
                mvwprintw(options[i], 1, 1, labels[i]); // Display the label for the option
                if (i == selected) {
                    wattroff(options[i], COLOR_PAIR(3)); // Remove the highlight
                }
                wrefresh(options[i]); // Refresh the option window
            }
        
            box(msg_win, 0, 0); // Redraw the message window border
            wrefresh(msg_win); // Refresh the message window
        };
        
        refreshOptions();
        box(msg_win, 0, 0);
        wrefresh(msg_win);
        wrefresh(battle_win);

        // Display the initial portion of the pad
        prefresh(battle_pad, pad_y, pad_x, starty + 1, startx + 1, GH - 3, GW - info_win_width - 2);

        // <------------------- PLAYER INPUT ------------------->
        int player_choice = -1;
        int monster_choice = rand() % 2; // Monster randomly chooses Attack (0) or Defend (1)

        while (player_choice == -1) {
            int ch = wgetch(battle_win); // Get player's input
            int alt_opts = 0;
            switch (ch) {
                case KEY_LEFT:
                    selected = (selected - 1 + num_options) % num_options; // Move left
                    break;
                case KEY_RIGHT:
                    selected = (selected + 1) % num_options; // Move right
                    break;
                case '\n': // Enter key
                    if (selected == 4) { // Inspect option
                        openInspectPopup(player, monster); // Open inspect pop-up
                        alt_opts = 1; // Set flag to redraw the screen
                    }
                    else if (selected == 5) {
                        openEquipmentPopup(player); // Open equipment pop-up
                        alt_opts = 1;
                    }
                    else {
                        mvwprintw(msg_win, 1, 2, "Player chose to %s.", labels[selected]);
                        wrefresh(msg_win);
                        player_choice = selected;
                    }
                    break;
                case 'w': // Scroll up
                    if (pad_y > 0) pad_y--;
                    break;
                case 's': // Scroll down
                    if (pad_y < max_y - (GH - msg_win_height - 2)) pad_y++;
                    break;
                case 'a': // Scroll left
                    if (pad_x > 0) pad_x--;
                    break;
                case 'd': // Scroll right
                    if (pad_x < max_width - (GW - info_win_width - 4)) pad_x++;
                    break;
                case 27: // ESC to exit
                    status = 0;
                    break;
                default:
                    break;
            }

            if (ch == 'w' || ch == 's' || ch == 'a' || ch == 'd') {
                // Refresh the pad with updated scroll positions
                prefresh(battle_pad, pad_y, pad_x, starty + 1, startx + 1, GH - 3, GW - info_win_width - 2);
            }

            if (alt_opts) {
                // Redraw the screen after exiting display_monster_details
                werase(battle_win);
                box(battle_win, 0, 0);
                wrefresh(battle_win);

                prefresh(battle_pad, pad_y, pad_x, starty + 1, startx + 1, GH - 3, GW - info_win_width - 2);
                mvwprintw(msg_win, 1, 2, "Choose an action:");
                box(msg_win, 0, 0);

                displayMonsterInfo(info_win, monster); // Refresh monster info window
            }

            wrefresh(msg_win);

            refreshOptions();
        }

        // Refresh the pad with updated scroll positions
        prefresh(battle_pad, pad_y, pad_x, starty + 1, startx + 1, GH - 3, GW - info_win_width - 2);

        // Clear the option windows after selection
        for (int i = 0; i < num_options; ++i) {
            werase(options[i]);
            wrefresh(options[i]);
            delwin(options[i]);
        }

        // <------------------ BATTLE EXECUTION ------------------->
        // STAT CHECKS
        int player_hp = player->getEffectiveHP();
        int monster_hp = monster->getEffectiveHP();
        int player_damage = 0;
        int monster_damage = 0;

        // <----------- PRINTS --------------->
        // <------------ PLAYER ATTACKING --------------->
        if (player_choice == 0) {
            player_damage = player->getEffectiveDamage();
            mvwprintw(msg_win, 1, 2, "Player attacks Monster for %d damage!", player_damage);
            wrefresh(msg_win);

            sleep (1);
            if (monster_choice == 1) { // Monster defends
                mvwprintw(msg_win, 2, 2, "Monster is defending against the attack! Reduced damage by half.");
                player_damage /= 2; // Reduce damage by half
            } 
            else if (monster_choice == 0) { // Monster attacks
                monster_damage = monster->getEffectiveDamage();
                mvwprintw(msg_win, 2, 2, "Monster attacks Player for %d damage!", monster_damage);
            } 
        }
        // <------------ PLAYER DEFENDING --------------->
        else if (player_choice == 1) {
            mvwprintw(msg_win, 1, 2, "Player is defending! Attacks are reduced by half.");
            wrefresh(msg_win);

            sleep(1);
            if (monster_choice == 0) { // Monster attacks
                monster_damage = monster->getEffectiveDamage();
                mvwprintw(msg_win, 2, 2, "Monster attacks Player for %d damage!", monster_damage);
                monster_damage /= 2; // Reduce monster's damage by half
            } else {
                mvwprintw(msg_win, 2, 2, "Monster is defending! You stare at each other.");
            }
            
        }
        // <------------- PLAYER DODGING --------------->
        else if (player_choice == 2) {
            mvwprintw(msg_win, 1, 2, "Player attempts to dodge!");
            wrefresh(msg_win);
            // Roll For Dodge
            Dice player_dice(player->getEffectiveSpeed(), 1, 2);
            Dice monster_dice(monster->getEffectiveSpeed(), 1, 2);
            int player_roll = player_dice.roll();
            int monster_roll = monster_dice.roll();

            sleep(1);
            if (monster_choice == 0 && player_roll > monster_roll) { // Monster attacks
                mvwprintw(msg_win, 2, 2, "Player swiftly rolls to the side!");
                wrefresh(msg_win);
                sleep(1);
                mvwprintw(msg_win, 3, 2, "Monster misses it's attack!");
            } 
            else if (monster_choice == 0 && player_roll <= monster_roll) { // Monster attacks
                monster_damage = monster->getEffectiveDamage();
                mvwprintw(msg_win, 2, 2, "Player trips and sprains an ankle!");
                wrefresh(msg_win);
                sleep(1);
                mvwprintw(msg_win, 3, 2, "Monster attacks Player for %d damage!", monster_damage);
            }

            if (monster_choice == 1) {
                mvwprintw(msg_win, 3, 2, "Monster is defending! It stares as you roll around in a circle.");
            }
        }
        // <------------- PLAYER RUNNING --------------->
        else if (player_choice == 3) {
            mvwprintw(msg_win, 1, 2, "Attempting to run away!");
            wrefresh(msg_win);

            // CALCULATE EFFECTIVE SPEED
            int effective_speed = player->getEffectiveSpeed() * (player->getEffectiveHP() / (float)player->getEffectiveHP());
            Dice player_dice(0, 1, effective_speed);
            Dice monster_dice(0, 1, monster->getEffectiveSpeed());
            int player_roll = player_dice.roll();
            int monster_roll = monster_dice.roll();
            // <-------------- SLEEP CHECK -------------->
            sleep(1);
            // <-------------- SLEEP CHECK -------------->
            if (player_roll > monster_roll) {
                mvwprintw(msg_win, 2, 2, "Player successfully runs away!");
                mvwprintw(msg_win, 3, 2, "Monster is too slow to catch up!");
                sleep(1);
                break;
            }
            else {
                mvwprintw(msg_win, 2, 2, "Player trips and smashes their face on the ground!");
                wrefresh(msg_win);
                sleep(1); // Pause for a moment to show the result

                if (monster_choice == 0) {
                    monster_damage = monster->getEffectiveDamage();
                    mvwprintw(msg_win, 3, 2, "Monster attacks Player for %d damage!", monster_damage);
                }
                else {
                    mvwprintw(msg_win, 3, 2, "Monster watches as the player trips over themselves");
                }
            }
        }

        // <------------ STAT UPDATE -------------->
        player->setEffectiveHP(player_hp - monster_damage); // Update player HP
        if (player->getEffectiveHP() <= player->hp) {
            player->hp = player->getEffectiveHP(); // Update player HP
        }
        monster->setEffectiveHP(monster_hp - player_damage); // Update monster HP
        if (monster->getEffectiveHP() <= monster->hp) {
            monster->hp = monster->getEffectiveHP(); // Update monster HP
        }
        // <--------- MESSAGE OUTPUT ---------->
        wrefresh(msg_win);
        sleep(1); // Pause for a moment to show the result

        // <--------- UPDATE MONSTER INFO WINDOW ---------->
        displayMonsterInfo(info_win, monster);

        // Check if the player is defeated
        if (player->getEffectiveHP() <= 0) {
            player->alive = 0;
            mvwprintw(msg_win, 4, 2, "Player is defeated!");
            wrefresh(msg_win);
            status = 0;
        }

        // Check if the monster is defeated
        if (monster->getEffectiveHP() <= 0) {
            monster->alive = 0;
            mvwprintw(msg_win, 4, 2, "Monster is defeated!");
            wrefresh(msg_win);
            status = 0;
        } 

        displayMonsterInfo(info_win, monster);
        // <--------- MESSAGE OUTPUT ---------->
        wrefresh(msg_win);
        sleep(1); // Pause for a moment to show the result

        // <--------- CLEAR MESSAGE WINDOW ---------->
        werase(msg_win);
        wrefresh(msg_win);
        wrefresh(battle_win); // Refresh the battle window to show the updated state
    }

    // <--------- CLEANUP ---------->

    werase(info_win);
    wrefresh(info_win);
    delwin(info_win);

    werase(msg_win);
    wrefresh(msg_win);
    delwin(msg_win);

    werase(battle_win);
    wrefresh(battle_win);
    delwin(battle_win);
}

