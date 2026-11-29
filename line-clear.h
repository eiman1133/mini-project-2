#pragma once
using namespace std;

const int F5_ROWS = 20;
const int F5_COLS = 10;
const int TOP_ROW = 0;

// Feature 5: Scan for full rows, shift above rows down, and return points
int clearFullLines(int board[F5_ROWS][F5_COLS], int& totalLines) {
    int clearedNow = 0;

    for (int r = F5_ROWS - 1; r >= 0; r--) {
        bool isFull = true;
        for (int c = 0; c < F5_COLS; c++) {
            if (board[r][c] == 0) {
                isFull = false;
                break;
            }
        }

        if (isFull) {
            clearedNow++;
            for (int above = r; above > 0; above--) {
                for (int c = 0; c < F5_COLS; c++) {
                    board[above][c] = board[above - 1][c];
                }
            }
            for (int c = 0; c < F5_COLS; c++) {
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