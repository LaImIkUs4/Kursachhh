﻿#include "University.h"
#include "SoundManager.h"
#include "SimulationEvents.h"
#include "RandomGenerator.h"
#include "InputPanel.h"
#include <random>
#include <algorithm>
#include <iostream>
#include <numeric>

University::University()
    : currentSemester(1), currentDay(0), daysInSemester(0),
    daysInTheory(0), daysInSession(0), daysInVacation(0),
    lectureDaysPassed(0), totalLecturesConducted(0),
    lessonsWithLowAttendance(0), soundManager(nullptr),
    expelledAfterAutumn(0), expelledAfterSpring(0),
    inputPanel(nullptr) {
}

void University::setSemesterParams(int p1, int p2, int p3) {
    daysInTheory = p1 * 7;
    daysInSession = p2 * 7;
    daysInVacation = p3 * 7;
    daysInSemester = daysInTheory + daysInSession + daysInVacation;
}

void University::initialize(int studentCount,
    const std::vector<Discipline>& autumnDiscs,
    const std::vector<Discipline>& springDiscs,
    double minInitialKnowledge, double maxInitialKnowledge) {

    students.clear();
    autumnDisciplines = autumnDiscs;
    springDisciplines = springDiscs;

    // Сброс статистики
    lectureAttendance.clear();
    totalLecturesAttended.clear();
    totalLecturesConducted = 0;
    lessonsWithLowAttendance = 0;
    expelledAfterAutumn = 0;
    expelledAfterSpring = 0;

    for (int i = 0; i < studentCount; ++i) {
        Student student = Student::createRandomStudent(i + 1, 50.0, 95.0, 40.0, 85.0);

        for (const auto& discipline : autumnDiscs) {
            student.initializeKnowledge(discipline.getName(),
                RandomGenerator::getDouble(minInitialKnowledge, maxInitialKnowledge));
        }
        for (const auto& discipline : springDiscs) {
            student.initializeKnowledge(discipline.getName(),
                RandomGenerator::getDouble(minInitialKnowledge, maxInitialKnowledge));
        }

        students.push_back(student);
        totalLecturesAttended[student.getId()] = 0;
    }

    currentSemester = 1;
    currentDay = 0;
    lectureDaysPassed = 0;

    if (daysInSemester == 0) {
        setSemesterParams(17, 2, 1);
    }

    std::cout << "ИНИЦИАЛИЗАЦИЯ УНИВЕРСИТЕТА" << std::endl;
    std::cout << "Студентов: " << students.size() << std::endl;
    std::cout << "Осенних дисциплин: " << autumnDiscs.size() << std::endl;
    std::cout << "Весенних дисциплин: " << springDiscs.size() << std::endl;
}

void University::updateAttendanceStatistics(int attendedCount, int totalStudents) {
    double attendanceRate = static_cast<double>(attendedCount) / totalStudents;
    if (attendanceRate < 0.5) {
        lessonsWithLowAttendance++;
    }
    totalLecturesConducted++;
}

bool University::isTheoryPeriod() const {
    return currentDay < daysInTheory;
}

bool University::isExamSession() const {
    return currentDay >= daysInTheory && currentDay < daysInTheory + daysInSession;
}

bool University::isVacation() const {
    return currentDay >= daysInTheory + daysInSession;
}

void University::simulateDay() {
    currentDay++;

    std::cout << "=== День " << currentDay << " ===" << std::endl;
    std::cout << "Период: " << getCurrentPeriod() << std::endl;
    std::cout << "Студентов: " << students.size() << std::endl;

    if (isTheoryPeriod()) {
        if (currentDay % 7 < 5) {
            conductLectures();
            conductLabWork();
            lectureDaysPassed++;
            std::cout << "Проведены занятия" << std::endl;
        }
        else {
            std::cout << "Выходной - занятия не проводятся" << std::endl;
        }
    }
    else if (isExamSession()) {
        if (currentDay == daysInTheory) {
            std::cout << "НАЧАЛО ЭКЗАМЕНАЦИОННОЙ СЕССИИ" << std::endl;
            processExamSession();
        }
        else {
            std::cout << "Продолжение экзаменационной сессии" << std::endl;
        }
    }
    else if (isVacation()) {
        std::cout << "КАНИКУЛЫ - пауза в обучении" << std::endl;
    }

    if (currentDay >= daysInSemester) {
        std::cout << "ЗАВЕРШЕНИЕ СЕМЕСТРА" << std::endl;
        nextSemester();
    }

    std::cout << "Студентов осталось: " << students.size() << std::endl;
}

