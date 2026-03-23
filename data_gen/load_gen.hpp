#pragma once

void loadDungeon(Cell celllog[GH][GW], Room** roomlog, Stair** stairlog, Player* player, int format_opt, char Grid[GH][GW]) {
    if (format_opt == 0) {
        printf("Text Load Not Implemented!!\n");
    } else {
        char* filePath = get_save_path();
        FILE* file = fopen(filePath, "rb");
        if (file == nullptr) {
            printf("Error opening file for binary read\n");
            return;
        }

        char file_type_bin[12];
        fread(file_type_bin, 1, 12, file);
        strcpy(file_type, file_type_bin);
        printf("File Type: %s\n", file_type);

        int version_bin;
        fread(&version_bin, 4, 1, file);
        version_bin = be32toh(version_bin); 
        version = version_bin;
        printf("Version: %d\n", version);

        int size_bin;
        fread(&size_bin, 4, 1, file);
        size_bin = be32toh(size_bin);
        printf("Size: %d\n", size_bin);

        uint8_t x_p, y_p;
        fread(&x_p, 1, 1, file);
        fread(&y_p, 1, 1, file);  
        player->x = x_p;
        player->y = y_p;
        player->assign(x_p, y_p, 0);
        printf("Player Position: (%d, %d)\n", x_p, y_p);

        uint8_t hardness_bin;
        int index = 0;
        for (int i = 0; i < GH; i++) {
            for (int j = 0; j < GW; j++) {          
                fread(&hardness_bin, 1, 1, file);
                int hardness = hardness_bin;
                assignCell(&celllog[i][j], j, i, hardness);
                index++;
            }
        }
        printGrid(Grid);
        printf("\n");

        uint16_t room_bin;
        fread(&room_bin, 2, 1, file);
        room_bin = be16toh(room_bin);
        room_count = room_bin;
        printf("Number of Rooms: %d\n", room_count);

        *roomlog = (Room*)realloc(*roomlog, room_count * sizeof(Room));
        *stairlog = (Stair*)realloc(*stairlog, room_count * sizeof(Stair));

        initializeRooms(*roomlog, room_count, floor_tracker);
        initializeStairs(*roomlog, *stairlog, room_count);

        for (int r = 0; r < room_count; r++) {
            uint8_t ul_x, ul_y, bin_width, bin_height;
            int width, height, x1, x2, y1, y2;

            fread(&ul_x, 1, 1, file);
            fread(&ul_y, 1, 1, file);
            fread(&bin_width, 1, 1, file);
            fread(&bin_height, 1, 1, file);

            width = bin_width;
            height = bin_height;
            x1 = ul_x;
            y2 = ul_y;
            x2 = x1 + (width - 1);
            y1 = y2 + (height - 1);

            printf("Room %d: WIDTH %d, HEIGHT %d - %d, %d -> %d, %d\n", r, width, height, x1, y1, x2, y2);
            int room_area = width * height;
            assignRoom(&(*roomlog)[r], r, x1, y1, x2, y2, room_area, ON, FLAT, floor_tracker);
            printf("Room %d: (%d, %d), (%d, %d)\n", (*roomlog)[r].id, (*roomlog)[r].x1, (*roomlog)[r].y1, (*roomlog)[r].x2, (*roomlog)[r].y2);
        }

        uint16_t upcase_bin;
        fread(&upcase_bin, 2, 1, file);
        upcase_count = be16toh(upcase_bin);
        printf("Number of Upward Staircases: %d\n", upcase_count);

        for (int s = 0; s < upcase_count; s++) {
            uint8_t bin_x, bin_y;
            int stair_x, stair_y;
            fread(&bin_x, 1, 1, file);
            fread(&bin_y, 1, 1, file);
            stair_x = bin_x;
            stair_y = bin_y;
            printf("%d Stair: %d, %d \n", s, bin_x, stair_y);

            for (int r = 0; r < room_count; r++) {
                if ((*roomlog)[r].x1 <= stair_x && (*roomlog)[r].x2 >= stair_x &&
                    (*roomlog)[r].y1 >= stair_y && (*roomlog)[r].y2 <= stair_y) {
                    (*roomlog)[r].ft = UP;
                    loadStair(&(*stairlog)[s], stair_x, stair_y, &(*roomlog)[r], UP);
                    printf("Stair %d in Room %d @ %d, %d\n", s, (*stairlog)[s].room.id, (*stairlog)[s].x, (*stairlog)[s].y);
                }
            }

            if ((*stairlog)[s].room.x1 == 0 && (*stairlog)[s].room.y1 == 0) {
                assignStair(&(*stairlog)[s], stair_x, stair_y, &(*stairlog)[s].room, UP);
            }
        }

        uint16_t downcase_bin;
        fread(&downcase_bin, 2, 1, file);
        downcase_count = be16toh(downcase_bin);
        printf("Number of Downward Staircases: %d\n", downcase_count);

        for (int s = upcase_count; s < upcase_count + downcase_count; s++) {
            uint8_t bin_x, bin_y;
            int stair_x, stair_y;
            fread(&bin_x, 1, 1, file);
            fread(&bin_y, 1, 1, file);
            stair_x = bin_x;
            stair_y = bin_y;
            printf("%d Stair: %d, %d \n", s, bin_x, stair_y);

            for (int r = 0; r < room_count; r++) {
                if ((*roomlog)[r].x1 <= stair_x && (*roomlog)[r].x2 >= stair_x &&
                    (*roomlog)[r].y1 >= stair_y && (*roomlog)[r].y2 <= stair_y) {
                    (*roomlog)[r].ft = DOWN;
                    loadStair(&(*stairlog)[s], stair_x, stair_y, &(*roomlog)[r], DOWN);
                    printf("Stair %d in Room %d @ %d, %d\n", s, (*stairlog)[s].room.id, (*stairlog)[s].x, (*stairlog)[s].y);
                }
            }

            if ((*stairlog)[s].room.x1 == 0 && (*stairlog)[s].room.y1 == 0) {
                assignStair(&(*stairlog)[s], stair_x, stair_y, &(*stairlog)[s].room, DOWN);
            }
        }

        for (int i = 0; i < room_count; i++) {
            loadRoom(*roomlog, room_count, i, Grid);
        }

        for (int s = 0; s < upcase_count + downcase_count; s++) {
            int x = (*stairlog)[s].x;
            int y = (*stairlog)[s].y;
            char c = ' ';
            if ((*stairlog)[s].ft == UP) {
                c = '<';
            } else if ((*stairlog)[s].ft == DOWN) {
                c = '>';
            }
            Grid[y][x] = c;
        }

        int index2 = 0;
        for (int i = 0; i < GH; i++) {
            for (int j = 0; j < GW; j++) {
                int hardness = celllog[i][j].hardness;
                if (hardness == 0 && Grid[i][j] != '.' && Grid[i][j] != '<' && Grid[i][j] != '>') {
                    Grid[i][j] = '#';
                }
                index2++;
            }
        }

        player->cellsymbol = Grid[player->y][player->x];
        Grid[player->y][player->x] = '@';

        printGrid(Grid);
        fclose(file);
        free(filePath);
    }
}
