#pragma once
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include "piece_logic.h"
#include "side_panel.h"
using namespace std;

// Game Screens: 0 = Main Menu, 1 = Playing, 2 = Paused, 3 = Game Over
int gameState = 0;
int highScores[5] = { 0, 0, 0, 0, 0 };

void loadHighScores() {
    ifstream fin("highscores.txt");
    if (!fin) return;
    for (int i = 0; i < 5; i++) {
        fin >> highScores[i];
    }
    fin.close();
}

void saveHighScore(int newScore) {
    loadHighScores();
    for (int i = 0; i < 5; i++) {
        if (newScore > highScores[i]) {
            for (int j = 4; j > i; j--) {
                highScores[j] = highScores[j - 1];
            }
            highScores[i] = newScore;
            break;
        }
    }
    ofstream fout("highscores.txt");
    for (int i = 0; i < 5; i++) {
        fout << highScores[i] << "\n";
    }
    fout.close();
}

bool hasSavedGame() {
    ifstream fin("savegame.txt");
    bool exists = fin.good();
    fin.close();
    return exists;
}

void saveCurrentGame(int board[P_ROWS][P_COLS]) {
    ofstream fout("savegame.txt");
    fout << score << " " << linesCleared << " " << level << " " << fallDelay << "\n";
    fout << currentPiece << " " << nextPiece << " " << pieceRow << " " << pieceCol << "\n";
    for (int r = 0; r < P_BOX; r++) {
        for (int c = 0; c < P_BOX; c++) {
            fout << currentShape[r][c];
        }
        fout << "\n";
    }
    for (int r = 0; r < P_ROWS; r++) {
        for (int c = 0; c < P_COLS; c++) {
            fout << board[r][c] << " ";
        }
        fout << "\n";
    }
    fout.close();
}

bool loadSavedGame(int board[P_ROWS][P_COLS]) {
    ifstream fin("savegame.txt");
    if (!fin) return false;
    fin >> score >> linesCleared >> level >> fallDelay;
    fin >> currentPiece >> nextPiece >> pieceRow >> pieceCol;
    for (int r = 0; r < P_BOX; r++) {
        for (int c = 0; c < P_BOX; c++) {
            fin >> currentShape[r][c];
        }
    }
    for (int r = 0; r < P_ROWS; r++) {
        for (int c = 0; c < P_COLS; c++) {
            fin >> board[r][c];
        }
    }
    fin.close();
    isGameOver = false;
    return true;
}

void resetNewGame(int board[P_ROWS][P_COLS], char pieces[P_COUNT][P_BOX][P_BOX]) {
    for (int r = 0; r < P_ROWS; r++) {
        for (int c = 0; c < P_COLS; c++) {
            board[r][c] = 0;
        }
    }
    score = 0;
    linesCleared = 0;
    level = 1;
    fallDelay = 30;
    isGameOver = false;
    spawnPiece(rand() % P_COUNT, pieces);
    nextPiece = rand() % P_COUNT;
}

void drawMenuOverlay(sf::RenderWindow& window, sf::Font& font) {
    sf::RectangleShape overlay({ 520.f, 640.f });
    overlay.setFillColor(sf::Color(15, 15, 30, 230));
    window.draw(overlay);

    if (gameState == 0) {
        drawPanelText(window, font, "TETRIS", 175.f, 70.f, 48, sf::Color::Cyan);
        drawPanelText(window, font, "[1] Start New Game", 140.f, 180.f, 22, sf::Color::White);
        if (hasSavedGame()) {
            drawPanelText(window, font, "[2] Continue Saved Game", 140.f, 225.f, 22, sf::Color::Green);
        }
        drawPanelText(window, font, "[Esc] Exit", 140.f, 270.f, 22, sf::Color(200, 200, 200));

        drawPanelText(window, font, "TOP 5 HIGH SCORES", 150.f, 360.f, 20, sf::Color::Yellow);
        for (int i = 0; i < 5; i++) {
            drawPanelText(window, font, to_string(i + 1) + ".  " + to_string(highScores[i]), 200.f, 400.f + i * 32.f, 20);
        }
    }
    else if (gameState == 2) {
        drawPanelText(window, font, "PAUSED", 175.f, 140.f, 44, sf::Color::Yellow);
        drawPanelText(window, font, "[P] Resume Game", 150.f, 240.f, 22, sf::Color::White);
        drawPanelText(window, font, "[S] Save & Quit to Menu", 150.f, 290.f, 22, sf::Color::Green);
        drawPanelText(window, font, "[Q] Quit Without Saving", 150.f, 340.f, 22, sf::Color::Red);
    }
    else if (gameState == 3) {
        drawPanelText(window, font, "GAME OVER", 130.f, 140.f, 44, sf::Color::Red);
        drawPanelText(window, font, "Final Score: " + to_string(score), 160.f, 230.f, 24, sf::Color::White);
        drawPanelText(window, font, "[R] Play Again", 160.f, 300.f, 22, sf::Color::Cyan);
        drawPanelText(window, font, "[M] Main Menu", 160.f, 350.f, 22, sf::Color::White);
    }
}