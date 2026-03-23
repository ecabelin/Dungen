#pragma once
#include "./coord_gen.hpp"

void monsterProcess(int id, int target[2]) {
    Monster *monst = &monsterlog[id];
    if (monst->alive) {
        //printf("Logged Monster %d is alive, calculating coordinates. Rendered rx & ry = %d, %d\n", monst->mid, monst->rx, monst->ry);
        coordCalc(monst, target);
        // printf("Target Coord: %d, %d | Monster %d | Alive %d\n", target[0], target[1], monst->mid, monst->alive);
        // printf("\n");
        // <----- Apply Movement ----->
        if (target[0] != 0 && target[1] != 0) {
            //printf("PEEK : Grid @ %d, %d | Char: %c\n", monst->x, monst->y, Grid[monst->y][monst->x]);

            // <------- Place Original Symbol Back -------->
            Grid[monst->y][monst->x] = monst->cellsymbol; // Replace With Open Space 
            //printf("CLEAN : Grid @ %d, %d | Char: %c\n", monst->x, monst->y, Grid[monst->y][monst->x]);

            // <------- Assign New Coords ----->
            monst->x = target[0];
            monst->y = target[1];

            // <------- Save New Cell Symbol -------->
            if (Grid[monst->y][monst->x] == ' ') {
                monst->cellsymbol = '#';
            } // IF EMPTY SPACE
            else if (Grid[monst->y][monst->x] == '@') {
                //printf("Player Killed by Entity %d @ %d, %d\n", monst->mid, monst->x, monst->y);
                // player1.alive = 0;
                turnBasedBattle(&player1, monst);
                if (player1.alive == 0) {
                    monst->cellsymbol = player1.cellsymbol;
                    printf("Player Killed by Entity %d @ %d, %d\n", monst->mid, monst->x, monst->y);
                }
                else if (monst->alive == 0) {
                    Grid[monst->y][monst->x] = player1.symbol; // Replace With Open Space
                    printf("Monster Killed by Player\n");
                    live_count -= 1;
                }
                //printf("\nTEST1\n");
            } // IF A PLAYER
            else if (Grid[monst->y][monst->x] == '#' || Grid[monst->y][monst->x] == '.' || Grid[monst->y][monst->x] == '>' || Grid[monst->y][monst->x] == '<') {
                monst->cellsymbol = Grid[monst->y][monst->x]; 
            } // IF A STAIR CASE
            else {
                monst->cellsymbol = Grid[monst->y][monst->x]; 
            } // IF A MONSTER OR OTHER ENTITY
            // <------- Replace New Cell With Monster ------>

            if (monst->alive == 1) { // Monster Killed By Player
                Grid[monst->y][monst->x] = monst->symbol; // Move Monster Symbol to appropraite locale
            }
            //printf("INSERT : Grid @ %d, %d | Char: %c\n", monst->x, monst->y, Grid[monst->y][monst->x]);
        }
        else {
            //printf("No DIRECTION AVAILABLE - Entity ID %d : SKIP \n", id);
        }

    }
}

