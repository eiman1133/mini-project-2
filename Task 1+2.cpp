#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <ctime>
#include "piece_logic.h"
#include "line_clear.h"
#include "side_panel.h"
#include "game_states.h"
using namespace std;

const int ROWS = 20;
const int COLS = 10;
const float CELL = 30.f;
const float BOARD_X = 20.f;
const float BOARD_Y = 20.f;
const int NUM_PIECES = 7;
const int BOX_SIZE = 4;
const int NUM_COLORS = 8;

int board[ROWS][COLS] = { 0 };
char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE];

sf::Color colors[NUM_COLORS] = {
    sf::Color(25, 25, 45),   // 0: empty
    sf::Color::Cyan,         // 1: I
    sf::Color::Yellow,       // 2: O
    sf::Color(170, 90, 255), // 3: T
    sf::Color::Green,        // 4: S
    sf::Color::Red,          // 5: Z
    sf::Color::Blue,         // 6: J
    sf::Color(255, 150, 0)   // 7: L
};

void setDefaultPieces() {
    const char defaultShapes[NUM_PIECES][BOX_SIZE][BOX_SIZE + 1] = {
        { "....", "####", "....", "...." },
        { "....", ".##.", ".##.", "...." },
        { "....", ".#..", "###.", "...." },
        { "....", ".##.", "##..", "...." },
        { "....", "##..", ".##.", "...." },
        { "....", "#...", "###.", "...." },
        { "....", "..#.", "###.", "...." }
    };

    for (int p = 0; p < NUM_PIECES; p++) {
        for (int r = 0; r < BOX_SIZE; r++) {
            for (int c = 0; c < BOX_SIZE; c++) {
                pieces[p][r][c] = defaultShapes[p][r][c];
            }
        }
    }
}

bool loadPieces() {
    setDefaultPieces();
    ifstream fin("pieces.txt");
    if (!fin) return true;

    int count = 0;
    if (!(fin >> count) || count != NUM_PIECES) return true;

    for (int p = 0; p < NUM_PIECES; p++) {
        for (int r = 0; r < BOX_SIZE; r++) {
            for (int c = 0; c < BOX_SIZE; c++) {
                char ch;
                if (!(fin >> ch)) {
                    setDefaultPieces();
                    return true;
                }
                pieces[p][r][c] = ch;
            }
        }
    }
    fin.close();
    return true;
}

void lockClearAndSpawn() {
    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            if (currentShape[r][c] == '#') {
                board[pieceRow + r][pieceCol + c] = currentPiece + 1;
            }
        }
    }
    score += clearFullLines(board, linesCleared);
    updateLevelAndSpeed();
    spawnPiece(nextPiece, pieces);
    nextPiece = rand() % NUM_PIECES;

    if (!canPlace(currentShape, pieceRow, pieceCol, board)) {
        isGameOver = true;
        gameState = 3;
        saveHighScore(score);
        deleteSavedGame();
    }
}

void handleInput(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (gameState == 0) {
                if (key->code == sf::Keyboard::Key::Num1) {
                    resetNewGame(board, pieces);
                    gameState = 1;
                }
                else if (key->code == sf::Keyboard::Key::Num2 && hasSavedGame()) {
                    if (loadSavedGame(board)) {
                        gameState = 1;
                    }
                }
                else if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
            }
            else if (gameState == 1) {
                if (key->code == sf::Keyboard::Key::P) {
                    gameState = 2;
                }
                else if (key->code == sf::Keyboard::Key::Space) {
                    while (canPlace(currentShape, pieceRow + 1, pieceCol, board)) {
                        pieceRow++;
                    }
                    lockClearAndSpawn();
                }
                else {
                    handlePieceKeys(key->code, board, pieces);
                }
            }
            else if (gameState == 2) {
                if (key->code == sf::Keyboard::Key::P) {
                    gameState = 1;
                }
                else if (key->code == sf::Keyboard::Key::S) {
                    saveCurrentGame(board);
                    loadHighScores();
                    gameState = 0;
                }
                else if (key->code == sf::Keyboard::Key::Q) {
                    loadHighScores();
                    gameState = 0;
                }
            }
            else if (gameState == 3) {
                if (key->code == sf::Keyboard::Key::R) {
                    resetNewGame(board, pieces);
                    gameState = 1;
                }
                else if (key->code == sf::Keyboard::Key::M) {
                    loadHighScores();
                    gameState = 0;
                }
            }
        }
    }
}

void updateGame() {
    if (gameState != 1 || isGameOver) return;

    fallTimer++;
    if (fallTimer >= fallDelay) {
        fallTimer = 0;
        if (canPlace(currentShape, pieceRow + 1, pieceCol, board)) {
            pieceRow++;
        }
        else {
            lockClearAndSpawn();
        }
    }
}

void drawGame(sf::RenderWindow& window, sf::Font& font) {
    window.clear(sf::Color(15, 15, 30));

    sf::RectangleShape cell({ CELL - 2, CELL - 2 });
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            cell.setFillColor(colors[board[r][c]]);
            cell.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
            window.draw(cell);
        }
    }

    drawActivePiece(window, colors, BOARD_X, BOARD_Y, CELL);
    drawSidePanel(window, font, pieces, colors);

    if (gameState != 1) {
        drawMenuOverlay(window, font);
    }

    window.display();
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    loadPieces();
    loadHighScores();

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        font.openFromFile("C:\\Windows\\Fonts\\arial.ttf");
    }

    spawnPiece(rand() % NUM_PIECES, pieces);
    nextPiece = rand() % NUM_PIECES;

    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        handleInput(window);
        updateGame();
        drawGame(window, font);
    }

    return 0;
}