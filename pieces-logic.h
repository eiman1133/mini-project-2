#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>
using namespace std;

const int P_ROWS = 20;
const int P_COLS = 10;
const int P_COUNT = 7;
const int P_BOX = 4;
const int P_COLORS = 8;

int currentPiece = 0;
char currentShape[P_BOX][P_BOX];
int pieceRow = 0;
int pieceCol = 3;
int fallTimer = 0;

void spawnPiece(int p, char pieces[P_COUNT][P_BOX][P_BOX]) {
    currentPiece = p;
    pieceRow = 0;
    pieceCol = 3;
    for (int r = 0; r < P_BOX; r++) {
        for (int c = 0; c < P_BOX; c++) {
            currentShape[r][c] = pieces[p][r][c];
        }
    }
}

bool canPlace(char shape[P_BOX][P_BOX], int targetRow, int targetCol, int board[P_ROWS][P_COLS]) {
    for (int r = 0; r < P_BOX; r++) {
        for (int c = 0; c < P_BOX; c++) {
            if (shape[r][c] == '#') {
                int boardR = targetRow + r;
                int boardC = targetCol + c;

                if (boardC < 0 || boardC >= P_COLS || boardR >= P_ROWS) {
                    return false;
                }
                if (boardR >= 0 && board[boardR][boardC] != 0) {
                    return false;
                }
            }
        }
    }
    return true;
}

void rotatePiece(int board[P_ROWS][P_COLS]) {
    char temp[P_BOX][P_BOX];
    for (int r = 0; r < P_BOX; r++) {
        for (int c = 0; c < P_BOX; c++) {
            temp[r][c] = currentShape[3 - c][r];
        }
    }

    if (canPlace(temp, pieceRow, pieceCol, board)) {
        for (int r = 0; r < P_BOX; r++) {
            for (int c = 0; c < P_BOX; c++) {
                currentShape[r][c] = temp[r][c];
            }
        }
    }
}

void handlePieceKeys(sf::Keyboard::Key code, int board[P_ROWS][P_COLS], char pieces[P_COUNT][P_BOX][P_BOX]) {
    if (code == sf::Keyboard::Key::Left || code == sf::Keyboard::Key::A) {
        if (canPlace(currentShape, pieceRow, pieceCol - 1, board)) pieceCol--;
    }
    if (code == sf::Keyboard::Key::Right || code == sf::Keyboard::Key::D) {
        if (canPlace(currentShape, pieceRow, pieceCol + 1, board)) pieceCol++;
    }
    if (code == sf::Keyboard::Key::Down || code == sf::Keyboard::Key::S) {
        if (canPlace(currentShape, pieceRow + 1, pieceCol, board)) pieceRow++;
    }
    if (code == sf::Keyboard::Key::Up || code == sf::Keyboard::Key::W) {
        rotatePiece(board);
    }
}

void drawActivePiece(sf::RenderWindow& window, sf::Color colors[P_COLORS], float boardX, float boardY, float cell) {
    sf::RectangleShape block({ cell - 2, cell - 2 });
    block.setFillColor(colors[currentPiece + 1]);

    for (int r = 0; r < P_BOX; r++) {
        for (int c = 0; c < P_BOX; c++) {
            if (currentShape[r][c] == '#') {
                block.setPosition({ boardX + (pieceCol + c) * cell + 1, boardY + (pieceRow + r) * cell + 1 });
                window.draw(block);
            }
        }
    }
}