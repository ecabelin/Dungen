#pragma once

void generateGrid(char Grid[GH][GW]) {
    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            Grid[i][j] = ' ';
        }
    }

    for (int i = 0; i < GH; i++) {
        Grid[i][0] = '|';
        Grid[i][GW - 1] = '|';
    }

    for (int j = 0; j < GW; j++) {
        if (j == 0 || j == GW - 1) {
            Grid[0][j] = '#';
            Grid[GH - 1][j] = '#';
        } else {
            Grid[0][j] = '-';
            Grid[GH - 1][j] = '-';
        }
    }
}

void loadGrid(char Grid[GH][GW], Cell* celllog) {
    int index = 0;
    for (int i = 1; i < GH - 1; i++) {
        for (int j = 1; j < GW - 1; j++) {
            if (celllog[index].hardness > 0) {
                Grid[i][j] = ' ';
            } else {
                Grid[i][j] = '#';
            }
            index++;
        }
    }

    for (int i = 0; i < GH; i++) {
        Grid[i][0] = '|';
        Grid[i][GW - 1] = '|';
    }

    for (int j = 0; j < GW; j++) {
        if (j == 0 || j == GW - 1) {
            Grid[0][j] = '#';
            Grid[GH - 1][j] = '#';
        } else {
            Grid[0][j] = '-';
            Grid[GH - 1][j] = '-';
        }
    }
}

void printGrid(char Grid[GH][GW]) {
    for (int i = 0; i < GH; i++) {
        for (int j = 0; j < GW; j++) {
            printf("%c", Grid[i][j]);
        }
        printf("\n");
    }
}

