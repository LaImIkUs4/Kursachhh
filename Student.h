#pragma once
#include <string>
#include <map>
#include <vector>
#include <random>

class Student {
private:
    int id;
    double responsibility;
    double learningAbility;
    std::map<std::string, double> knowledge;

    struct LabProgress {
        bool completed = false;
        int daysRemaining = 0;
        bool inProgress = false;
    };

    std::map<std::string, std::vector<LabProgress>> labProgress;

public:
    Student(int studentId, double resp, double learnAbility);

    bool willAttendLecture(double threshold = 70.0) const;
    void gainKnowledge(const std::string& discipline, double amount);

    bool tryStartLab(const std::string& discipline, double requiredKnowledge, int daysRequired);
    void updateLabProgress();
    int getCompletedLabsCount(const std::string& discipline) const;
    bool hasCompletedAllLabs(const std::string& discipline, int totalLabs) const;
    int getLabsInProgressCount(const std::string& discipline) const;

    void initializeKnowledge(const std::string& discipline, double initialKnowledge);

    int getId() const { return id; }
    double getResponsibility() const { return responsibility; }
    double getLearningAbility() const { return learningAbility; }
    double getKnowledge(const std::string& discipline) const;

    static Student createRandomStudent(int id, double minResp, double maxResp,
        double minLearn, double maxLearn);

    const std::map<std::string, std::vector<LabProgress>>& getAllLabProgress() const {
        return labProgress;
    }
};