#pragma once
#include <SFML/Graphics.hpp>
#include "Student.h"
#include "Discipline.h"

class StudentRenderer {
private:
    sf::Font& font;

public:
    StudentRenderer(sf::Font& fontRef);
    sf::Color getKnowledgeColor(double knowledge) const;
    void drawStudentLabs(sf::RenderWindow& window, const Student& student,
        float xPos, float yPos, const std::vector<Discipline>& disciplines);
    void drawStudents(sf::RenderWindow& window, const std::vector<Student>& students,
        const std::vector<Discipline>& disciplines);
};