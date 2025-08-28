#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

const int WIN_W = 1100;
const int WIN_H = 700;

const int MAX_DOCKS = 6;
const int DOCK_COLS = 2;
const int DOCK_ROWS = 3;

struct Dock {
    sf::RectangleShape shape;
    bool occupied = false;
};

sf::RectangleShape createDock(int index) {
    int colWidth  = 240;
    int rowHeight = 150;
    int marginX   = WIN_W - 300 - (colWidth * DOCK_COLS) - 20;
    int marginY   = 80 + 20;

    int row = index / DOCK_COLS;
    int col = index % DOCK_COLS;

    sf::RectangleShape rect(sf::Vector2f(colWidth, rowHeight));
    rect.setPosition(marginX + col * (colWidth + 20), marginY + row * (rowHeight + 18));
    rect.setFillColor(sf::Color(0, 150, 0));  // dark green
    rect.setOutlineColor(sf::Color::White);
    rect.setOutlineThickness(2);

    return rect;
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "Port Ship Management System - SFML Version");

    // Water background
    sf::RectangleShape water(sf::Vector2f(WIN_W - 300, WIN_H - 100));
    water.setPosition(0, 80);
    water.setFillColor(sf::Color::Cyan);

    // Docks
    std::vector<Dock> docks;
    for (int i = 0; i < MAX_DOCKS; ++i) {
        Dock d;
        d.shape = createDock(i);
        docks.push_back(d);
    }

    // Ship rectangle
    sf::RectangleShape ship(sf::Vector2f(80, 20));
    ship.setFillColor(sf::Color::Blue);
    float shipX = 10;
    float shipY = docks[0].shape.getPosition().y + 40;

    bool animating = true;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::Black);
        window.draw(water);

        for (const auto& dock : docks)
            window.draw(dock.shape);

        if (animating) {
            if (shipX < docks[0].shape.getPosition().x + 10) {
                shipX += 2.5f;
                ship.setPosition(shipX, shipY);
            } else {
                animating = false;
            }
        }

        window.draw(ship);
        window.display();
    }

    return 0;
}
