#pragma once
#include <SFML/Graphics.hpp>
#include "University.h"

class StatisticsRenderer {
private:
    sf::Font& font;

public:
    StatisticsRenderer(sf::Font& fontRef);
    void drawStatistics(sf::RenderWindow& window, const University& university, double avgKnowledge);
};