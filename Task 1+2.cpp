#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
using namespace std;

// 1. Constants
const int ROWS = 20;
const int COLS = 10;
const float CELL = 30.f;
const float BOARD_X = 20.f;
const float BOARD_Y = 20.f;
const int NUM_PIECES = 7;
const int BOX_SIZE = 4;
const int NUM_COLORS = 8;

// 2. Game Data
int board[ROWS][COLS] = { 0 };
char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE];

// 8 SFML Colors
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

// Load the 7 pieces from pieces.txt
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

// Input
void handleInput(sf::RenderWindow& window) {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }
    }
}

// Update
void updateGame() {
}

// Draw the 20x10 board
void drawGame(sf::RenderWindow& window) {
    window.clear(sf::Color(15, 15, 30));

    sf::RectangleShape cell({ CELL - 2, CELL - 2 });

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int colorIndex = board[r][c];
            cell.setFillColor(colors[colorIndex]);
            cell.setPosition({ BOARD_X + c * CELL + 1, BOARD_Y + r * CELL + 1 });
            window.draw(cell);
        }
    }

    window.display();
}

// Main Window and Game Loop
int main() {
    if (!loadPieces()) {
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({ 520, 640 }), "Tetris");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        handleInput(window);
        updateGame();
        drawGame(window);
    }

    return 0;
}
