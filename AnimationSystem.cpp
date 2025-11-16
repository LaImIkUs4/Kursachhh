#include "AnimationSystem.h"
#include "Student.h"
#include "Discipline.h"
#include <iostream>
#include <cmath>

void AnimationSystem::addAttendanceLine(int studentId, const std::string& disciplineName,
    const std::string& activityType) {

    // Ограничиваем количество одновременных анимаций
    if (activeLines.size() > 20) {
        activeLines.erase(activeLines.begin()); // Удаляем самую старую анимацию
    }

    if (studentPositions.count(studentId)) {
        AttendanceLine line;
        line.studentId = studentId;
        line.disciplineName = disciplineName;
        line.activityType = activityType;
        line.startPos = studentPositions[studentId];

        if (activityType == "lecture" && lecturePositions.count(disciplineName)) {
            line.endPos = lecturePositions[disciplineName];
            line.color = sf::Color(0, 0, 255, 200); // Синий для лекций
        }
        else if (activityType == "lab" && labPositions.count(disciplineName)) {
            line.endPos = labPositions[disciplineName];
            line.color = sf::Color(0, 255, 0, 200); // Зеленый для лаб
        }
        else {
            return;
        }

        line.active = true;
        line.lifetime = 2.0f; // Анимация живет 2 секунды
        activeLines.push_back(line);
    }
}

void AnimationSystem::updateAnimations() {
    // Уменьшаем время жизни анимаций и удаляем старые
    for (auto it = activeLines.begin(); it != activeLines.end(); ) {
        it->lifetime -= 0.016f; // Предполагаем 60 FPS

        if (it->lifetime <= 0) {
            it = activeLines.erase(it);
        }
        else {
            ++it;
        }
    }
}

void AnimationSystem::clearAnimations() {
    activeLines.clear();
}

void AnimationSystem::calculatePositions(const std::vector<Student>& students,
    const std::vector<Discipline>& disciplines) {
    studentPositions.clear();
    lecturePositions.clear();
    labPositions.clear();

    // Позиции студентов
    int studentsPerRow = 6;
    for (size_t i = 0; i < students.size() && i < 18; ++i) {
        const auto& student = students[i];
        int row = static_cast<int>(i) / studentsPerRow;
        int col = static_cast<int>(i) % studentsPerRow;

        float xPos = 70.0f + static_cast<float>(col) * 150.0f;
        float yPos = 620.0f + static_cast<float>(row) * 80.0f;

        // Центр прямоугольника студента
        studentPositions[student.getId()] = sf::Vector2f(xPos + 70.0f, yPos + 35.0f);
    }

    // Позиции лекций и лабораторных для каждой дисциплины
    for (size_t i = 0; i < disciplines.size(); ++i) {
        const auto& disc = disciplines[i];
        float yPos = 100.0f + static_cast<float>(i) * 140.0f;

        // Позиция лекции - центр левого прямоугольника
        lecturePositions[disc.getName()] = sf::Vector2f(80.0f + 150.0f, yPos + 40.0f);

        // Позиция лабораторных - центр правого прямоугольника
        labPositions[disc.getName()] = sf::Vector2f(430.0f + 150.0f, yPos + 40.0f);
    }
}

void AnimationSystem::drawAnimations(sf::RenderWindow& window) {
    for (const auto& line : activeLines) {
        if (line.active) {
            // Линия от студента к дисциплине
            sf::VertexArray lineArray(sf::Lines, 2);
            lineArray[0].position = line.startPos;
            lineArray[0].color = line.color;
            lineArray[1].position = line.endPos;
            lineArray[1].color = line.color;
            window.draw(lineArray);

            // Стрелка на конце
            sf::CircleShape arrowHead(8, 3);
            arrowHead.setFillColor(line.color);
            arrowHead.setPosition(line.endPos - sf::Vector2f(4, 4));

            // Вычисляем угол поворота стрелки
            sf::Vector2f direction = line.endPos - line.startPos;
            float angle = std::atan2(direction.y, direction.x) * 180 / 3.14159f;
            arrowHead.setRotation(angle);

            window.draw(arrowHead);
        }
    }
}