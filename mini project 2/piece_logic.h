#pragma once
#include <SFML/Graphics.hpp>
#include <cstdlib>
using namespace std;

const int ROWS = 20;
const int COLS = 10;
const int NUM_PIECES = 7;
const int BOX_SIZE = 4;
const int NUM_COLORS = 8;

int currentPiece = 0;
char currentShape[BOX_SIZE][BOX_SIZE];
int pieceRow = 0;
int pieceCol = 3;
int fallTimer = 0;

// Bonus: Hold piece state
int holdPiece = -1;
bool canHold = true;

void spawnPiece(int p, char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE]) {
    currentPiece = p;
    pieceRow = 0;
    pieceCol = 3;
    canHold = true;
    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            currentShape[r][c] = pieces[p][r][c];
        }
    }
}

bool canPlace(char shape[BOX_SIZE][BOX_SIZE], int targetRow, int targetCol, int board[ROWS][COLS]) {
    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            if (shape[r][c] == '#') {
                int boardR = targetRow + r;
                int boardC = targetCol + c;
                if (boardC < 0 || boardC >= COLS || boardR >= ROWS) {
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

void rotatePiece(int board[ROWS][COLS]) {
    char temp[BOX_SIZE][BOX_SIZE];
    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            temp[r][c] = currentShape[3 - c][r];
        }
    }
    if (canPlace(temp, pieceRow, pieceCol, board)) {
        for (int r = 0; r < BOX_SIZE; r++) {
            for (int c = 0; c < BOX_SIZE; c++) {
                currentShape[r][c] = temp[r][c];
            }
        }
    }
}

// Bonus: Hold current piece with C (once per piece)
void holdCurrentPiece(char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE], int& nextPiece) {
    if (!canHold) return;

    if (holdPiece == -1) {
        holdPiece = currentPiece;
        spawnPiece(nextPiece, pieces);
        nextPiece = rand() % NUM_PIECES;
    }
    else {
        int temp = holdPiece;
        holdPiece = currentPiece;
        spawnPiece(temp, pieces);
    }
    canHold = false;
}

void handlePieceKeys(sf::Keyboard::Key code, int board[ROWS][COLS], char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE], int& nextPiece) {
    if (code == sf::Keyboard::Key::Left || code == sf::Keyboard::Key::A) {
        if (canPlace(currentShape, pieceRow, pieceCol - 1, board)) pieceCol--;
    }
    else if (code == sf::Keyboard::Key::Right || code == sf::Keyboard::Key::D) {
        if (canPlace(currentShape, pieceRow, pieceCol + 1, board)) pieceCol++;
    }
    else if (code == sf::Keyboard::Key::Down || code == sf::Keyboard::Key::S) {
        if (canPlace(currentShape, pieceRow + 1, pieceCol, board)) pieceRow++;
    }
    else if (code == sf::Keyboard::Key::Up || code == sf::Keyboard::Key::W) {
        rotatePiece(board);
    }
    else if (code == sf::Keyboard::Key::C) {
        holdCurrentPiece(pieces, nextPiece);
    }
}

// Bonus: Draw shadow outline where piece will land
void drawShadowPiece(sf::RenderWindow& window, int board[ROWS][COLS], sf::Color colors[NUM_COLORS], float boardX, float boardY, float cell) {
    int shadowRow = pieceRow;
    while (canPlace(currentShape, shadowRow + 1, pieceCol, board)) {
        shadowRow++;
    }

    sf::RectangleShape outline({ cell - 4, cell - 4 });
    outline.setFillColor(sf::Color::Transparent);
    outline.setOutlineThickness(2.f);
    outline.setOutlineColor(colors[currentPiece + 1]);

    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            if (currentShape[r][c] == '#') {
                outline.setPosition({ boardX + (pieceCol + c) * cell + 2, boardY + (shadowRow + r) * cell + 2 });
                window.draw(outline);
            }
        }
    }
}

void drawActivePiece(sf::RenderWindow& window, sf::Color colors[NUM_COLORS], float boardX, float boardY, float cell) {
    sf::RectangleShape block({ cell - 2, cell - 2 });
    block.setFillColor(colors[currentPiece + 1]);

    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            if (currentShape[r][c] == '#') {
                block.setPosition({ boardX + (pieceCol + c) * cell + 1, boardY + (pieceRow + r) * cell + 1 });
                window.draw(block);
            }
        }
    }
}
