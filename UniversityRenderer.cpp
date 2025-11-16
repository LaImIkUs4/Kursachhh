#include "UniversityRenderer.h"
#include <iostream>

UniversityRenderer::UniversityRenderer()
    : panelRenderer(font), statsRenderer(font),
    disciplineRenderer(font), studentRenderer(font) {
}

bool UniversityRenderer::loadFont() {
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

void UniversityRenderer::onEvent(const Event& event) {
    if (event.getType() == "LectureAttended") {
        const LectureAttendedEvent& lectureEvent = static_cast<const LectureAttendedEvent&>(event);
        if (lectureEvent.wasAttended()) {
            animationSystem.addAttendanceLine(lectureEvent.getStudentId(),
                lectureEvent.getDisciplineName(), "lecture");
        }
    }
    else if (event.getType() == "LabCompleted") {
        const LabCompletedEvent& labEvent = static_cast<const LabCompletedEvent&>(event);
        if (labEvent.wasSuccessful()) {
            animationSystem.addAttendanceLine(labEvent.getStudentId(),
                labEvent.getDisciplineName(), "lab");
        }
    }
}

void UniversityRenderer::drawUniversity(sf::RenderWindow& window, const University& university) {
    const auto& students = university.getStudents();
    const auto& disciplines = university.getCurrentDisciplines();

    animationSystem.calculatePositions(students, disciplines);
    panelRenderer.drawPanels(window);
    disciplineRenderer.drawDisciplines(window, disciplines, university.getCurrentDay());
    studentRenderer.drawStudents(window, students, disciplines);
    animationSystem.drawAnimations(window);
}

void UniversityRenderer::drawStatistics(sf::RenderWindow& window, const University& university, double avgKnowledge) {
    statsRenderer.drawStatistics(window, university, avgKnowledge);
}

void UniversityRenderer::updateAnimations() {
    animationSystem.updateAnimations();
}

void UniversityRenderer::clearAnimations() {
    animationSystem.clearAnimations();
}