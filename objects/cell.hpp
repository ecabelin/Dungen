#pragma once

/*
Header File containing specifications for cell Structure
*/

struct Cell {
    int x;
    int y;
    int hardness;
    int weight;
    int state;
};

// <--------------- Cell Construction --------------->
void assignCell(Cell* cell, int x, int y, int hardness) {
    cell->x = x;
    cell->y = y;
    cell->hardness = hardness;

    if (hardness == 0) {
        cell->weight = 1;
    } else {
        cell->weight = 1 + (hardness / 85);
    }

    cell->state = 0; // Not in heap 
}

void initializeCells(char Grid[GH][GW], Cell celllog[GH][GW]) {
    int index = 0;
    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            if (Grid[i][j] == '#' || Grid[i][j] == '.' || Grid[i][j] == '<' || Grid[i][j] == '>' || Grid[i][j] == '@') {
                assignCell(&celllog[i][j], j, i, 0);
            } else {
                assignCell(&celllog[i][j], j, i, 255);
            }
            index++;
        }
    }
    // printf("CELL INITIALIZATION COMPLETED!\n");
}