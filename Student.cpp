#include "Student.h"
#include "RandomGenerator.h"
#include <iostream>

Student::Student(int studentId, double resp, double learnAbility)
    : id(studentId), responsibility(resp), learningAbility(learnAbility) {
}

bool Student::willAttendLecture(double threshold) const {
    return responsibility >= threshold;
}

void Student::gainKnowledge(const std::string& discipline, double amount) {
    knowledge[discipline] += amount * learningAbility;
    if (knowledge[discipline] > 100.0) knowledge[discipline] = 100.0;
}

bool Student::tryStartLab(const std::string& discipline, double requiredKnowledge, int daysRequired) {
    double currentKnowledge = getKnowledge(discipline);

    // Отладочный вывод
    std::cout << "Студент " << id << " проверяет лабу по " << discipline
        << ": знания=" << currentKnowledge << "%, требуется=" << requiredKnowledge << "%" << std::endl;

    if (currentKnowledge >= requiredKnowledge) {
        auto& labs = labProgress[discipline];
        for (size_t i = 0; i < labs.size(); ++i) {
            if (!labs[i].inProgress && !labs[i].completed) {
                labs[i].inProgress = true;
                labs[i].daysRemaining = daysRequired;
                std::cout << "Студент " << id << " НАЧАЛ лабу " << (i + 1)
                    << " по " << discipline << " на " << daysRequired << " дней" << std::endl;
                return true;
            }
        }
    }
    return false;
}

void Student::updateLabProgress() {
    for (auto& disciplineLabs : labProgress) {
        for (size_t i = 0; i < disciplineLabs.second.size(); ++i) {
            auto& lab = disciplineLabs.second[i];
            if (lab.inProgress && lab.daysRemaining > 0) {
                lab.daysRemaining--;
                if (lab.daysRemaining <= 0) {
                    lab.completed = true;
                    lab.inProgress = false;
                    std::cout << "Студент " << id << " ЗАВЕРШИЛ лабу " << (i + 1)
                        << " по " << disciplineLabs.first << std::endl;
                }
            }
        }
    }
}

int Student::getCompletedLabsCount(const std::string& discipline) const {
    auto it = labProgress.find(discipline);
    if (it != labProgress.end()) {
        int count = 0;
        for (const auto& lab : it->second) {
            if (lab.completed) count++;
        }
        return count;
    }
    return 0;
}

bool Student::hasCompletedAllLabs(const std::string& discipline, int totalLabs) const {
    return getCompletedLabsCount(discipline) >= totalLabs;
}

int Student::getLabsInProgressCount(const std::string& discipline) const {
    auto it = labProgress.find(discipline);
    if (it != labProgress.end()) {
        int count = 0;
        for (const auto& lab : it->second) {
            if (lab.inProgress) count++;
        }
        return count;
    }
    return 0;
}

void Student::initializeKnowledge(const std::string& discipline, double initialKnowledge) {
    knowledge[discipline] = initialKnowledge;

    if (labProgress[discipline].empty()) {
        labProgress[discipline] = std::vector<LabProgress>(3);
    }
}

double Student::getKnowledge(const std::string& discipline) const {
    auto it = knowledge.find(discipline);
    return (it != knowledge.end()) ? it->second : 0.0;
}

Student Student::createRandomStudent(int id, double minResp, double maxResp,
    double minLearn, double maxLearn) {

    double resp = RandomGenerator::getDouble(minResp, maxResp);
    double learn = RandomGenerator::getDouble(minLearn, maxLearn);

    return Student(id, resp, learn);
}