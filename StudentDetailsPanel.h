#pragma once
#include <SFML/Graphics.hpp>
#include "Student.h"
#include "Discipline.h"

class StudentDetailsPanel {
private:
    sf::Font& font;
    sf::RectangleShape panel;
    bool isVisible;
    const Student* selectedStudent;
    const std::vector<Discipline>* disciplines;

public:
    StudentDetailsPanel(sf::Font& fontRef);

    void setVisible(bool visible) { isVisible = visible; }
    bool getVisible() const { return isVisible; }
    void setStudent(const Student* student, const std::vector<Discipline>* discs);
    void draw(sf::RenderWindow& window);

private:
    void drawStudentInfo(sf::RenderWindow& window, float x, float y);
    void drawDisciplineKnowledge(sf::RenderWindow& window, float x, float y);
    void drawLabProgress(sf::RenderWindow& window, float x, float y);
};