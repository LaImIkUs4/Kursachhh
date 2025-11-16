#include "InputPanel.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <algorithm>

InputPanel::InputPanel() : isVisible(true) {
    panel.setSize(sf::Vector2f(625, 625));
    panel.setPosition(100, 50);
    panel.setFillColor(sf::Color(240, 240, 240, 250));
    panel.setOutlineColor(sf::Color::Blue);
    panel.setOutlineThickness(3);

    setupFields();
}

bool InputPanel::loadFont() {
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

void InputPanel::setupFields() {
    fields.clear();

    fields.emplace_back(L"Количество студентов (N):", std::to_string(params.studentCount));
    fields.emplace_back(L"Начальные знания мин (a1):", std::to_string((int)params.minInitialKnowledge));
    fields.emplace_back(L"Начальные знания макс (b1):", std::to_string((int)params.maxInitialKnowledge));
    fields.emplace_back(L"Ответственность мин (a2):", std::to_string((int)params.minResponsibility));
    fields.emplace_back(L"Ответственность макс (b2):", std::to_string((int)params.maxResponsibility));
    fields.emplace_back(L"Способность к обучению мин (a3):", std::to_string((int)params.minLearningAbility));
    fields.emplace_back(L"Способность к обучению макс (b3):", std::to_string((int)params.maxLearningAbility));
    fields.emplace_back(L"Экзаменационные дисциплины осень (K1):", std::to_string(params.examDisciplinesAutumn));
    fields.emplace_back(L"Зачетные дисциплины осень (K2):", std::to_string(params.creditDisciplinesAutumn));
    fields.emplace_back(L"Экзаменационные дисциплины весна (K3):", std::to_string(params.examDisciplinesSpring));
    fields.emplace_back(L"Зачетные дисциплины весна (K4):", std::to_string(params.creditDisciplinesSpring));
    fields.emplace_back(L"Недель теоретической части (P1):", std::to_string(params.P1));
    fields.emplace_back(L"Недель экзаменационной сессии (P2):", std::to_string(params.P2));
    fields.emplace_back(L"Недель каникул (P3):", std::to_string(params.P3));
    fields.emplace_back(L"Лабораторных работ по дисциплине (M):", std::to_string(params.M));
    fields.emplace_back(L"Порог ответственности для лекций (a4):", std::to_string((int)params.a4));
    fields.emplace_back(L"Мин порог знаний для лаб (a5):", std::to_string((int)params.a5_min));
    fields.emplace_back(L"Макс порог знаний для лаб (b5):", std::to_string((int)params.a5_max));
    fields.emplace_back(L"Мин время выполнения лаб (a6):", std::to_string((int)params.a6_min));
    fields.emplace_back(L"Макс время выполнения лаб (b6):", std::to_string((int)params.a6_max));
    fields.emplace_back(L"Порог для экзамена (a7):", std::to_string((int)params.a7));

    int half = static_cast<int>((fields.size() + 1) / 2);
    float startY = 120.0f;
    float fieldHeight = 50.0f;

    for (int i = 0; i < half; ++i) {
        fields[i].bounds = sf::FloatRect(120.0f, startY + static_cast<float>(i) * fieldHeight, 200.0f, 30.0f);
    }

    for (int i = half; i < static_cast<int>(fields.size()); ++i) {
        fields[i].bounds = sf::FloatRect(450.0f, startY + static_cast<float>(i - half) * fieldHeight, 200.0f, 30.0f);
    }
}

void InputPanel::drawField(sf::RenderWindow& window, const InputField& field, float x, float y) {
    sf::Text label(field.label, font, 14);
    label.setFillColor(sf::Color::Black);
    label.setPosition(x, y - 20.0f);
    window.draw(label);

    sf::RectangleShape inputBox(sf::Vector2f(200.0f, 30.0f));
    inputBox.setPosition(x, y);
    inputBox.setFillColor(field.isSelected ? sf::Color(200, 230, 255) : sf::Color::White);
    inputBox.setOutlineColor(sf::Color::Black);
    inputBox.setOutlineThickness(1);
    window.draw(inputBox);

    sf::Text valueText(field.value, font, 14);
    valueText.setFillColor(sf::Color::Black);
    valueText.setPosition(x + 5.0f, y + 5.0f);
    window.draw(valueText);

    if (field.isSelected) {
        sf::RectangleShape cursor(sf::Vector2f(2.0f, 20.0f));
        cursor.setPosition(x + 5.0f + valueText.getLocalBounds().width, y + 5.0f);
        cursor.setFillColor(sf::Color::Black);
        window.draw(cursor);
    }
}

void InputPanel::draw(sf::RenderWindow& window) {
    if (!isVisible) return;

    window.draw(panel);

    sf::Text title(L"ПАРАМЕТРЫ СИМУЛЯЦИИ", font, 24);
    title.setFillColor(sf::Color::Blue);
    title.setPosition(250.0f, 60.0f);
    window.draw(title);

    int half = static_cast<int>((fields.size() + 1) / 2);
    float startY = 120.0f;
    float fieldHeight = 50.0f;

    for (int i = 0; i < half; ++i) {
        float yPos = startY + static_cast<float>(i) * fieldHeight;
        drawField(window, fields[i], 120.0f, yPos);
    }

    for (int i = half; i < static_cast<int>(fields.size()); ++i) {
        float yPos = startY + static_cast<float>(i - half) * fieldHeight;
        drawField(window, fields[i], 450.0f, yPos);
    }

    sf::Text hint(L"Enter - применить, Esc - отмена", font, 14);
    hint.setFillColor(sf::Color(169, 169, 169));
    hint.setPosition(250.0f, startY + static_cast<float>(half) * fieldHeight + 40.0f);
    window.draw(hint);
}

void InputPanel::handleEvent(const sf::Event& event) {
    if (!isVisible) return;

    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x),
                static_cast<float>(event.mouseButton.y));

            for (auto& field : fields) {
                field.isSelected = false;
            }

            for (auto& field : fields) {
                if (field.bounds.contains(mousePos)) {
                    field.isSelected = true;
                    break;
                }
            }
        }
    }
    else if (event.type == sf::Event::TextEntered) {
        for (auto& field : fields) {
            if (field.isSelected) {
                if (event.text.unicode == 8) {
                    if (!field.value.empty()) {
                        field.value.pop_back();
                    }
                }
                else if (event.text.unicode >= '0' && event.text.unicode <= '9') {
                    field.value += static_cast<char>(event.text.unicode);
                }
                break;
            }
        }
    }
    else if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            if (validateInput()) {
                updateParamsFromFields();
                saveParamsToFile("params.txt");
                isVisible = false;
            }
        }
        else if (event.key.code == sf::Keyboard::Escape) {
            isVisible = false;
        }
    }
}

