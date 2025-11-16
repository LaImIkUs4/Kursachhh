#pragma once
#include "University.h"
#include "SoundManager.h"
#include "InputPanel.h"
#include <vector>

class SimulationModel {
private:
    University university;
    bool isRunning;
    bool isPaused;
    int simulationSpeed;

    int studentCount;
    std::vector<Discipline> autumnDisciplines;
    std::vector<Discipline> springDisciplines;

    SoundManager soundManager;
    InputPanel* inputPanel;

public:
    SimulationModel();
    void setInputPanel(InputPanel* panel) { inputPanel = panel; }

    void initializeSimulation();
    void startSimulation();
    void stopSimulation();
    void pauseSimulation();
    void resumeSimulation();
    void nextStep();

    void setStudentCount(int count) { studentCount = count; }
    void setSimulationSpeed(int speed) { simulationSpeed = speed; }

    bool getIsRunning() const { return isRunning; }
    bool getIsPaused() const { return isPaused; }
    int getSimulationSpeed() const { return simulationSpeed; }
    const University& getUniversity() const { return university; }
    University& getUniversity() { return university; }

    SoundManager& getSoundManager() { return soundManager; }

    // Статистика по ТЗ
    double getAverageKnowledge() const;
    int getCurrentStudentsCount() const;
    int getExpelledCount() const;
    int getExpelledAfterAutumn() const { return university.getExpelledAfterAutumn(); }
    int getExpelledAfterSpring() const { return university.getExpelledAfterSpring(); }
    int getStudentsMissed25Percent() const { return university.getStudentsMissed25Percent(); } // Новый
    double getAverageCompletedLabs() const { return university.getAverageCompletedLabs(); } // Новый
    int getLessonsWithLowAttendance() const { return university.getLessonsWithLowAttendance(); } // Новый
    double getUnsolvedLabsAtSemesterEnd() const { return university.getUnsolvedLabsAtSemesterEnd(); } // Новый
    std::string getCurrentSemesterInfo() const;
    std::string getCurrentPeriod() const { return university.getCurrentPeriod(); }
    int getCurrentDay() const;

private:
    void createDisciplinesFromParams();
};