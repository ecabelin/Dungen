#pragma once

/*
sim_gen.h contains all of the relevant methods for simulating monster movement.
*/

int eliminationCheck(int x2, int y2, Monster *monster){
    //Check if the cell has another monster
    if (Grid[y2][x2] != '@' || Grid[y2][x2] != '.' || Grid[y2][x2] != ' ' || Grid[y2][x2] != '#' || Grid[y2][x2] != '>' || Grid[y2][x2] != '<'){
        for(int i = 0; i < monster_count; i++){ // If there is monster at target coords, identify id & kill it.
            if (monsterlog[i].x == x2 && monsterlog[i].y == y2) {
                if (monsterlog[i].mid != monster->mid && monsterlog[i].alive) { // Prevent Monsters from killing themselves
                    //printf("Entity %d - Overlapping | Killed by Entity %d\n", i, monster->mid);
                    monsterlog[i].alive = 0; // Update Grid Later
                    monster->cellsymbol = monsterlog[i].cellsymbol;
                    //monster->symbol = 'O';
                    live_count -= 1;
                    return 1;
                }
            }
        }
    }
    return 0; // No Monster Detected
}

int coordCheck(int x2, int y2, int TN, Monster *monster) {
    if (x2 > 0 && y2 > 0 && x2 < GW && y2 < GH) {
        if (!TN && Grid[y2][x2] == ' ') { // If tunneling, ensure not trying to drill.
            return 0;
        }

        // If not tunneling, verify open space
        if (!TN && Grid[y2][x2] != ' '){  
            // <----- Update Monster Coords ----->
            if(eliminationCheck(x2, y2, monster)){
                //printf("Monster Detected @ %d, %d\n", x2, y2);
            } // Check For Monster & Kill
            else {
                //printf("No Monster Detected @ %d, %d\n", x2, y2);
            }
            return 1; // Cell Available            
        }
        else if(TN) {
            // Check if a Monster
            if (eliminationCheck(x2, y2, monster)) { // Check For Monster & Kill
                //printf("Monster Detected @ %d, %d\n", x2, y2);
                return 1; // Cell Available
            }

            else {
                //printf("No Monster Detected @ %d, %d\n", x2, y2);
                // Check If A Rock
                int hardness = celllog[y2][x2].hardness;

                // Mine The Rock!
                if (hardness - 85 >= 0){ 
                    celllog[y2][x2].hardness = hardness - 85;
                    //printf("Mining Rock @ %d, %d - Old Hardness = %d | Hardness = %d\n", x2, y2, hardness, celllog[y2][x2].hardness);
                    return 2; // Cell Not yet Available
                }
                else {
                    celllog[y2][x2].hardness = 0;
                    //printf("Rock Completed @ %d, %d - Hardness = %d\n", x2, y2, celllog[y2][x2].hardness);
                    return 1; // Cell Available
                }
            }
        }
    }
    return 0; // Invalid Coords
}

