#pragma once
#include <SFML/Graphics.hpp>
#include "University.h"
#include "EventSystem.h"
#include "AnimationSystem.h"
#include "SimulationEvents.h"
#include "PanelRenderer.h"
#include "StatisticsRenderer.h"
#include "DisciplineRenderer.h"
#include "StudentRenderer.h"

class UniversityRenderer : public Observer {
private:
    sf::Font font;
    AnimationSystem animationSystem;
    PanelRenderer panelRenderer;
    StatisticsRenderer statsRenderer;
    DisciplineRenderer disciplineRenderer;
    StudentRenderer studentRenderer;

public:
    UniversityRenderer();
    bool loadFont();
    void drawUniversity(sf::RenderWindow& window, const University& university);
    void drawStatistics(sf::RenderWindow& window, const University& university, double avgKnowledge);
    void updateAnimations();
    void clearAnimations();

    void onEvent(const Event& event) override;
};