int playerProcess(int id, int uiactivate) {
    int status = 1; 
    int playerInput;

    while (status) { // Loop Stops when a given cell is not yet available - Or When Player is Placed
        int x2 = player1.x;
        int y2 = player1.y;
        int move = 0;
        int stairTraverse = 0;

        if (uiactivate) { 
            playerInput = wgetch(map_win);
            //printf("KeyStroke @ %d - %c\n", playerInput, playerInput);
            if (playerInput == 'q' || playerInput == 'Q') {
                return -1;
            }
            move = handle_input(playerInput);
            //printf("ATTEMPT TO DO %d\n", move);
        }
        else {
            printf("MOVEMENT: 1 (UP) 4 (LEFT) 2 (DOWN) 3 (RIGHT) 0 (NONE)...\n");
            scanf("%d", &move);
        }

        switch (move) {
            case 0: // UL (Upper Left)
                // Example: break out of a loop or function
                break;
            case 1: // Up
                y2 = y2 - 1;
                // printf("ATTEMPTING TO MOVE UP");
                break;
            case 2: // Down
                y2 = y2 + 1;
                // printf("ATTEMPTING TO MOVE DOWN");
                break;
            case 3: // Right
                x2 = x2 + 1;
                // printf("ATTEMPTING TO MOVE RIGHT");
                break;
            case 4: // Left
                x2 = x2 - 1;    
                // printf("ATTEMPTING TO MOVE LEFT");
                break;
            case 5: // UR (Upper Right)
                y2 = y2 - 1;
                x2 = x2 + 1;
                // printf("ATTEMPTING TO MOVE UPPER RIGHT");
                break;
            case 6: // DR (Down Right)
                y2 = y2 + 1;
                x2 = x2 + 1;
                // printf("ATTEMPTING TO MOVE LOWER RIGHT");
                break;
            case 7: // DL (Down Left)
                y2 = y2 + 1;
                x2 = x2 - 1;
                // printf("ATTEMPTING TO MOVE DOWN LEFT");
                break;
            case 8: // UL (Upper Left) - duplicate of 0 if needed
                y2 = y2 - 1;
                x2 = x2 - 1;
                // printf("ATTEMPTING TO MOVE UPPER LEFT");
                break;
            case 9:
                //printf("%c\n", Grid[y2][x2]);
                if (player1.cellsymbol == '>') { // Down Stairs
                    stairTraverse = -1;
                } 
                //printf("%c | %d\n", player1.cellsymbol, stairTraverse);
                // If Neither, don't update stair_traverse
                break;
            case 10:
                if (player1.cellsymbol == '<') { // Up Stairs
                    stairTraverse = 1;
                }
                //printf("%c | %d\n", player1.cellsymbol, stairTraverse);
                break;
            case 11: // Fog Of War
                break;

            default:
                // Handle invalid input
                break;
        }

        // If none of the above, don't move
        //printf("Attempting to move from %d, %d to %d>, %d : '%c' : Hardness = %d\n", player1.x, player1.y, x2, y2, Grid[y2][x2], celllog[y2][x2].hardness);
        
        // Bounds Check
        if (!(x2 > 0 && y2 > 0 && x2 < GW - 1 && y2 < GH - 1)) {
            if (!uiactivate) {
                printf("OUT OF BOUNDS\n");
            }
            continue; 
        }   

        // Rock Check
        if (celllog[y2][x2].hardness > 0 || celllog[y2][x2].hardness - 85 >= 0){
            //printf("Hardness at %d, %d is ... %d\n", x2, y2, celllog[y2][x2].hardness);
            int hardness = celllog[y2][x2].hardness;

            // Mine The Rock!
            if (hardness - 85 >= 0){ 
                celllog[y2][x2].hardness = hardness - 85;
                //printf("Mining Rock @ %d, %d - Old Hardness = %d | Hardness = %d\n", x2, y2, hardness, celllog[y2][x2].hardness);
                status = 0;
            }
            else {
                celllog[y2][x2].hardness = 0;
                //printf("Rock Completed @ %d, %d - Hardness = %d\n", x2, y2, celllog[y2][x2].hardness);
            }
        }

        //printf("Player Movement Status: %d!\n", status);
        if (status == 0 || (Grid[y2][x2] == '@' && stairTraverse == 0)){// Cell still not mined / Cell is a player
            //printf("Cell Not Available!\n");
            break;
        }

        // <------- Place Original Symbol Back -------->
        Grid[player1.y][player1.x] = player1.cellsymbol; // Replace With Open Space 
        //printf("CLEAN : Grid @ %d, %d | Char: %c\n", monst->x, monst->y, Grid[monst->y][monst->x]);

        // <------- Assign New Coords ----->
        player1.x = x2;
        player1.y = y2;

        // <------- Save New Cell Symbol -------->
        if (Grid[player1.y][player1.x] == ' ') {
            player1.cellsymbol = '#';
        } // IF EMPTY SPACE
        else if (Grid[player1.y][player1.x] == '#' || Grid[player1.y][player1.x] == '.') {
            player1.cellsymbol = Grid[player1.y][player1.x]; 
        } // IF ANYTHING BUT A MONSTER
        else if (Grid[player1.y][player1.x] == '>' || Grid[player1.y][player1.x] == '<') {
            player1.cellsymbol = Grid[player1.y][player1.x]; 
        }
        else { // IF NOT AN ENVIRONMENT CHARACTER
            int monster_found = 0;
            for(int i = 0; i < monster_count; i++){ // If there is monster at target coords, identify id & kill it.
                if (monsterlog[i].x == x2 && monsterlog[i].y == y2 && monsterlog[i].alive) {
                    //printf("Entity %d - Overlapping | Killed by Player\n", i);
                    //monster->symbol = 'O';
                    Monster monst = monsterlog[i];
                    turnBasedBattle(&player1, &monst);
                    if (player1.alive == 0) {
                        monst.cellsymbol = player1.cellsymbol;
                        printf("Player Killed by Entity %d @ %d, %d\n", monst.mid, monst.x, monst.y);
                    }
                    else if (monst.alive == 0) {
                        player1.cellsymbol = monsterlog[i].cellsymbol; // Update Player 1 Cell Symbol to Monster's
                        Grid[monst.y][monst.x] = player1.symbol; // Replace With Open Space
                        monsterlog[i].alive = 0; // Update Grid Later
                        printf("Monster Killed by Player\n");
                        live_count -= 1;
                    }

                    monster_found = 1;
                }
            }
            if (monster_found == 0) { // MONSTER NOT FOUND - PROBABLY AN ITEM
                player1.cellsymbol = Grid[player1.y][player1.x]; // Update Player 1 Cell Symbol
            }
        }
        // <------- Replace New Cell With Player ------>
        Grid[player1.y][player1.x] = player1.symbol; // Move Player Symbol to appropriate locale
        //printf("INSERT : Grid @ %d, %d | Char: %c\n", monst->x, monst->y, Grid[monst->y][monst->x]);
        //printf("Player Cell Symbol.... %c\n", Grid[player1.y][player1.x]);

        if (!uiactivate) {
            if (player1.cellsymbol == '>') {
                printf("Go down stairs? 1 yes, 0 no... \n");
                scanf("%d", &stairTraverse); // Player Input: 1 = Go up
                if (stairTraverse == 1) { 
                    stairTraverse = -1;
                }
            }

            else if (player1.cellsymbol == '<') {
                printf("Go Up stairs? 1 yes, 0 no... \n");
                scanf("%d", &stairTraverse); // Player Input: 1 = Go up
                if (stairTraverse == 1) { 
                    stairTraverse = 1;;
                }
            }
        }   

        if (floor_gen(stairTraverse)) {
            //printf("Floor Generation Successful!\n");
            return 1;
        }

        // Placement Successful - Stop Loop
        status = 0;
    }
    return 0;
}

