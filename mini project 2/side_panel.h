#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "piece_logic.h"
using namespace std;

int score = 0;
int linesCleared = 0;
int level = 1;
int fallDelay = 30;
int nextPiece = 0;

void updateLevelAndSpeed() {
    level = (linesCleared / 10) + 1;
    fallDelay = 30 - (level - 1) * 5;
    if (fallDelay < 5) {
        fallDelay = 5;
    }
}

void drawPanelText(sf::RenderWindow& window, sf::Font& font, string label, float x, float y, int size, sf::Color col = sf::Color::White) {
    sf::Text text(font, label, size);
    text.setFillColor(col);
    text.setPosition({ x, y });
    window.draw(text);
}

void drawMiniPiece(sf::RenderWindow& window, int pieceIndex, char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE], sf::Color colors[NUM_COLORS], float startX, float startY) {
    if (pieceIndex < 0 || pieceIndex >= NUM_PIECES) return;

    sf::RectangleShape mini({ 20.f, 20.f });
    mini.setFillColor(colors[pieceIndex + 1]);
    for (int r = 0; r < BOX_SIZE; r++) {
        for (int c = 0; c < BOX_SIZE; c++) {
            if (pieces[pieceIndex][r][c] == '#') {
                mini.setPosition({ startX + c * 22.f, startY + r * 22.f });
                window.draw(mini);
            }
        }
    }
}

void drawSidePanel(sf::RenderWindow& window, sf::Font& font, char pieces[NUM_PIECES][BOX_SIZE][BOX_SIZE], sf::Color colors[NUM_COLORS]) {
    drawPanelText(window, font, "SCORE", 350.f, 20.f, 18, sf::Color::Cyan);
    drawPanelText(window, font, to_string(score), 350.f, 45.f, 22);

    drawPanelText(window, font, "LINES", 350.f, 95.f, 18, sf::Color::Cyan);
    drawPanelText(window, font, to_string(linesCleared), 350.f, 120.f, 22);

    drawPanelText(window, font, "LEVEL", 350.f, 170.f, 18, sf::Color::Cyan);
    drawPanelText(window, font, to_string(level), 350.f, 195.f, 22);

    drawPanelText(window, font, "NEXT", 350.f, 250.f, 18, sf::Color::Cyan);
    drawMiniPiece(window, nextPiece, pieces, colors, 350.f, 280.f);

    drawPanelText(window, font, "HOLD [C]", 350.f, 390.f, 18, sf::Color::Cyan);
    drawMiniPiece(window, holdPiece, pieces, colors, 350.f, 420.f);

    drawPanelText(window, font, "[Esc] Save & Menu", 345.f, 560.f, 15, sf::Color(180, 180, 200));
}
