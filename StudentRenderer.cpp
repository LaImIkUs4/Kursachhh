#include "StudentRenderer.h"
#include <iostream>

StudentRenderer::StudentRenderer(sf::Font& fontRef) : font(fontRef) {
}

sf::Color StudentRenderer::getKnowledgeColor(double knowledge) const {
    if (knowledge < 30) return sf::Color(255, 100, 100);
    if (knowledge < 60) return sf::Color(255, 255, 100);
    return sf::Color(100, 255, 100);
}

void StudentRenderer::drawStudentLabs(sf::RenderWindow& window, const Student& student,
    float xPos, float yPos, const std::vector<Discipline>& disciplines) {
    if (disciplines.empty()) return;

    const auto& discipline = disciplines[0];
    std::string discName = discipline.getName();

    int totalLabs = discipline.getTotalLabs();
    int completed = student.getCompletedLabsCount(discName);
    int inProgress = student.getLabsInProgressCount(discName);

    float labSize = 8.0f;
    float spacing = 12.0f;
    float startX = xPos;

    // Подпись
    sf::Text labsLabel;
    labsLabel.setFont(font);
    labsLabel.setString(L"Лабы:");
    labsLabel.setCharacterSize(8);
    labsLabel.setFillColor(sf::Color::Black);
    labsLabel.setPosition(startX, yPos);
    window.draw(labsLabel);

    startX += 25.0f;

    for (int i = 0; i < totalLabs; ++i) {
        sf::CircleShape labIndicator(labSize);
        labIndicator.setPosition(startX + i * spacing, yPos);

        if (i < completed) {
            labIndicator.setFillColor(sf::Color::Green);  // Сданы
        }
        else if (i < completed + inProgress) {
            labIndicator.setFillColor(sf::Color::Yellow); // В процессе
        }
        else {
            labIndicator.setFillColor(sf::Color::Red);    // Не выполнены
        }

        labIndicator.setOutlineColor(sf::Color::Black);
        labIndicator.setOutlineThickness(1);
        window.draw(labIndicator);

        // Номер лабы
        sf::Text labNumber;
        labNumber.setFont(font);
        labNumber.setString(std::to_wstring(i + 1));
        labNumber.setCharacterSize(6);
        labNumber.setFillColor(sf::Color::Black);
        labNumber.setPosition(startX + i * spacing + 2.0f, yPos + 1.0f);
        window.draw(labNumber);
    }
}

void StudentRenderer::drawStudents(sf::RenderWindow& window, const std::vector<Student>& students,
    const std::vector<Discipline>& disciplines) {
    if (students.empty()) return;

    sf::Text title;
    title.setFont(font);
    title.setString(L"СТУДЕНТЫ (" + std::to_wstring(students.size()) + L")");
    title.setCharacterSize(20);
    title.setFillColor(sf::Color::Black);
    title.setPosition(70.0f, 580.0f);
    window.draw(title);

    int studentsPerRow = 6;
    for (size_t i = 0; i < students.size() && i < 18; ++i) {
        const auto& student = students[i];
        int row = static_cast<int>(i) / studentsPerRow;
        int col = static_cast<int>(i) % studentsPerRow;

        float xPos = 70.0f + static_cast<float>(col) * 150.0f;
        float yPos = 620.0f + static_cast<float>(row) * 80.0f;

        // Прямоугольник студента
        sf::RectangleShape studentRect(sf::Vector2f(140.0f, 70.0f));
        studentRect.setPosition(xPos, yPos);

        // Используем знания по первой дисциплине для цвета
        if (!disciplines.empty()) {
            std::string firstDiscipline = disciplines[0].getName();
            studentRect.setFillColor(getKnowledgeColor(student.getKnowledge(firstDiscipline)));
        }
        else {
            studentRect.setFillColor(sf::Color::White);
        }

        studentRect.setOutlineColor(sf::Color::Black);
        studentRect.setOutlineThickness(1);
        window.draw(studentRect);

        // ID студента
        sf::Text studentId;
        studentId.setFont(font);
        studentId.setString(L"ID: " + std::to_wstring(student.getId()));
        studentId.setCharacterSize(12);
        studentId.setFillColor(sf::Color::Black);
        studentId.setPosition(xPos + 5.0f, yPos + 5.0f);
        window.draw(studentId);

        // Ответственность
        sf::Text respText;
        respText.setFont(font);
        respText.setString(L"Отв: " + std::to_wstring(static_cast<int>(student.getResponsibility())) + L"%");
        respText.setCharacterSize(10);
        respText.setFillColor(sf::Color(0, 100, 0));
        respText.setPosition(xPos + 5.0f, yPos + 25.0f);
        window.draw(respText);

        // Знания
        sf::Text knowText;
        knowText.setFont(font);
        if (!disciplines.empty()) {
            std::string firstDiscipline = disciplines[0].getName();
            knowText.setString(L"Знания: " + std::to_wstring(static_cast<int>(student.getKnowledge(firstDiscipline))) + L"%");
        }
        else {
            knowText.setString(L"Знания: 0%");
        }
        knowText.setCharacterSize(10);
        knowText.setFillColor(sf::Color(0, 0, 139));
        knowText.setPosition(xPos + 5.0f, yPos + 45.0f);
        window.draw(knowText);

        // Статус лабораторных работ
        drawStudentLabs(window, student, xPos + 5.0f, yPos + 60.0f, disciplines);
    }
}