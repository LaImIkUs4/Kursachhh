#include "Buttons.h"
#include <iostream>

ButtonManager::ButtonManager() {
}

bool ButtonManager::loadFont() {
#ifdef _WIN32
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        if (!font.loadFromFile("arial.ttf")) {
            return false;
        }
    }
#else
    if (!font.loadFromFile("/usr/share/fonts/truetype/freefont/FreeSans.ttf")) {
        if (!font.loadFromFile("arial.ttf")) {
            return false;
        }
    }
#endif
    return true;
}

void ButtonManager::createMainButtons(std::function<void()> startAction,
    std::function<void()> pauseAction,
    std::function<void()> stepAction,
    std::function<void()> soundAction) {
    buttons.clear();

    // Кнопка СТАРТ
    buttons.emplace_back(
        sf::Vector2f(150.0f, 40.0f),
        sf::Vector2f(1300.0f, 320.0f),
        L"СТАРТ",
        font,
        startAction
    );
    buttons.back().shape.setFillColor(sf::Color(100, 255, 100));

    // Кнопка ПАУЗА
    buttons.emplace_back(
        sf::Vector2f(150.0f, 40.0f),
        sf::Vector2f(1300.0f, 370.0f),
        L"ПАУЗА",
        font,
        pauseAction
    );
    buttons.back().shape.setFillColor(sf::Color(255, 255, 100));

    // Кнопка ШАГ
    buttons.emplace_back(
        sf::Vector2f(150.0f, 40.0f),
        sf::Vector2f(1300.0f, 420.0f),
        L"ШАГ",
        font,
        stepAction
    );
    buttons.back().shape.setFillColor(sf::Color(100, 100, 255));

    // Кнопка СБРОС
    buttons.emplace_back(
        sf::Vector2f(150.0f, 40.0f),
        sf::Vector2f(1300.0f, 470.0f),
        L"СБРОС",
        font,
        []() {} // Заглушка
    );
    buttons.back().shape.setFillColor(sf::Color(255, 100, 100));

    // Кнопка ЗВУК
    buttons.emplace_back(
        sf::Vector2f(150.0f, 40.0f),
        sf::Vector2f(1300.0f, 570.0f),
        L"ЗВУК: ВКЛ",
        font,
        soundAction
    );
    buttons.back().shape.setFillColor(sf::Color(200, 200, 255));
}

void ButtonManager::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = window.mapPixelToCoords(
                sf::Mouse::getPosition(window)
            );

            for (auto& button : buttons) {
                if (button.isVisible && button.contains(mousePos)) {
                    std::cout << "Нажата кнопка: " << button.text.getString().toAnsiString() << std::endl;
                    button.action();
                    break;
                }
            }
        }
    }
}

void ButtonManager::draw(sf::RenderWindow& window) {
    for (const auto& button : buttons) {
        button.draw(window);
    }
}

void ButtonManager::setButtonVisible(int index, bool visible) {
    if (index >= 0 && index < static_cast<int>(buttons.size())) {
        buttons[index].isVisible = visible;
    }
}

void ButtonManager::updateSoundButtonText(bool soundEnabled) {
    if (buttons.size() > 4) {
        buttons[4].text.setString(soundEnabled ? L"ЗВУК: ВКЛ" : L"ЗВУК: ВЫКЛ");

        // Центрируем текст после изменения
        sf::FloatRect textBounds = buttons[4].text.getLocalBounds();
        sf::Vector2f buttonPos = buttons[4].shape.getPosition();
        sf::Vector2f buttonSize = buttons[4].shape.getSize();
        buttons[4].text.setPosition(
            buttonPos.x + (buttonSize.x - textBounds.width) / 2.0f,
            buttonPos.y + (buttonSize.y - textBounds.height) / 2.0f - 5.0f
        );
    }
}