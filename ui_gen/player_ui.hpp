void display_player_details(const Player& player) {
    int starty = 5; // Start just below the top border
    int startx = 1; // Start just inside the left border

    WINDOW* detail_win = newwin(GH, GW, starty, startx); // Use GH and GW for window size
    WINDOW* detail_pad = newpad(200, 200);
    keypad(detail_win, TRUE);
    keypad(detail_pad, TRUE);

    int pad_y = 0;
    int pad_x = 0;

    werase(detail_pad);

    // Add header
    std::string header = "Player Details: ESC to exit";
    mvwprintw(detail_pad, 0, (GW - header.length()) / 2, "%s", header.c_str());

    int line = 0;
    int max_width = 0; // Track the maximum width of the content

    // Populate the pad with player details
    mvwprintw(detail_pad, line++, 0, "Name: %s", player.name.c_str());
    mvwprintw(detail_pad, line++, 0, "Color: %s", player.color.c_str());
    mvwprintw(detail_pad, line++, 0, "Player ID: %d", player.playerid);
    mvwprintw(detail_pad, line++, 0, "Symbol: %c", player.symbol);
    mvwprintw(detail_pad, line++, 0, "Speed: %d", player.speed);
    mvwprintw(detail_pad, line++, 0, "HP: %d", player.hp);
    mvwprintw(detail_pad, line++, 0, "Damage: %d", player.dam);
    mvwprintw(detail_pad, line++, 0, "Room ID: %d", player.roomid);
    mvwprintw(detail_pad, line++, 0, "Alive: %s", player.alive ? "Yes" : "No");

    // Display effective stats
    mvwprintw(detail_pad, line++, 0, "Effective Stats:");
    mvwprintw(detail_pad, line++, 2, "Effective Speed: %d", player.getEffectiveSpeed());
    mvwprintw(detail_pad, line++, 2, "Effective HP: %d", player.getEffectiveHP());
    mvwprintw(detail_pad, line++, 2, "Effective Damage: %d", player.getEffectiveDamage());
    mvwprintw(detail_pad, line++, 2, "Effective Dodge: %d", player.getEffectiveDodge());
    mvwprintw(detail_pad, line++, 2, "Effective Attribute: %d", player.getEffectiveAttribute());

    // Display inventory
    mvwprintw(detail_pad, line++, 0, "Inventory:");
    for (const auto& [slot, item] : player.inventory) {
        std::string item_name = item && !item->name.empty() ? item->name : "Empty";
        mvwprintw(detail_pad, line++, 2, "Slot %d: %s", slot, item_name.c_str());
    }

    // Display equipment
    mvwprintw(detail_pad, line++, 0, "Equipment:");
    for (const auto& [slot, item] : player.equipment) {
        std::string item_name = item && !item->name.empty() ? item->name : "None";
        mvwprintw(detail_pad, line++, 2, "Slot %c: %s", slot, item_name.c_str());
    }

    // Log max_width and max_height for scrolling
    max_width = std::max(max_width, GW - 2); // Ensure it doesn't go below the window width

    int max_y = line; // Track the maximum y value (number of lines written)

    // Initial display of the pad
    box(detail_win, 0, 0);
    wrefresh(detail_win);
    prefresh(detail_pad, pad_y, pad_x, starty + 1, startx + 1, starty + GH - 2, startx + GW - 2);

    int ch;
    bool viewing = true;

    // Handle scrolling
    while (viewing) {
        prefresh(detail_pad, pad_y, pad_x, starty + 1, startx + 1, starty + GH - 2, startx + GW - 2);
        ch = wgetch(detail_win);
        switch (ch) {
            case KEY_UP:
                if (pad_y > 0) pad_y--; // Prevent scrolling above the top
                break;
            case KEY_DOWN:
                if (pad_y < max_y - GH + 2) pad_y++; // Prevent scrolling below the bottom
                break;
            case KEY_LEFT:
                if (pad_x > 0) pad_x--; // Prevent scrolling left of the content
                break;
            case KEY_RIGHT:
                if (pad_x < max_width - GW + 2) pad_x++; // Prevent scrolling right of the content
                break;
            case 27: // ESC
                viewing = false;
                break;
        }
    }

    delwin(detail_pad);
    delwin(detail_win);
}