#pragma once
#include <string>
#include <vector>

enum class DisciplineType {
    EXAM,       // экзаменационная
    CREDIT      // зачетная
};

class Discipline {
private:
    std::string name;
    DisciplineType type;
    double requiredExamScore;   // минимальный балл для экзамена
    std::vector<double> labRequirements; // пороги для лабораторных
    int totalLabs;              // всего лабораторных работ

public:
    Discipline(const std::string& discName, DisciplineType discType,
        double examScore, const std::vector<double>& labReqs);

    std::string getName() const { return name; }
    DisciplineType getType() const { return type; }
    double getRequiredExamScore() const { return requiredExamScore; }
    const std::vector<double>& getLabRequirements() const { return labRequirements; }
    int getTotalLabs() const { return totalLabs; }
    std::string getTypeString() const;
    bool isExam() const { return type == DisciplineType::EXAM; }
};