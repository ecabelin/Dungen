#pragma once

char* get_save_path() {
    char* home_dir = getenv("HOME");
    if (!home_dir) {
        fprintf(stderr, "HOME environment variable not set\n");
        return nullptr;
    }

    char* path = (char*)malloc(strlen(home_dir) + strlen(SAVE_PATH) + 1);
    if (!path) {
        fprintf(stderr, "Failed to allocate memory for path\n");
        return nullptr;
    }

    strcpy(path, home_dir);
    strcat(path, SAVE_PATH);
    return path;
}

void saveDungeon_bin(Room* roomlog, Stair* stairlog, Cell celllog[GH][GW], Player* player) {
    char* filePath = get_save_path();

    FILE* file = fopen(filePath, "wb");
    if (file == nullptr) {
        printf("Error opening file for binary write\n");
        return;
    }

    // 1. File Type
    fwrite(file_type, 1, 12, file);

    // 2. Version
    uint32_t version_bin = htobe32(version);
    fwrite(&version_bin, 4, 1, file);
    printf("Version bin : %d\n", version);

    // 3. Size
    int size = 1708 + (room_count * 4) + (upcase_count * 2) + (downcase_count * 2);
    uint32_t size_bin = htobe32(size);
    fwrite(&size_bin, 4, 1, file);
    printf("Size bin : %d\n", size_bin);

    // 4. Player coordinates (reset to original position)
    player->x = player->ox;
    player->y = player->oy;

    uint8_t x_p = static_cast<uint8_t>(player->x);
    uint8_t y_p = static_cast<uint8_t>(player->y);
    fwrite(&x_p, 1, 1, file);
    fwrite(&y_p, 1, 1, file);
    printf("x %d\n", x_p);

    // 5. Cell hardness (1680 bytes)
    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            uint8_t hard_bin = static_cast<uint8_t>(celllog[i][j].hardness);
            fwrite(&hard_bin, 1, 1, file);
        }
    }

    // 6. Number of rooms
    uint16_t room_bin = htobe16(room_count);
    fwrite(&room_bin, 2, 1, file);

    // 7. Room data
    for (int r = 0; r < room_count; r++) {
        uint8_t room_x1 = static_cast<uint8_t>(roomlog[r].x1);
        uint8_t room_y1 = static_cast<uint8_t>(roomlog[r].y2);
        uint8_t width = static_cast<uint8_t>((roomlog[r].x2 - roomlog[r].x1) + 1);
        uint8_t height = static_cast<uint8_t>((roomlog[r].y1 - roomlog[r].y2) + 1);

        fwrite(&room_x1, 1, 1, file);
        fwrite(&room_y1, 1, 1, file);
        fwrite(&width, 1, 1, file);
        fwrite(&height, 1, 1, file);
    }

    // 8. Upward stair count
    uint16_t upcase_bin = htobe16(upcase_count);
    fwrite(&upcase_bin, 2, 1, file);

    // 9. Upward stairs
    for (int s = 0; s < room_count; s++) {
        if (stairlog[s].ft == UP) {
            uint8_t stair_x = static_cast<uint8_t>(stairlog[s].x);
            uint8_t stair_y = static_cast<uint8_t>(stairlog[s].y);
            fwrite(&stair_x, 1, 1, file);
            fwrite(&stair_y, 1, 1, file);
        }
    }

    // 10. Downward stair count
    uint16_t downcase_bin = htobe16(downcase_count);
    fwrite(&downcase_bin, 2, 1, file);

    // 11. Downward stairs
    for (int s = 0; s < room_count; s++) {
        if (stairlog[s].ft == DOWN) {
            uint8_t stair_x = static_cast<uint8_t>(stairlog[s].x);
            uint8_t stair_y = static_cast<uint8_t>(stairlog[s].y);
            fwrite(&stair_x, 1, 1, file);
            fwrite(&stair_y, 1, 1, file);
        }
    }

    printf("BINARY FILE CREATED!!\n");
    fclose(file);
    free(filePath);
}
