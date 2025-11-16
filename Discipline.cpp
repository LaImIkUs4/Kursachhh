#include "Discipline.h"

Discipline::Discipline(const std::string& discName, DisciplineType discType,
    double examScore, const std::vector<double>& labReqs)
    : name(discName), type(discType), requiredExamScore(examScore),
    labRequirements(labReqs), totalLabs(static_cast<int>(labReqs.size())) {
}

std::string Discipline::getTypeString() const {
    return (type == DisciplineType::EXAM) ? "Экзамен" : "Зачет";
}