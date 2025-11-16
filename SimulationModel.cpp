#include "SimulationModel.h"
#include "RandomGenerator.h"  // ДОБАВЛЯЕМ
#include <iostream>

SimulationModel::SimulationModel()
    : isRunning(false), isPaused(false), simulationSpeed(3), studentCount(10), inputPanel(nullptr) {
    soundManager.loadSounds();
    university.getObservable().addObserver(&soundManager);
}

void SimulationModel::createDisciplinesFromParams() {
    autumnDisciplines.clear();
    springDisciplines.clear();

    if (!inputPanel) {
        // Осенний семестр - русские названия
        autumnDisciplines.push_back(Discipline("Математика", DisciplineType::EXAM, 60.0, { 20.0, 35.0, 50.0 }));
        autumnDisciplines.push_back(Discipline("Физика", DisciplineType::EXAM, 55.0, { 25.0, 40.0, 55.0 }));
        autumnDisciplines.push_back(Discipline("История", DisciplineType::CREDIT, 0.0, { 15.0, 30.0 }));
        autumnDisciplines.push_back(Discipline("Химия", DisciplineType::EXAM, 65.0, { 30.0, 45.0, 60.0 }));
        autumnDisciplines.push_back(Discipline("Информатика", DisciplineType::CREDIT, 0.0, { 20.0, 35.0 }));

        // Весенний семестр - русские названия
        springDisciplines.push_back(Discipline("Программирование", DisciplineType::EXAM, 65.0, { 30.0, 45.0, 60.0 }));
        springDisciplines.push_back(Discipline("Алгоритмы", DisciplineType::EXAM, 60.0, { 25.0, 40.0, 55.0 }));
        springDisciplines.push_back(Discipline("Базы данных", DisciplineType::CREDIT, 0.0, { 20.0, 35.0 }));
        springDisciplines.push_back(Discipline("Сети", DisciplineType::EXAM, 70.0, { 35.0, 50.0, 65.0 }));
        springDisciplines.push_back(Discipline("ОС", DisciplineType::CREDIT, 0.0, { 25.0, 40.0 }));
        return;
    }

    int labsCount = inputPanel->getM();
    std::vector<double> labReqs;
    for (int i = 0; i < labsCount; ++i) {
        double req = RandomGenerator::getDouble(inputPanel->getA5Min(), inputPanel->getA5Max());
        labReqs.push_back(req);
    }

    for (int i = 0; i < inputPanel->getExamDisciplinesAutumn(); ++i) {
        std::string name = "Экзамен_Осень_" + std::to_string(i + 1);
        autumnDisciplines.push_back(Discipline(name, DisciplineType::EXAM, inputPanel->getA7(), labReqs));
    }

    for (int i = 0; i < inputPanel->getCreditDisciplinesAutumn(); ++i) {
        std::string name = "Зачет_Осень_" + std::to_string(i + 1);
        autumnDisciplines.push_back(Discipline(name, DisciplineType::CREDIT, 0.0, labReqs));
    }

    for (int i = 0; i < inputPanel->getExamDisciplinesSpring(); ++i) {
        std::string name = "Экзамен_Весна_" + std::to_string(i + 1);
        springDisciplines.push_back(Discipline(name, DisciplineType::EXAM, inputPanel->getA7(), labReqs));
    }

    for (int i = 0; i < inputPanel->getCreditDisciplinesSpring(); ++i) {
        std::string name = "Зачет_Весна_" + std::to_string(i + 1);
        springDisciplines.push_back(Discipline(name, DisciplineType::CREDIT, 0.0, labReqs));
    }
}

void SimulationModel::initializeSimulation() {
    if (inputPanel) {
        studentCount = inputPanel->getStudentCount();
        university.setSemesterParams(inputPanel->getP1(), inputPanel->getP2(), inputPanel->getP3());
        university.setInputPanel(inputPanel);
    }
    else {
        university.setSemesterParams(17, 2, 1);
    }

    createDisciplinesFromParams();
    university.setSoundManager(&soundManager);

    if (inputPanel) {
        university.initialize(studentCount, autumnDisciplines, springDisciplines,
            inputPanel->getMinInitialKnowledge(), inputPanel->getMaxInitialKnowledge());
    }
    else {
        university.initialize(studentCount, autumnDisciplines, springDisciplines, 40.0, 70.0);
    }
}

void SimulationModel::startSimulation() {
    if (!isRunning) {
        initializeSimulation();
        isRunning = true;
        isPaused = false;
    }
}

void SimulationModel::stopSimulation() {
    isRunning = false;
    isPaused = false;
}

void SimulationModel::pauseSimulation() {
    if (isRunning && !isPaused) {
        isPaused = true;
    }
}

void SimulationModel::resumeSimulation() {
    if (isRunning && isPaused) {
        isPaused = false;
    }
}

void SimulationModel::nextStep() {
    if (!isRunning) {
        startSimulation();
    }
    university.simulateDay();
}

double SimulationModel::getAverageKnowledge() const {
    return university.getAverageKnowledge();
}

int SimulationModel::getCurrentStudentsCount() const {
    return static_cast<int>(university.getStudents().size());
}

int SimulationModel::getExpelledCount() const {
    return university.getExpelledStudents();
}

std::string SimulationModel::getCurrentSemesterInfo() const {
    return university.getCurrentSemesterName() + " семестр, день " + std::to_string(university.getCurrentDay()) + " (" + getCurrentPeriod() + ")";
}

int SimulationModel::getCurrentDay() const {
    return university.getCurrentDay();
}