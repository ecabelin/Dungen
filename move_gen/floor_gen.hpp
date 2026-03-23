#pragma once
int floor_gen(int player_pref) {
    printf("HELLO WORLD TEST 1!!\n");
    if (player_pref == 1 || player_pref == -1) {
        //printf("HELLO WORLD TEST 1!!\n");
        floor_tracker+=player_pref;
        int floor_status = 0;
        //printf("Moving To Floor %d | Floor Pointer @ %d | Floor Room Count %d\n", floor_tracker, floor_pointer, floorlog[floor_pointer].room_count);
        // Update Current Floor
        //printStairs(floorlog[floor_pointer].stairlog, upcase_count + downcase_count);
        //printFloor(&floorlog[floor_pointer]);
        memcpy(floorlog[floor_pointer].celllog, celllog, sizeof(celllog));
        floorlog[floor_pointer].upcase_count = upcase_count;
        floorlog[floor_pointer].downcase_count = downcase_count;
        // Save Floor Details
        floorlog[floor_pointer].room_count = room_count;  
    
        // Check if the next floor already exists
        for (int i = 0; i < floor_counter; i++) {
            //printf("Floor Counter %d | Floor id: %d | Floor Tracker: %d\n", floor_counter, floorlog[i].floor_id, floor_tracker);
            //printf("Test 1 | Floor Counter %d | Floor id: %d | Floor Tracker: %d\n", floor_counter, floorlog[i].floor_id, floor_tracker);
            if (floorlog[i].floor_id == floor_tracker) { // Floor id can be negative or positive
                floor_status = 1; 
                floor_pointer = i;
                mvprintw(2, 0, "Floor Already Logged %d | Pointer @ %d", floor_tracker, floor_pointer);
                //printf("Floor Already Logged %d\n | Pointer @ %d", floor_tracker, floor_pointer);
                //printFloor(&floorlog[floor_pointer]);
                break;
            }
        }
        //printf("HELLO WORLD TEST 2!!\n");
        // <---------------- LOADING FLOOR -------------------->
        //printFloor(&floorlog[floor_pointer]);
        //printf("TEST @ Loading Floor\n\n");
        // Reset Grid & Generate Counts
        generateGrid(Grid);

        // Reset Counts
        for (int i = 0; i < monster_count; i++) {
            monsterlog[i] = Monster();
        }

        // Deprecated as of 1.08
        monster_count = rand() % (monster_count - 2 + 1) + 2;
        //int item_count = rand() % (20 - 10 + 1) + 10;
        //int item_count = 20;

        upcase_count = 0;
        downcase_count = 0;
        
        if (floor_status) {
            //printf("TEST @ Floor Status \n\n");
            room_count = floorlog[floor_pointer].room_count;
            upcase_count = floorlog[floor_pointer].upcase_count;
            downcase_count = floorlog[floor_pointer].downcase_count;
            
            // Load Roomlog 
            roomlog = floorlog[floor_pointer].roomlog;
            // Load Stairlog
            stairlog = floorlog[floor_pointer].stairlog;
            // Load Celllog
            memcpy(celllog, floorlog[floor_pointer].celllog, sizeof(celllog));

            // Load Rooms, Stairs, and Corridors
            for (int i = 0; i < room_count; i++) {
                //printf("Room Count %d | Stair Count %d\n", room_count, upcase_count + downcase_count);
                loadRoom(roomlog, room_count, i, Grid);
            }
            
            //printStairs(*stairlog, upcase_count + downcase_count);
            for (int s = 0; s < upcase_count + downcase_count; s++){
                //printf("Test 1\n");
                int x = floorlog[floor_pointer].stairlog[s].x;
                int y = floorlog[floor_pointer].stairlog[s].y;
                char c = ' ';
                //printf("Test 2\n");
                if (floorlog[floor_pointer].stairlog[s].ft == UP){
                    c = '<';
                }
                else if (floorlog[floor_pointer].stairlog[s].ft == DOWN){
                    c = '>';
                }
                Grid[y][x] = c;
                //printf("Stair %d placement @ %d, %d\n", s, x, y);
            }

            int index2 = 0;

            for (int i = 0; i < GH; i++) { // Scan within bounds
                for (int j = 0; j < GW; j++) {
                    int hardness = celllog[i][j].hardness;  // Convert back to host byte order
                    // Assign hardness and coords to cells
                    if (hardness == 0 && Grid[i][j] != '.' && Grid[i][j] != '<' && Grid[i][j] != '>') {
                        Grid[i][j] = '#';
                    }
                    index2++;
                    // Hardness not properly displaying in here, but outputs in .txt just fine
                }
            }

            // <------ Player Insert ------>
            player1.cellsymbol = Grid[player1.y][player1.x];
            Grid[player1.y][player1.x] = '@';
        }

        else {
            // Make Space for new Floor
            floor_counter += 1;
            floor_pointer = floor_counter - 1;
            printf("Test 4 %d\n", floor_counter);
            floorlog = (Floor *)realloc(floorlog, floor_counter * sizeof(Floor));

            // Create the new floor
            //printf("Moving To Floor %d | Floor Pointer @ %d\n", floor_tracker, floor_pointer);
            Floor new_gen;
            room_count = rand() % (room_count + 10 - room_count + 1) + room_count;
            saveFloor(floor_pointer, room_count, upcase_count, downcase_count, &new_gen, celllog);
            // Generate new Counts
            roomlog = new_gen.roomlog;
            stairlog = new_gen.stairlog;


            //printf("TESTING AT NEW FLOOR GEN\n");
            // Reset Dungeon    
            dungeon_reset(roomlog, stairlog, celllog, room_count);
            //printGrid(Grid);
            // Generate New Dungeon & Insert Player
            dun_gen(roomlog, stairlog, room_count);

            //printf("Room Count %d | Upcase Count %d | Downcase Count %d | Floor Pointer @ %d\n", room_count, upcase_count, downcase_count, floor_pointer);
            floorlog[floor_pointer] = new_gen;
            //printFloor(&floorlog[floor_pointer]);
            //printRoomN(&current_floor.roomlog[3]);
            //printGrid(Grid);
        }


        //printf("HELLO WORLD!! 2\n");
        // / <---------------- Monster Insert -------------------->
        //printf("\n\n\nRoom count: %d\n - Monster count: %d\n | Log Size: %d\n", room_count, monster_count, (int) monsterlog.size());
        for (int m = 0; m < monster_count; m++){
            int r = rand() % (room_count);
            while(r == player1.roomid) {
                r = rand() % room_count;
            }
            //printFloor(&floorlog[floor_pointer]);
            //printRoomN(&floorlog[floor_pointer].roomlog[r]);
            //monsterlog[m] = Monster(&floorlog[floor_pointer].roomlog[r], m, Grid); // Assign Monster to Room

            // Temporary Fix To Monster Assignment
            if (!monster_templates.empty()) {
                monsterlog[m] = monster_templates[m].generate();
                monsterlog[m].InsertMonster(&floorlog[floor_pointer].roomlog[r], m, Grid);
            }
            else {
                monsterlog[m].ReinitializeMonster(&floorlog[floor_pointer].roomlog[r], m, Grid);
            }
            //printf("R = r : %d | m : %d\n", r, m);
        }

        // <---------------- Item Insert -------------------->
        // for (auto& item : itemlog) {
        //     if (item.placed) {
        //         item = Item(); // Reset item to default state
        //     }
        // }
        // Generate Items In Inventory
        //int log_index = 0;
        //int item_counter = 0;
        //int itemlog_size = itemlog.size();

        // // Create an ncurses debug window
        // WINDOW *debug_win = newwin(50, 70, GH + 10, 0); // Create a window with height 20, width 50 at position (0, 0)
        // box(debug_win, 0, 0); // Draw a border around the window
        // mvwprintw(debug_win, 1, 1, "Debug Window: Item Generation"); // Title for the debug window
        // wrefresh(debug_win); // Refresh the window to display changes
        // // Debug information for item generation
        // mvwprintw(debug_win, 2, 1, "Item Count: %d", item_count);
        // mvwprintw(debug_win, 3, 1, "Room Count: %d", room_count);
        // //mvwprintw(debug_win, 4, 1, "Item Log Size: %d", itemlog_size);
        // wrefresh(debug_win);

        // <---------------- Item Generation -------------------->
        for (int i = 0; i < (int) itemlog.size(); i++) {
            int r = rand() % room_count;
            int item = rand() % itemlog.size();
            while(r == player1.roomid) {
                r = rand() % room_count;
            }
            //printf("Item %d | Room %d\n", i, r);
            if (!item_templates.empty()) {
                //printf("Item %d | Room %d | Item Count: %d\n", (int) i, r, (int)itemlog.size());
                itemlog[i] = item_templates[item].generate();
                itemlog[i].InsertItem(&floorlog[floor_pointer].roomlog[r], i, Grid);
            }
            else {
                itemlog[i] = Item(&floorlog[floor_pointer].roomlog[r], i, Grid); // Assign Item to Room
            }
        }

        //delwin(debug_win); // Delete the debug window after use
        
        live_count = monster_count;
        
        return 1;
    }   
    else {
        //printf("Passing Floor Gen\n"); 
        return 0;
    }
}