void University::conductLectures() {
    const auto& currentDiscs = getCurrentDisciplines();

    if (currentDiscs.empty()) {
        std::cout << "Нет дисциплин для проведения лекций!" << std::endl;
        return;
    }

    std::cout << "Проведение лекций. День: " << currentDay
        << ", Дисциплин: " << currentDiscs.size()
        << ", Студентов: " << students.size() << std::endl;

    int attendedCount = 0;
    int totalStudents = static_cast<int>(students.size());

    double responsibilityThreshold = 70.0;
    if (inputPanel) {
        responsibilityThreshold = inputPanel->getA4();
    }

    for (auto& student : students) {
        bool attendedAny = false;
        for (const auto& discipline : currentDiscs) {
            bool attended = student.willAttendLecture(responsibilityThreshold);

            notifyObservers(LectureAttendedEvent(student.getId(), discipline.getName(), attended));

            if (attended) {
                double learningAbility = student.getLearningAbility();
                double baseGain = learningAbility / 100.0;
                double currentKnowledge = student.getKnowledge(discipline.getName());
                double difficultyFactor = 1.0 - (currentKnowledge / 200.0);
                double randomFactor = RandomGenerator::getDouble(0.8, 1.2);
                double knowledgeGain = baseGain * difficultyFactor * randomFactor * 5.0;

                student.gainKnowledge(discipline.getName(), knowledgeGain);
                attendedAny = true;

                std::cout << "Студент " << student.getId() << " посетил лекцию по "
                    << discipline.getName() << " (+" << knowledgeGain << "%)" << std::endl;
            }
        }

        if (attendedAny) {
            attendedCount++;
            totalLecturesAttended[student.getId()]++;
        }
    }

    std::cout << "Лекции завершены. Посетило: " << attendedCount << "/" << totalStudents << std::endl;
    updateAttendanceStatistics(attendedCount, totalStudents);
}

void University::conductLabWork() {
    const auto& currentDiscs = getCurrentDisciplines();

    if (currentDiscs.empty()) {
        return;
    }

    for (auto& student : students) {
        student.updateLabProgress();
    }

    for (auto& student : students) {
        for (const auto& discipline : currentDiscs) {
            int completedLabs = student.getCompletedLabsCount(discipline.getName());
            int labsInProgress = student.getLabsInProgressCount(discipline.getName());
            int totalLabs = discipline.getTotalLabs();

            if (completedLabs + labsInProgress < totalLabs) {
                int nextLabIndex = completedLabs + labsInProgress;

                if (nextLabIndex < static_cast<int>(discipline.getLabRequirements().size())) {
                    double requiredKnowledge = discipline.getLabRequirements()[nextLabIndex];
                    double currentKnowledge = student.getKnowledge(discipline.getName());

                    if (currentKnowledge >= requiredKnowledge) {
                        int minDays = 1, maxDays = 3;
                        if (inputPanel) {
                            minDays = static_cast<int>(inputPanel->getA6Min());
                            maxDays = static_cast<int>(inputPanel->getA6Max());
                        }

                        int daysRequired = RandomGenerator::getInt(minDays, maxDays);

                        bool labStarted = student.tryStartLab(discipline.getName(), requiredKnowledge, daysRequired);

                        if (labStarted) {
                            std::cout << "Студент " << student.getId() << " начал лабу " << (nextLabIndex + 1)
                                << " по " << discipline.getName() << " на " << daysRequired << " дней" << std::endl;

                            if (soundManager) {
                                soundManager->playSound("lab_complete");
                            }
                        }
                    }
                }
            }
        }
    }
}

void University::processExamSession() {
    const auto& currentDiscs = getCurrentDisciplines();
    bool playedExpelSound = false;
    int expelledCount = 0;

    std::cout << "ПРОВЕРКА СТУДЕНТОВ ДОПУСКА К ЭКЗАМЕНАМ:" << std::endl;

    for (auto it = students.begin(); it != students.end(); ) {
        bool expelled = false;
        std::string reason;

        for (const auto& discipline : currentDiscs) {
            if (!it->hasCompletedAllLabs(discipline.getName(), discipline.getTotalLabs())) {
                expelled = true;
                reason = "Не сданы все лабораторные по " + discipline.getName();
                std::cout << "Студент " << it->getId() << " отчислен: " << reason << std::endl;
                break;
            }

            if (discipline.isExam()) {
                double knowledge = it->getKnowledge(discipline.getName());
                double required = discipline.getRequiredExamScore();

                if (knowledge < required) {
                    expelled = true;
                    reason = "Не сдан экзамен по " + discipline.getName() +
                        " (знания: " + std::to_string(static_cast<int>(knowledge)) +
                        "%, требуется: " + std::to_string(static_cast<int>(required)) + "%)";
                    std::cout << "Студент " << it->getId() << " отчислен: " << reason << std::endl;
                    break;
                }
                else {
                    std::cout << "Студент " << it->getId() << " сдал экзамен по " << discipline.getName()
                        << " (" << knowledge << "%)" << std::endl;
                }
            }
            else {
                std::cout << "Студент " << it->getId() << " получил зачет по " << discipline.getName() << std::endl;
            }
        }

        if (expelled) {
            int expelledStudentId = it->getId();
            notifyObservers(StudentExpelledEvent(expelledStudentId, reason));

            if (soundManager && !playedExpelSound) {
                soundManager->playSound("student_expel");
                playedExpelSound = true;
            }

            it = students.erase(it);
            expelledCount++;

            if (currentSemester == 1) {
                expelledAfterAutumn++;
            }
            else {
                expelledAfterSpring++;
            }
        }
        else {
            std::cout << "Студент " << it->getId() << " УСПЕШНО ПЕРЕВЕДЕН!" << std::endl;
            ++it;
        }
    }

    std::cout << "Отчислено студентов: " << expelledCount << std::endl;
    std::cout << "Осталось студентов: " << students.size() << std::endl;
}

