#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include "piece_logic.h"
#include "side_panel.h"
using namespace std;

// Feature 7: Named constants for game states
const int MENU = 0;
const int PLAYING = 1;
const int GAME_OVER = 2;

int gameState = MENU;
string menuStatusMsg = "";

// Feature 8: Empty savegame.txt when game finishes
void clearSavedGame() {
    ofstream fout("savegame.txt");
    fout.close();
}

// Feature 8: Save score, lines, level, nextPiece, and 20x10 board (exact 22-line format)
void saveGame(int board[ROWS][COLS]) {
    ofstream fout("savegame.txt");
    fout << score << " " << linesCleared << " " << level << "\n";
    fout << nextPiece << "\n";
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            fout << board[r][c];
            if (c < COLS - 1) fout << " ";
        }
        fout << "\n";
    }
    fout.close();
}

// Feature 8: Load saved game; saved nextPiece starts falling and a new nextPiece is chosen
bool loadGame(int board[ROWS][COLS], char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE]) {
    ifstream fin("savegame.txt");
    if (!fin) return false;

    int savedScore, savedLines, savedLevel, savedNext;
    if (!(fin >> savedScore >> savedLines >> savedLevel >> savedNext)) {
        fin.close();
        return false;
    }

    int tempBoard[ROWS][COLS];
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (!(fin >> tempBoard[r][c])) {
                fin.close();
                return false;
            }
        }
    }
    fin.close();

    score = savedScore;
    linesCleared = savedLines;
    level = savedLevel;
    fallDelay = 30 - (level - 1) * 5;
    if (fallDelay < 5) fallDelay = 5;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = tempBoard[r][c];
        }
    }

    holdPiece = -1;
    spawnPiece(savedNext, pieces);
    nextPiece = rand() % NUM_PIECES;
    return true;
}

// Feature 7: Start fresh game
void startNewGame(int board[ROWS][COLS], char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE]) {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            board[r][c] = 0;
        }
    }
    score = 0;
    linesCleared = 0;
    level = 1;
    fallDelay = 30;
    holdPiece = -1;
    menuStatusMsg = "";
    spawnPiece(rand() % NUM_PIECES, pieces);
    nextPiece = rand() % NUM_PIECES;
}

void drawMenuScreen(sf::RenderWindow& window, sf::Font& font) {
    window.clear(sf::Color(15, 15, 30));
    drawPanelText(window, font, "TETRIS", 175.f, 90.f, 48, sf::Color::Cyan);
    drawPanelText(window, font, " New Game", 165.f, 230.f, 24, sf::Color::White);
    drawPanelText(window, font, " Continue", 165.f, 285.f, 24, sf::Color::Green);
    drawPanelText(window, font, " Exit", 165.f, 340.f, 24, sf::Color(200, 200, 200));

    if (!menuStatusMsg.empty()) {
        drawPanelText(window, font, menuStatusMsg, 175.f, 420.f, 22, sf::Color::Yellow);
    }
    window.display();
}

void drawGameOverScreen(sf::RenderWindow& window, sf::Font& font) {
    sf::RectangleShape overlay({ 520.f, 640.f });
    overlay.setFillColor(sf::Color(15, 15, 30, 220));
    window.draw(overlay);

    drawPanelText(window, font, "GAME OVER", 130.f, 180.f, 44, sf::Color::Red);
    drawPanelText(window, font, "Final Score: " + to_string(score), 160.f, 265.f, 24, sf::Color::White);
    drawPanelText(window, font, "Press Enter for Main Menu", 120.f, 340.f, 22, sf::Color::Cyan);
}
