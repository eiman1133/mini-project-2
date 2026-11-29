#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

const int S_ROWS = 20;
const int S_COLS = 10;

// Task 7: Game States
const int STATE_MENU = 0;
const int STATE_PLAYING = 1;
const int STATE_GAME_OVER = 2;

int gameState = STATE_MENU;
int menuSelection = 0; // 0 = New Game, 1 = Continue, 2 = Exit
string menuMessage = "";

// Reset board and stats when starting a New Game
void startNewGame(int board[S_ROWS][S_COLS], int& score, int& linesCleared, int& level, int& fallDelay, bool& isGameOver) {
    for (int r = 0; r < S_ROWS; r++) {
        for (int c = 0; c < S_COLS; c++) {
            board[r][c] = 0;
        }
    }
    score = 0;
    linesCleared = 0;
    level = 1;
    fallDelay = 30;
    isGameOver = false;
    menuMessage = "";
}

// Helper to draw menu text
void drawMenuLabel(sf::RenderWindow& window, sf::Font& font, string str, float x, float y, int size, sf::Color col = sf::Color::White) {
    sf::Text text(font, str, size);
    text.setFillColor(col);
    text.setPosition({ x, y });
    window.draw(text);
}

// Task 7: Draw Main Menu Screen
void drawMainMenu(sf::RenderWindow& window, sf::Font& font) {
    drawMenuLabel(window, font, "TETRIS", 175.f, 90.f, 48, sf::Color::Cyan);

    string options = { "New Game", "Continue", "Exit" };
    for (int i = 0; i < 3; i++) {
        sf::Color color = (menuSelection == i) ? sf::Color::Yellow : sf::Color::White;
        string arrow = (menuSelection == i) ? "> " : "  ";
        drawMenuLabel(window, font, arrow + options[i], 165.f, 230.f + i * 55.f, 28, color);
    }

    if (menuMessage != "") {
        drawMenuLabel(window, font, menuMessage, 165.f, 430.f, 22, sf::Color::Red);
    }
}

// Task 7: Draw Game Over Screen
void drawGameOverScreen(sf::RenderWindow& window, sf::Font& font, int finalScore) {
    drawMenuLabel(window, font, "GAME OVER", 125.f, 180.f, 44, sf::Color::Red);
    drawMenuLabel(window, font, "Final Score: " + to_string(finalScore), 155.f, 270.f, 26, sf::Color::White);
    drawMenuLabel(window, font, "Press ENTER for Menu", 135.f, 350.f, 22, sf::Color::Yellow);
}#pragma once
