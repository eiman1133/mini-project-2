#pragma once
#include "piece_logic.h"
using namespace std;

const int TOP_ROW = 0;

// Scan from bottom row upwards, shift rows down, and award 100/300/500/800
int clearFullLines(int board[ROWS][COLS], int& totalLines) {
    int clearedNow = 0;

    for (int r = ROWS - 1; r >= 0; r--) {
        bool isFull = true;
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 0) {
                isFull = false;
                break;
            }
        }

        if (isFull) {
            clearedNow++;
            for (int above = r; above > 0; above--) {
                for (int c = 0; c < COLS; c++) {
                    board[above][c] = board[above - 1][c];
                }
            }
            for (int c = 0; c < COLS; c++) {
                board[TOP_ROW][c] = 0;
            }
            r++; // Re-check the same row index
        }
    }

    totalLines += clearedNow;

    if (clearedNow == 1) return 100;
    if (clearedNow == 2) return 300;
    if (clearedNow == 3) return 500;
    if (clearedNow == 4) return 800;
    return 0;
}
