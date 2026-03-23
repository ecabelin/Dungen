#pragma once

int draw_game_over() {
    wclear(map_win);
    wclear(monster_list);
    clear();

    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);

    int row, col;
    getmaxyx(stdscr, row, col);

    const char* msg = "GAME OVER";
    const char* escape = "Press Any Key To Exit";

    int box_height = 5;
    int box_width = strlen(escape) + 4;
    int starty = (row - box_height) / 2;
    int startx = (col - box_width) / 2;

    WINDOW* msg_lose = newwin(box_height, box_width, starty, startx);

    wattron(msg_lose, COLOR_PAIR(1));
    box(msg_lose, 0, 0);
    mvwprintw(msg_lose, 1, (box_width - strlen(msg)) / 2, "%s", msg);
    mvwprintw(msg_lose, 3, (box_width - strlen(escape)) / 2, "%s", escape);
    wattroff(msg_lose, COLOR_PAIR(1));

    wrefresh(msg_lose);
    wgetch(msg_lose);
    
    delwin(msg_lose);
    cleanup_ncurses();

    return 0;
}

int draw_game_win() {
    wclear(map_win);
    wclear(monster_list);
    clear();

    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);

    const char* msg = "WINNER WINNER CHICKEN DINNER";
    const char* escape = "Press Any Key To Exit";

    int row, col;
    getmaxyx(stdscr, row, col);

    int box_height = 7;
    int box_width = strlen(msg) > strlen(escape) ? strlen(msg) + 4 : strlen(escape) + 4;
    int starty = (row - box_height) / 2;
    int startx = (col - box_width) / 2;

    WINDOW* msg_win = newwin(box_height, box_width, starty, startx);

    wattron(msg_win, COLOR_PAIR(1));
    box(msg_win, 0, 0);
    mvwprintw(msg_win, 2, (box_width - strlen(msg)) / 2, "%s", msg);
    mvwprintw(msg_win, 4, (box_width - strlen(escape)) / 2, "%s", escape);
    wattroff(msg_win, COLOR_PAIR(1));

    wrefresh(msg_win);
    wgetch(msg_win);

    delwin(msg_win);
    cleanup_ncurses();

    return 0;
}