#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <functional>

struct InputField {
    std::wstring label;
    std::string value;
    sf::FloatRect bounds;
    bool isSelected;

    InputField(const std::wstring& lbl, const std::string& defaultVal = "0")
        : label(lbl), value(defaultVal), isSelected(false) {
    }
};

class InputPanel {
private:
    std::vector<InputField> fields;
    sf::RectangleShape panel;
    sf::Font font;
    bool isVisible;

    struct SimulationParams {
        int studentCount = 20;
        double minInitialKnowledge = 20.0;
        double maxInitialKnowledge = 50.0;
        double minResponsibility = 50.0;
        double maxResponsibility = 90.0;
        double minLearningAbility = 40.0;
        double maxLearningAbility = 80.0;
        int examDisciplinesAutumn = 2;
        int creditDisciplinesAutumn = 1;
        int examDisciplinesSpring = 2;
        int creditDisciplinesSpring = 1;
        int P1 = 17;
        int P2 = 2;
        int P3 = 1;
        int M = 3;
        double a4 = 70.0;
        double a5_min = 20.0;
        double a5_max = 50.0;
        double a6_min = 1.0;
        double a6_max = 3.0;
        double a7 = 60.0;
    } params;

public:
    InputPanel();
    bool loadFont();
    void draw(sf::RenderWindow& window);
    void handleEvent(const sf::Event& event);
    void setVisible(bool visible) { isVisible = visible; }
    bool getVisible() const { return isVisible; }

    // Геттеры для параметров
    int getStudentCount() const { return params.studentCount; }
    double getMinInitialKnowledge() const { return params.minInitialKnowledge; }
    double getMaxInitialKnowledge() const { return params.maxInitialKnowledge; }
    double getMinResponsibility() const { return params.minResponsibility; }
    double getMaxResponsibility() const { return params.maxResponsibility; }
    double getMinLearningAbility() const { return params.minLearningAbility; }
    double getMaxLearningAbility() const { return params.maxLearningAbility; }
    int getExamDisciplinesAutumn() const { return params.examDisciplinesAutumn; }
    int getCreditDisciplinesAutumn() const { return params.creditDisciplinesAutumn; }
    int getExamDisciplinesSpring() const { return params.examDisciplinesSpring; }
    int getCreditDisciplinesSpring() const { return params.creditDisciplinesSpring; }
    int getP1() const { return params.P1; }
    int getP2() const { return params.P2; }
    int getP3() const { return params.P3; }
    int getM() const { return params.M; }
    double getA4() const { return params.a4; }
    double getA5Min() const { return params.a5_min; }
    double getA5Max() const { return params.a5_max; }
    double getA6Min() const { return params.a6_min; }
    double getA6Max() const { return params.a6_max; }
    double getA7() const { return params.a7; }

    // Методы для сохранения/загрузки
    void saveParamsToFile(const std::string& filename = "params.txt");
    void loadParamsFromFile(const std::string& filename = "params.txt");

private:
    void updateParamsFromFields();
    void setupFields();
    bool validateInput();
    void drawField(sf::RenderWindow& window, const InputField& field, float x, float y);
};