void University::resetSemesterStats() {
    attendanceToday.clear();
    lectureDaysPassed = 0;
}

void University::nextSemester() {
    std::string oldSemesterName = getCurrentSemesterName();
    std::string newSemesterName = (currentSemester == 1) ? "Весенний" : "Осенний";

    std::cout << "ПЕРЕХОД С " << oldSemesterName << " НА " << newSemesterName << " СЕМЕСТР" << std::endl;

    notifyObservers(SemesterChangedEvent(currentSemester, newSemesterName));

    if (soundManager) {
        soundManager->playSound("semester_end");
    }

    currentSemester = (currentSemester == 1) ? 2 : 1;
    currentDay = 0;
    resetSemesterStats();

    std::cout << "Новый семестр: " << getCurrentSemesterName() << std::endl;
    std::cout << "Студентов: " << students.size() << std::endl;

    const auto& newDisciplines = getCurrentDisciplines();
    for (auto& student : students) {
        for (const auto& discipline : newDisciplines) {
            double baseKnowledge = RandomGenerator::getDouble(40.0, 70.0);
            student.initializeKnowledge(discipline.getName(), baseKnowledge);
        }
    }
}

int University::getStudentsMissed25Percent() const {
    if (totalLecturesConducted == 0) return 0;

    int count = 0;
    double threshold = totalLecturesConducted * 0.25;

    for (const auto& pair : totalLecturesAttended) {
        int attended = pair.second;
        int missed = totalLecturesConducted - attended;
        if (missed > threshold) {
            count++;
        }
    }

    return count;
}

double University::getAverageCompletedLabs() const {
    if (students.empty()) return 0.0;

    const auto& currentDiscs = getCurrentDisciplines();
    double totalLabs = 0.0;

    for (const auto& student : students) {
        for (const auto& discipline : currentDiscs) {
            totalLabs += student.getCompletedLabsCount(discipline.getName());
        }
    }

    return totalLabs / students.size();
}

double University::getUnsolvedLabsAtSemesterEnd() const {
    if (!isExamSession() && !isVacation()) {
        return -1.0;
    }

    if (students.empty()) return 0.0;

    const auto& currentDiscs = getCurrentDisciplines();
    double totalUnsolvedLabs = 0.0;

    for (const auto& student : students) {
        for (const auto& discipline : currentDiscs) {
            int completed = student.getCompletedLabsCount(discipline.getName());
            int total = discipline.getTotalLabs();
            totalUnsolvedLabs += (total - completed);
        }
    }

    return totalUnsolvedLabs / students.size();
}

const std::vector<Discipline>& University::getCurrentDisciplines() const {
    return (currentSemester == 1) ? autumnDisciplines : springDisciplines;
}

std::string University::getCurrentSemesterName() const {
    return (currentSemester == 1) ? "Осенний" : "Весенний";
}

std::string University::getCurrentPeriod() const {
    if (isTheoryPeriod()) {
        return "Теоретическая часть";
    }
    else if (isExamSession()) {
        return "Экзаменационная сессия";
    }
    else {
        return "Каникулы";
    }
}

double University::getAverageKnowledge() const {
    if (students.empty()) return 0.0;

    const auto& currentDiscs = getCurrentDisciplines();
    double totalKnowledge = 0.0;
    int count = 0;

    for (const auto& student : students) {
        for (const auto& discipline : currentDiscs) {
            totalKnowledge += student.getKnowledge(discipline.getName());
            count++;
        }
    }

    return totalKnowledge / count;
}

int University::getStudentsWithLowAttendance() const {
    int count = 0;
    for (const auto& student : students) {
        if (student.getResponsibility() < 60.0) {
            count++;
        }
    }
    return count;
}

int University::getExpelledStudents() const {
    return expelledAfterAutumn + expelledAfterSpring;
}