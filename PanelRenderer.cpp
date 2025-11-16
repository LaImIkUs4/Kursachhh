#include "PanelRenderer.h"

PanelRenderer::PanelRenderer(sf::Font& fontRef) : font(fontRef) {
    setupPanels();
}

void PanelRenderer::setupPanels() {
    // Увеличиваем панель дисциплин для 4 рядов
    disciplinePanel.setSize(sf::Vector2f(1200.0f, 350.0f));
    disciplinePanel.setPosition(50.0f, 50.0f);
    disciplinePanel.setFillColor(sf::Color(255, 255, 200, 200));
    disciplinePanel.setOutlineColor(sf::Color::Black);
    disciplinePanel.setOutlineThickness(2);

    // Панель студентов сдвигаем ниже
    studentPanel.setSize(sf::Vector2f(1150.0f, 250.0f));
    studentPanel.setPosition(50.0f, 420.0f);
    studentPanel.setFillColor(sf::Color(200, 255, 200, 200));
    studentPanel.setOutlineColor(sf::Color::Black);
    studentPanel.setOutlineThickness(2);

    // Панель статистики
    statsPanel.setSize(sf::Vector2f(320.0f, 250.0f));
    statsPanel.setPosition(1280.0f, 50.0f);
    statsPanel.setFillColor(sf::Color(200, 200, 255, 220));
    statsPanel.setOutlineColor(sf::Color::Black);
    statsPanel.setOutlineThickness(2);
}

void PanelRenderer::drawPanels(sf::RenderWindow& window) {
    window.draw(disciplinePanel);
    window.draw(studentPanel);
    window.draw(statsPanel);
}