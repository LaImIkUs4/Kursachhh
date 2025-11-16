#pragma once
#include <SFML/Graphics.hpp>
#include "University.h"

class DisciplineRenderer {
private:
    sf::Font& font;

public:
    DisciplineRenderer(sf::Font& fontRef);
    std::wstring stringToWide(const std::string& str);
    void drawDisciplines(sf::RenderWindow& window, const std::vector<Discipline>& disciplines, int currentDay);
};