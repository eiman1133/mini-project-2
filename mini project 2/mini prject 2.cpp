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

bool loadPieces() {
    ifstream fin("pieces.txt");
    if (!fin) {
        cout << "Error: pieces.txt not found!" << endl;
        return false;
    }
    int count;
    fin >> count;
    for (int p = 0; p < NUM_PIECES; p++) {
        for (int r = 0; r < BOX_SIZE; r++) {
            for (int c = 0; c < BOX_SIZE; c++) {
                fin >> pieces[p][r][c];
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
        gameState = STATE_GAME_OVER;
    }
}

void handleInput(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (gameState == STATE_MENU) {
                if (key->code == sf::Keyboard::Key::Up || key->code == sf::Keyboard::Key::W) {
                    menuSelection = (menuSelection + 2) % 3;
                }
                else if (key->code == sf::Keyboard::Key::Down || key->code == sf::Keyboard::Key::S) {
                    menuSelection = (menuSelection + 1) % 3;
                }
                else if (key->code == sf::Keyboard::Key::Enter) {
                    if (menuSelection == 0) { // New Game
                        startNewGame(board, score, linesCleared, level, fallDelay, isGameOver);
                        spawnPiece(rand() % NUM_PIECES, pieces);
                        nextPiece = rand() % NUM_PIECES;
                        gameState = STATE_PLAYING;
                    }
                    else if (menuSelection == 1) { // Continue (Task 8 placeholder)
                        menuMessage = "No saved game";
                    }
                    else if (menuSelection == 2) { // Exit
                        window.close();
                    }
                }
            }
            else if (gameState == STATE_PLAYING) {
                if (key->code == sf::Keyboard::Key::Space) {
                    while (canPlace(currentShape, pieceRow + 1, pieceCol, board)) {
                        pieceRow++;
                    }
                    lockClearAndSpawn();
                }
                else {
                    handlePieceKeys(key->code, board, pieces);
                }
            }
            else if (gameState == STATE_GAME_OVER) {
                if (key->code == sf::Keyboard::Key::Enter) {
                    gameState = STATE_MENU;
                }
            }
        }
    }
}

void updateGame() {
    if (gameState != STATE_PLAYING) return;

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

    if (gameState == STATE_MENU) {
        drawMainMenu(window, font);
    }
    else if (gameState == STATE_PLAYING) {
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
    }
    else if (gameState == STATE_GAME_OVER) {
        drawGameOverScreen(window, font, score);
    }

    window.display();
}

int main() {
    srand(static_cast<unsigned>(time(0)));
    if (!loadPieces()) return 1;

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        cout << "Error: arial.ttf not found!" << endl;
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        handleInput(window);
        updateGame();
        drawGame(window, font);
    }

    return 0;
}