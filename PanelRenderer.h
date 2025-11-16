#pragma once
#include <SFML/Graphics.hpp>
#include "University.h"

class PanelRenderer {
private:
    sf::Font& font;
    sf::RectangleShape disciplinePanel;
    sf::RectangleShape studentPanel;
    sf::RectangleShape statsPanel;

public:
    PanelRenderer(sf::Font& fontRef);
    void setupPanels();
    void drawPanels(sf::RenderWindow& window); // Добавляем объявление
};