void gameLoop(int ui_activate) {
    player1.print();
    printMonsters(monsterlog, monster_count);

    // Initialize Render Grid
    generateGrid(RGrid);
    RGridUpdate(player1.x, player1.y);

    if (ui_activate) {
        init_ncurses();
        draw_ui();
    }

    //printf("TEST 1\n");
    //int gameturn = 0;
    MinHeap *heap = create_min_heap(monster_count + 1, 1); // Initialize Heap with consideration of all entities

    // An x & y that will be passed around to update each entities event input
    int target[2];  // Destination x Destination y
    
    // Game Status
    int game_on = 1;
    //printf("TEST 1\n");
    // Initialize heap with Player Coords and Speed - Priority on Speed
    insert(heap, player1.playerid, player1.y, 1000/player1.speed);
    //printf("TEST 2\n");
    // int counter = 0;
    while (live_count > 0 && player1.alive) {
        //printGrid(Grid); // Debugger
        if (game_on == -1) {
            if (ui_activate) {
                cleanup_ncurses();
                break;
            }
        }

        if (!ui_activate) {
            printf("<------- Monster Count @ %d --------->\n", live_count);
            printGrid(Grid);
        }
        // <---- Populate Heap ---->
        for (int i = 0; i < monster_count; i++){
            // <----- Update Line of Sight For Monsters------>
            monsterlog[i].losMonster(&player1, celllog);

            // Grid[monsterlog[i].y][monsterlog[i].x] = monsterlog[i].symbol;

            // <----- Queue Up Event ------>
            insert(heap, monsterlog[i].mid, monsterlog[i].roomid, 1000/monsterlog[i].speed);
            //printf("Inserted id %d | Turn Speed : %d...\n", monsterlog[i].mid, 1000/monsterlog[i].speed);
        }

        // Insert Player Into Heap
        insert(heap, player1.playerid, player1.y, 1000/player1.speed);

        if (!ui_activate) {
            sleep(0.25);
        }

        // <---- Empty Queue ---->
        for (int i = 0; i < heap->capacity; i++) {
            Node current = extract_min(heap); // Extract Cell
            int id = current.x;
            //int y = current.y;        
            
            // <---------- PLAYER MOVEMENT -------------->
            if (mode == 0) {
                if (id == -1){ 
                    // <-------- Calculate Player Movement ------>
                    int process_output = playerProcess(id, ui_activate);

                    if(process_output == 1) {
                        // If a new floor has been formed, reset the heap.
                        generateGrid(RGrid); // Reset RGrid
                        RGridUpdate(player1.x, player1.y); // Update To Render Nearby Cells

                        free(heap->nodes); // Free Heap info
                        free(heap); // Free Heap
                        heap = create_min_heap(monster_count + 1, 1); // Initialize Heap with consideration of all entities
                        //printMonsters(monsterlog, monster_count); // Print Monsters
                        //printf("HELLO WORLD IN PLAYER FLOOR\n");
                        break;
                    }
                    else if (process_output == -1) {
                        game_on = -1;
                        break;
                    }

                    RGridUpdate(player1.x, player1.y);
                    //printf("HELLO WORLD IN PLAYER FLOOR TEST\n");
                }

                // <---------- MONSTER MOVEMENT -------------->
                else {
                    //printf("HELLO WORLD IN MONSTER MOVEMENT\n");
                    if (monsterlog[id].alive == 0) { // Skip Monster Turn if not alive.
                        //printf("Entity id is dead %d...\n", id);
                        continue;
                    } 
                    // <----- Calculate Monster Movement ------>
                    //printf("Extracted id %d... | %c\n", id, monsterlog[id].symbol);
                    monsterProcess(id, target);
                    
                    // UPDATE PLAYER RENDERED GRID IF MONSTER IS WITHIN RENDER
                    int monsterX = monsterlog[id].x;
                    int monsterY = monsterlog[id].y;

                    if(monsterX >= player1.x + 2 && monsterX <= player1.x - 2) { // SX > PX | NX < PX
                        if (monsterX >= player1.y + 2 && monsterY <= player1.y - 2) { // EX > PX | WX < PX  
                            RGridUpdate(player1.x, player1.y);
                        }
                    }
                }
                //printf("HELLO WORLD IN MODE 0\n");
            }

            // <----- TELEOP TOGGLE ------>
            else if (mode == 2) {
                draw_ui();
                while (mode == 2) {
                    int y2 = player1.y;
                    int x2 = player1.x;
                    int killmode = 0; // Kill mode (Toggled by 'g')
                    switch (handle_input(wgetch(map_win))) {
                        case 1: // Up
                            y2 = y2 - 1;
                            // printf("ATTEMPTING TO MOVE UP");
                            break;
                        case 2: // Down
                            y2 = y2 + 1;
                            // printf("ATTEMPTING TO MOVE DOWN");
                            break;
                        case 3: // Right
                            x2 = x2 + 1;
                            // printf("ATTEMPTING TO MOVE RIGHT");
                            break;
                        case 4: // Left
                            x2 = x2 - 1;    
                            // printf("ATTEMPTING TO MOVE LEFT");
                            break;
                        case 5: // UR (Upper Right)
                            y2 = y2 - 1;
                            x2 = x2 + 1;
                            // printf("ATTEMPTING TO MOVE UPPER RIGHT");
                            break;
                        case 6: // DR (Down Right)
                            y2 = y2 + 1;
                            x2 = x2 + 1;
                            // printf("ATTEMPTING TO MOVE LOWER RIGHT");
                            break;
                        case 7: // DL (Down Left)
                            y2 = y2 + 1;
                            x2 = x2 - 1;
                            // printf("ATTEMPTING TO MOVE DOWN LEFT");
                            break;
                        case 8: // UL (Upper Left) - duplicate of 0 if needed
                            y2 = y2 - 1;
                            x2 = x2 - 1;
                            // printf("ATTEMPTING TO MOVE UPPER LEFT");
                            break;
                        case 12:
                            killmode = 1;
                            break;
                        case 13:
                            killmode = 1;
                            x2 = rand() % (GW - 1 + 1) + 1;
                            y2 = rand() % (GH - 1 + 1) + 1;
                            break;
                    }

                    // Bounds Check
                    if (y2 <= 0) { // Upper Y
                        y2 = 1;
                    }
                    else if (y2 >= GH - 1) { // Upper Y
                        y2 = GH - 2;
                    }

                    if (x2 <= 0) { // Upper Y
                        x2 = 1;
                    }
                    else if (x2 >= GW - 1) { // Upper Y
                        x2 = GW - 2;
                    }

                    // <----- PRE - PLAYER GRID POP & PLACE ----->
                    Grid[player1.y][player1.x]= player1.cellsymbol;

                    // <----- UPDATE PLAYER BASE ------>
                    player1.x = x2;
                    player1.y = y2;

                    
                    if (Grid[player1.y][player1.x] == '#' || Grid[player1.y][player1.x] == '.') {
                        player1.cellsymbol = Grid[player1.y][player1.x]; 
                    } // IF ANYTHING BUT A MONSTER
                    else if (Grid[player1.y][player1.x] == '>' || Grid[player1.y][player1.x] == '<') {
                        player1.cellsymbol = Grid[player1.y][player1.x]; 
                    }
                    else if (Grid[player1.y][player1.x] == ' ') {
                        player1.cellsymbol = Grid[player1.y][player1.x];
                    }
                    else { 
                        int monster_found = 0;
                        for(int i = 0; i < monster_count; i++){ // If there is monster at target coords, identify id & kill it.
                            if (monsterlog[i].x == x2 && monsterlog[i].y == y2 && monsterlog[i].alive) {
                                if (killmode) { // Monster Kills if Kill mode on (1)
                                    monsterlog[i].alive = 0; // Update Grid Later
                                    live_count -= 1;
                                    player1.cellsymbol = monsterlog[i].cellsymbol; // Update Player 1 Cell Symbol to Monster's
                                } else {
                                    player1.cellsymbol = monsterlog[i].symbol;
                                }
                                monster_found = 1;
                            }
                        }
                        // Item
                        if (monster_found == 0) { // MONSTER NOT FOUND - PROBABLY AN ITEM
                            player1.cellsymbol = Grid[player1.y][player1.x]; // Update Player 1 Cell Symbol
                        }
                    }

                    Grid[y2][x2] = player1.symbol;
                    // <----- POST - PLAYER GRID POP & PLACE ----->
                    RGridUpdate(player1.x, player1.y);
                    
                    for (int y = 1; y < GH - 1; y++) {
                        for (int x = 1; x < GW - 1; x++) {
                            mvwaddch(map_win, y, x, Grid[y][x]);
                        }
                    }
                    refresh();
                    mvprintw(0, 0, "Dungeon - Press 'm' for monster list, 'Q' to quit | Current Mode: %d | Fog of War: %d | @ %d, %d | Killmode: %d", mode, fow, player1.x, player1.y, killmode);
                }
            }

            if (ui_activate) {
                if (fow) {
                    draw_rendered();
                }
                else {
                    draw_ui();
                }
            }

            if (live_count == 0) {
                if (!ui_activate) {
                    printf("<----------- PLAYER WINS!!!!! ------------->\n");
                }
                else {
                    draw_game_win();
                }
                break;
            }

            else if (!player1.alive) {
                if (!ui_activate) {
                    printf("<----------- MONSTERS WIN!!!!! ------------->\n");
                }
                else {
                    draw_game_over();
                }
                break;
            }

        }
        //printMonsters(monsterlog, monster_count); // Debugger
    }
    

    if (!ui_activate) {
        printGrid(Grid);
    } 

    //printGrid(Grid);
 
    free(heap->nodes);
    free(heap);
}