/*
coordCalc: A helper method that takes in a monster and int array parameter.
- Edits the int array coords, as these will be the destination coordinates for the associated monster.
*/
void coordCalc(Monster *monster, int *coords){
    // Coords Initialized - No Target Coords
    coords[0] = 0;
    coords[1] = 0;

    // Monster Traits
    int EB = monster->traits[0];
    int TN = monster->traits[1];
    int TP = monster->traits[2];
    int IN = monster->traits[3];
    int UNKNOWN = 0;

    //<--------------- Update Player Render -------------->
    if (TP) { // Overwrite last rendered player coords if telepathic.
        //printf("Telepathic Monster Logged w/ Player Render @ : %d, %d | \n", monster->rx, monster->ry); // TP
        monster->rx = player1.x;
        monster->ry = player1.y;
        //printf("Telepathic Monster Logged w/ Player Render @ : %d, %d | \n", monster->rx, monster->ry); // TP
    }
    else { // Nothing is done, as any LOS considerations were already made.
        //printf("Non Telepathic Monster Logged w/ Player Render @ : %d, %d | \n", monster->rx, monster->ry); // NTP
    }

    // Base Distance Maps on last rendered player position
    int px = monster->rx;
    int py = monster->ry;

    if (px == 0 && py == 0) {
        UNKNOWN = 1; // Toggles on Unknown Player Pos : If Unknown, disable movement
    }

    if (!(UNKNOWN)) { 
        int rand_behavior = 1;
        int status = 0;

        //<--------------- Update Distance Maps For Calculations -------->
        if (TN) { // Calculate utilizing Tunneling Distance Map
            pathgen_tunnel(celllog, px, py); // Update Distance Map to tunnel
            //printf("Tunneling Monster Logged: ID: %d | ", monster->mid); // TP
        }

        else if (!TN) { // Calculute utilizing Non-Tunneling Distance Map
            pathgen_nontunnel(celllog, px, py); // Update Distance Map to Nontunnel
            //printf("Non Tunneling Monster Logged: ID: %d | ", monster->mid); // TP
        }

        if (EB) {  // Roll a 50-50 chance per the other traits calculations to decide next x,y / Random cell.
            rand_behavior = rand() % 2; // 1 = Non Rand - 0 = Rand
            //printf("Erratic Monster Logged: ID = %d - Rand Behavior = %d | ", monster->mid, rand_behavior); // TP
        } 

        // <--------- MAIN COORD CALCULATIONS -------->
        int x2 = 0;
        int y2 = 0;

        if (IN && rand_behavior) { // Take shortest path to PC
            //printf("Intelligent & Unerratic Monster Logged: ID: %d - %d, %d| ", monster->mid, monster->x, monster->y); // IN & RAND
            // Scan Neighboring Cells For Cell with lowest distance value.
            x2 = monster->x;
            y2 = monster->y;
            
            // x2 and y2 act as temp vars that will be assigned to coords.
            int min_dist = 1000; // No conceivable way to be greater

            // Coordinate Calculations
            for (int i = monster->x - 1; i <= monster->x + 1; i++) {
                for (int j = monster->y - 1; j <= monster->y + 1; j++) {
                    //printf("\n Finding Min Dist around %d, %d : Dist = %d @ %d, %d| min = %d \n", monster->x, monster->y, dist[j][i], i, j, min_dist);
                    if (dist[j][i] < min_dist) { 
                        min_dist = dist[j][i];
                        //printf("\nMin Dist Updated for Checker: Monster id{%d} - Target Coords @ {%d, %d}\n", monster->mid, i, j);
                        x2 = i;
                        y2 = j; 
                    } 
                    else if (dist[j][i] <= min_dist && celllog[j][i].hardness <= celllog[y2][x2].hardness) {
                        min_dist = dist[j][i];
                        x2 = i;
                        y2 = j;
                    }
                }
            }
            
            //printf("INE CoordCheck @ %d, %d\n", x2, y2);
            status = coordCheck(x2, y2, TN, monster); 
        
        }

        else if (!rand_behavior) { // Move Erratically
            //printf("Intelligent & erratic Monster Logged: ID: %d - %d, %d| ", monster->mid, monster->x, monster->y); // TP
            while(true){
                int dx = (rand() % 3) - 1; // Random x displacement
                int dy = (rand() % 3) - 1; // Random y displacement

                if (dx == 0 && dy == 0){
                    //printf("Random Displacement is 0 for Entity %d \n", monster->mid);
                    status = 1;
                    break;
                }

                //printf("IE CoordCheck @ %d, %d\n", x2, y2);
                status = coordCheck(monster->x + dx, monster->y + dy, TN, monster);

                if (status > 0) { // Coords Verified
                    // Coordinate Calculations
                    x2 = monster->x + dx;
                    y2 = monster->y + dy;
                    break;
                }
            }
        }

        else if (!IN) { // Unintelligent Monster Calculate Straight Line towards PC 
            //printf("Unintelligent Monster Logged: ID: %d | ", monster->mid); // TP

            x2 = monster->x;
            y2 = monster->y;
    
            //printf("Monster @ %d, %d - Player @ %d, %d \n", x2, y2, px, py);
            int dx = abs(px - x2);
            //printf("dx : %d |\n", dx);
            int dy = abs(py - y2);
            //printf("dy : %d |\n", dy);
            int sx = (x2 < px) ? 1 : -1;
            //printf("sx : %d |\n", sx);
            int sy = (y2 < py) ? 1 : -1;
            //printf("sy : %d |\n", sy);
            int err = dx - dy;
            //printf("err : %d |\n", err);
            
            int e2 = err * 2;

            if (e2 > -dy) {
                err -= dy;
                x2 += sx;
            }
            if (e2 < dx) {
                err += dx;
                y2 += sy;
            }

            //printf("UNI CoordCheck @ %d, %d\n", x2, y2);
            status = coordCheck(x2, y2, TN, monster);

        }

        printf("\n");
        // IF Status Validated - Update Target Coordinates
        if (status == 1) {
            //printf("Status Cleared - Old Coord Target @ %d, %d\n", coords[0], coords[1]);
            coords[0] = x2;
            coords[1] = y2;
            //printf("Status Cleared - New Coord Target @ %d, %d\n", coords[0], coords[1]);
        }
    }
}

// Render a 5 x 5 Region centered on the PC
int RGridUpdate(int x, int y) {
    int BottomY = y + 2; // Bottom Right Y
    int BottomX = x + 2; // Bottom Right X
    int UpperY = y - 2; // Top Left Y
    int UpperX = x - 2; // Top Left X

    // Bounds Check
    if (UpperY <= 0) { // Upper Y
        UpperY = 0;
    }
    
    if (UpperX <= 0) { // Upper X
        UpperX = 0;
    }

    if (BottomY >= GH) { // Bottom Y
        BottomY = GH;
    }

    if (BottomX >= GW) { // Bottom X
        BottomX = GW;
    }

    // Update Rendered Grid
    for(int i = UpperY; i <= BottomY; i++) {
        for (int j = UpperX; j <= BottomX; j++) {
            RGrid[i][j] = Grid[i][j];
        }
    }

    return 0;
}