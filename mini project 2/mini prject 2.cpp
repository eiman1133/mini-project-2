#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <ctime>
#include "piece_logic.h"
#include "line_clear.h"
#include "side_panel.h"
#include "game_states.h"
using namespace std;

const float CELL = 30.f;
const float BOARD_X = 20.f;
const float BOARD_Y = 20.f;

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

// Feature 2: Load the 7 pieces from pieces.txt (shows error if missing)
bool loadPieces() {
    ifstream fin("pieces.txt");
    if (!fin) {
        cout << "Error: pieces.txt is missing!" << endl;
        return false;
    }

    int count = 0;
    fin >> count;
    for (int p = 0; p < NUM_PIECES; p++) {
        for (int r = 0; r < BOX_SIZE; r++) {
            for (int c = 0; c < BOX_SIZE; c++) {
                if (!(fin >> pieces[p][r][c])) {
                    cout << "Error: pieces.txt is incomplete or corrupted!" << endl;
                    fin.close();
                    return false;
                }
            }
        }
    }
    fin.close();
    return true;
}

void lockPiece() {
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
        clearSavedGame();
        gameState = GAME_OVER;
    }
}

void handleInput(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            switch (gameState) {
            case MENU:
                if (key->code == sf::Keyboard::Key::Num1) {
                    startNewGame(board, pieces);
                    gameState = PLAYING;
                }
                else if (key->code == sf::Keyboard::Key::Num2) {
                    if (loadGame(board, pieces)) {
                        menuStatusMsg = "";
                        gameState = PLAYING;
                    }
                    else {
                        menuStatusMsg = "No saved game";
                    }
                }
                else if (key->code == sf::Keyboard::Key::Num3) {
                    window.close();
                }
                break;

            case PLAYING:
                if (key->code == sf::Keyboard::Key::Escape) {
                    saveGame(board);
                    menuStatusMsg = "";
                    gameState = MENU;
                }
                else if (key->code == sf::Keyboard::Key::Space) {
                    while (canPlace(currentShape, pieceRow + 1, pieceCol, board)) {
                        pieceRow++;
                    }
                    lockPiece();
                }
                else {
                    handlePieceKeys(key->code, board, pieces, nextPiece);
                }
                break;

            case GAME_OVER:
                if (key->code == sf::Keyboard::Key::Enter) {
                    menuStatusMsg = "";
                    gameState = MENU;
                }
                break;
            }
        }
    }
}

void updateGame() {
    switch (gameState) {
    case MENU:
        break;

    case PLAYING:
        fallTimer++;
        if (fallTimer >= fallDelay) {
            fallTimer = 0;
            if (canPlace(currentShape, pieceRow + 1, pieceCol, board)) {
                pieceRow++;
            }
            else {
                lockPiece();
            }
        }
        break;

    case GAME_OVER:
        break;
    }
}

void drawBoard(sf::RenderWindow& window) {
    sf::RectangleShape cell({ CELL - 2, CELL - 2 });
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            cell.setFillColor(colors[board[r][c]]);
            cell.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
            window.draw(cell);
        }
    }
}

void drawGame(sf::RenderWindow& window, sf::Font& font) {
    switch (gameState) {
    case MENU:
        drawMenuScreen(window, font);
        break;

    case PLAYING:
        window.clear(sf::Color(15, 15, 30));
        drawBoard(window);
        drawShadowPiece(window, board, colors, BOARD_X, BOARD_Y, CELL);
        drawActivePiece(window, colors, BOARD_X, BOARD_Y, CELL);
        drawSidePanel(window, font, pieces, colors);
        window.display();
        break;

    case GAME_OVER:
        window.clear(sf::Color(15, 15, 30));
        drawBoard(window);
        drawSidePanel(window, font, pieces, colors);
        drawGameOverScreen(window, font);
        window.display();
        break;
    }
}

int main() {
    srand(static_cast<unsigned>(time(0)));

    if (!loadPieces()) {
        return 1;
    }

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        font.openFromFile("C:\\Windows\\Fonts\\arial.ttf");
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