bool InputPanel::validateInput() {
    for (const auto& field : fields) {
        if (field.value.empty()) {
            return false;
        }

        try {
            int value = std::stoi(field.value);
            (void)value;
        }
        catch (...) {
            return false;
        }
    }

    int k1 = 0, k2 = 0, k3 = 0, k4 = 0;
    try {
        k1 = std::stoi(fields[7].value);
        k2 = std::stoi(fields[8].value);
        k3 = std::stoi(fields[9].value);
        k4 = std::stoi(fields[10].value);
    }
    catch (const std::exception& e) {
        (void)e;
        return false;
    }

    if (k1 + k2 > 10) {
        return false;
    }

    if (k3 + k4 > 10) {
        return false;
    }

    return true;
}

void InputPanel::updateParamsFromFields() {
    try {
        params.studentCount = std::stoi(fields[0].value);
        params.minInitialKnowledge = std::stod(fields[1].value);
        params.maxInitialKnowledge = std::stod(fields[2].value);
        params.minResponsibility = std::stod(fields[3].value);
        params.maxResponsibility = std::stod(fields[4].value);
        params.minLearningAbility = std::stod(fields[5].value);
        params.maxLearningAbility = std::stod(fields[6].value);
        params.examDisciplinesAutumn = std::stoi(fields[7].value);
        params.creditDisciplinesAutumn = std::stoi(fields[8].value);
        params.examDisciplinesSpring = std::stoi(fields[9].value);
        params.creditDisciplinesSpring = std::stoi(fields[10].value);
        params.P1 = std::stoi(fields[11].value);
        params.P2 = std::stoi(fields[12].value);
        params.P3 = std::stoi(fields[13].value);
        params.M = std::stoi(fields[14].value);
        params.a4 = std::stod(fields[15].value);
        params.a5_min = std::stod(fields[16].value);
        params.a5_max = std::stod(fields[17].value);
        params.a6_min = std::stod(fields[18].value);
        params.a6_max = std::stod(fields[19].value);
        params.a7 = std::stod(fields[20].value);
    }
    catch (const std::exception& e) {
        (void)e;
    }
}

void InputPanel::saveParamsToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << params.studentCount << "\n";
        file << params.minInitialKnowledge << "\n";
        file << params.maxInitialKnowledge << "\n";
        file << params.minResponsibility << "\n";
        file << params.maxResponsibility << "\n";
        file << params.minLearningAbility << "\n";
        file << params.maxLearningAbility << "\n";
        file << params.examDisciplinesAutumn << "\n";
        file << params.creditDisciplinesAutumn << "\n";
        file << params.examDisciplinesSpring << "\n";
        file << params.creditDisciplinesSpring << "\n";
        file << params.P1 << "\n";
        file << params.P2 << "\n";
        file << params.P3 << "\n";
        file << params.M << "\n";
        file << params.a4 << "\n";
        file << params.a5_min << "\n";
        file << params.a5_max << "\n";
        file << params.a6_min << "\n";
        file << params.a6_max << "\n";
        file << params.a7 << "\n";
        file.close();
    }
}

void InputPanel::loadParamsFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        file >> params.studentCount;
        file >> params.minInitialKnowledge;
        file >> params.maxInitialKnowledge;
        file >> params.minResponsibility;
        file >> params.maxResponsibility;
        file >> params.minLearningAbility;
        file >> params.maxLearningAbility;
        file >> params.examDisciplinesAutumn;
        file >> params.creditDisciplinesAutumn;
        file >> params.examDisciplinesSpring;
        file >> params.creditDisciplinesSpring;
        file >> params.P1;
        file >> params.P2;
        file >> params.P3;
        file >> params.M;
        file >> params.a4;
        file >> params.a5_min;
        file >> params.a5_max;
        file >> params.a6_min;
        file >> params.a6_max;
        file >> params.a7;
        file.close();

        setupFields();
    }
}