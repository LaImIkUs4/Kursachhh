#pragma once
#include <SFML/Graphics.hpp>
#include "SimulationModel.h"
#include "UniversityRenderer.h"
#include "Buttons.h"
#include "InputPanel.h"

class Application {
private:
    sf::RenderWindow window;
    SimulationModel simulation;
    UniversityRenderer renderer;
    ButtonManager buttonManager;
    InputPanel inputPanel;
    sf::Font font;
    sf::Text statusText;
    sf::Text hintText;

public:
    Application();
    bool initialize();
    void run();

private:
    void setRussianConsole();
    void setRussianLocale();
    void handleEvents();
    void update();
    void render();
    void setupUI();
    void createButtons();
    void handleHotkeys(sf::Event event);
    void updateStatusText();
};