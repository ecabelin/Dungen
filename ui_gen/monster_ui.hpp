#include "ascii_gen_monster.hpp"

void undraw_monster_list() {
    werase(monster_list); // Clear the monster_list window
    wrefresh(monster_list);
    refresh();
}

int draw_monster_list() {
    werase(monster_list); // Clear the existing monster_list window
    box(monster_list, 0, 0); // Draw a border around the window

    const char* msg_header = "Monster List (press ESC to exit)";
    mvwprintw(monster_list, 1, 2, "%s", msg_header);

    int max_display_lines = GH - 4; // Leave space for header and footer
    int start_index = scroll_offset;
    int end_index = start_index + max_display_lines;

    if (end_index > monster_count) {
        end_index = monster_count;
    }

    // Display monsters
    int line = 2;
    for (int i = start_index; i < end_index; i++) {
        int monst_x = monsterlog[i].x;
        int monst_y = monsterlog[i].y;
        int alive = monsterlog[i].alive;
        int id = monsterlog[i].mid;
        char monster_symbol = monsterlog[i].symbol;

        int x_dif = monst_x - player1.x;
        int y_dif = monst_y - player1.y;

        mvwprintw(monster_list, line++, 2, "%c, %s %d - %s %d - Alive %d - Id: %d",
                  monster_symbol,
                  (y_dif <= 0 ? "North" : "South"), abs(y_dif),
                  (x_dif <= 0 ? "West" : "East"), abs(x_dif),
                  alive, id);
    }

    mvwprintw(monster_list, GH - 2, 2, "Use UP/DOWN to scroll, ESC to exit");
    wrefresh(monster_list);

    while (true) {
        int ch = wgetch(monster_list);
        switch (ch) {
            case 259: // UP ARROW
                if (scroll_offset > 0) {
                    scroll_offset--;
                    return draw_monster_list(); // Redraw the list
                }
                break;
            case 258: // DOWN ARROW
                if (scroll_offset < monster_count - max_display_lines) {
                    scroll_offset++;
                    return draw_monster_list(); // Redraw the list
                }
                break;
            case 27: // ESC
                undraw_monster_list(); // Clear the monster list window
                monster_list_mode = 0; // Reset the mode
                return -1;
        }
    }
}
void display_monster_details(Monster monster) {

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
    std::string header = monster.name + " Description: ESC to exit";
    mvwprintw(detail_pad, 0, (GW - header.length()) / 2, "%s", header.c_str());

    int line = 0;
    int max_width = 0; // Track the maximum width of the content

    // Display ASCII art for the monster based on traits
    int trait_sum = monster.traits[3] + 2 * monster.traits[2] + 4 * monster.traits[1] + 8 * monster.traits[0];
    std::string ascii_art = get_monster_ascii(trait_sum);
    std::istringstream art_stream(ascii_art);
    std::string art_line;
    while (std::getline(art_stream, art_line)) {
        mvwprintw(detail_pad, line++, 0, "%s", art_line.c_str());
        max_width = std::max(max_width, (int)art_line.length());
    }
    line++; // Add a blank line after the ASCII art

    // Populate the pad with monster details
    mvwprintw(detail_pad, line++, 0, "Name: %s", monster.name.c_str());
    std::istringstream desc_stream(monster.description);
    std::string desc_line;
    mvwprintw(detail_pad, line++, 0, "Description:");
    while (std::getline(desc_stream, desc_line)) {
        mvwprintw(detail_pad, line++, 2, "%s", desc_line.c_str());
        max_width = std::max(max_width, (int)desc_line.length() + 2); // Update max_width
    }
    line++; // Add a blank line between sections
    mvwprintw(detail_pad, line++, 0, "Color: %s", monster.color.c_str());
    mvwprintw(detail_pad, line++, 0, "Monster ID: %d", monster.mid);
    mvwprintw(detail_pad, line++, 0, "Symbol: %c", monster.symbol);
    mvwprintw(detail_pad, line++, 0, "Speed: %d", monster.speed);
    mvwprintw(detail_pad, line++, 0, "HP: %d", monster.hp);
    mvwprintw(detail_pad, line++, 0, "Damage: %d", monster.dam);
    mvwprintw(detail_pad, line++, 0, "Rarity: %d", monster.rarity);
    mvwprintw(detail_pad, line++, 0, "Room ID: %d", monster.roomid);
    mvwprintw(detail_pad, line++, 0, "Alive: %s", monster.alive ? "Yes" : "No");

    // Display effective stats
    mvwprintw(detail_pad, line++, 0, "Effective Stats:");
    mvwprintw(detail_pad, line++, 2, "Effective Speed: %d", monster.getEffectiveSpeed());
    mvwprintw(detail_pad, line++, 2, "Effective HP: %d", monster.getEffectiveHP());
    mvwprintw(detail_pad, line++, 2, "Effective Damage: %d", monster.getEffectiveDamage());
    mvwprintw(detail_pad, line++, 2, "Effective Dodge: %d", monster.getEffectiveDodge());
    mvwprintw(detail_pad, line++, 2, "Effective Attribute: %d", monster.getEffectiveAttribute());

    // Display traits
    mvwprintw(detail_pad, line++, 0, "Traits:");
    mvwprintw(detail_pad, line++, 2, "Erratic: %s", monster.traits[0] ? "Yes" : "No");
    mvwprintw(detail_pad, line++, 2, "Tunneling: %s", monster.traits[1] ? "Yes" : "No");
    mvwprintw(detail_pad, line++, 2, "Telepathic: %s", monster.traits[2] ? "Yes" : "No");
    mvwprintw(detail_pad, line++, 2, "Intelligent: %s", monster.traits[3] ? "Yes" : "No");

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
