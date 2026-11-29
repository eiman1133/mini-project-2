#pragma once
#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

const int F6_COUNT = 7;
const int F6_BOX = 4;
const int F6_COLORS = 8;

int score = 0;
int linesCleared = 0;
int level = 1;
int fallDelay = 30;
int nextPiece = 0;
bool isGameOver = false;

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

void drawSidePanel(sf::RenderWindow& window, sf::Font& font, char pieces[F6_COUNT][F6_BOX][F6_BOX], sf::Color colors[F6_COLORS]) {
    drawPanelText(window, font, "SCORE", 350.f, 30.f, 20, sf::Color::Cyan);
    drawPanelText(window, font, to_string(score), 350.f, 60.f, 24);

    drawPanelText(window, font, "LINES", 350.f, 120.f, 20, sf::Color::Cyan);
    drawPanelText(window, font, to_string(linesCleared), 350.f, 150.f, 24);

    drawPanelText(window, font, "LEVEL", 350.f, 210.f, 20, sf::Color::Cyan);
    drawPanelText(window, font, to_string(level), 350.f, 240.f, 24);

    drawPanelText(window, font, "NEXT", 350.f, 310.f, 20, sf::Color::Cyan);

    sf::RectangleShape mini({ 23.f, 23.f });
    mini.setFillColor(colors[nextPiece + 1]);
    for (int r = 0; r < F6_BOX; r++) {
        for (int c = 0; c < F6_BOX; c++) {
            if (pieces[nextPiece][r][c] == '#') {
                mini.setPosition({ 350.f + c * 25.f, 350.f + r * 25.f });
                window.draw(mini);
            }
        }
    }

    drawPanelText(window, font, "[P] Pause", 350.f, 470.f, 16, sf::Color(180, 180, 200));

    if (isGameOver) {
        drawPanelText(window, font, "GAME OVER", 345.f, 510.f, 24, sf::Color::Red);
    }
}