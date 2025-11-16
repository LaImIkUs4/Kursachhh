#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>
#include <string>

struct Button {
    sf::RectangleShape shape;
    sf::Text text;
    std::function<void()> action;
    bool isVisible;

    Button(const sf::Vector2f& size, const sf::Vector2f& position,
        const std::wstring& label, const sf::Font& font,
        std::function<void()> onClick)
        : action(onClick), isVisible(true) {
        shape.setSize(size);
        shape.setPosition(position);
        shape.setFillColor(sf::Color(200, 200, 200));
        shape.setOutlineColor(sf::Color::Black);
        shape.setOutlineThickness(2);

        text.setString(label);
        text.setFont(font);
        text.setCharacterSize(16);
        text.setFillColor(sf::Color::Black);

        // Центрируем текст в кнопке
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setPosition(
            position.x + (size.x - textBounds.width) / 2,
            position.y + (size.y - textBounds.height) / 2 - 5
        );
    }

    bool contains(const sf::Vector2f& point) const {
        return shape.getGlobalBounds().contains(point);
    }

    void draw(sf::RenderWindow& window) const {
        if (!isVisible) return;
        window.draw(shape);
        window.draw(text);
    }

    void setPosition(const sf::Vector2f& position) {
        sf::Vector2f oldPosition = shape.getPosition();
        shape.setPosition(position);

        // Обновляем позицию текста относительно новой позиции кнопки
        sf::Vector2f textOffset = text.getPosition() - oldPosition;
        text.setPosition(position + textOffset);
    }
};

class ButtonManager {
private:
    std::vector<Button> buttons;
    sf::Font font;

public:
    ButtonManager();
    bool loadFont();
    void createMainButtons(std::function<void()> startAction,
        std::function<void()> pauseAction,
        std::function<void()> stepAction,
        std::function<void()> soundAction);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
    void setButtonVisible(int index, bool visible);
    void updateSoundButtonText(bool soundEnabled);

    // Геттеры для отдельных кнопок
    Button& getStartButton() { return buttons[0]; }
    Button& getPauseButton() { return buttons[1]; }
    Button& getStepButton() { return buttons[2]; }
    Button& getResetButton() { return buttons[3]; }
    Button& getSoundButton() { return buttons[4]; }
};