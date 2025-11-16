#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <map>
#include <string>

// Предварительные объявления
class Student;
class Discipline;

class AnimationSystem {
private:
    struct AttendanceLine {
        int studentId = 0;
        std::string disciplineName;
        std::string activityType;
        sf::Vector2f startPos;
        sf::Vector2f endPos;
        bool active = false;
        sf::Color color;
        float lifetime = 2.0f; // Время жизни анимации в секундах
    };

    std::vector<AttendanceLine> activeLines;
    std::map<int, sf::Vector2f> studentPositions;
    std::map<std::string, sf::Vector2f> lecturePositions;
    std::map<std::string, sf::Vector2f> labPositions;

public:
    void addAttendanceLine(int studentId, const std::string& disciplineName,
        const std::string& activityType);
    void updateAnimations();
    void clearAnimations();
    void calculatePositions(const std::vector<Student>& students,
        const std::vector<Discipline>& disciplines);
    void drawAnimations(sf::RenderWindow& window);
};