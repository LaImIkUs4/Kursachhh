#pragma once
#include <vector>
#include <map>
#include <string>
#include "Student.h"
#include "Discipline.h"
#include "EventSystem.h"

class SoundManager;
class InputPanel;

class University : public Observable {
private:
    std::vector<Student> students;
    std::vector<Discipline> autumnDisciplines;
    std::vector<Discipline> springDisciplines;

    // Параметры моделирования
    int currentSemester;
    int currentDay;
    int daysInSemester;
    int daysInTheory;
    int daysInSession;
    int daysInVacation;
    int lectureDaysPassed;

    // Статистика по ТЗ
    std::map<int, bool> attendanceToday;
    std::map<int, int> lectureAttendance;
    std::map<int, int> totalLecturesAttended;
    int totalLecturesConducted;
    int lessonsWithLowAttendance;
    int expelledAfterAutumn;
    int expelledAfterSpring;

    SoundManager* soundManager;
    InputPanel* inputPanel;

public:
    University();

    void setInputPanel(InputPanel* panel) { inputPanel = panel; }
    void setSoundManager(SoundManager* soundMgr) { soundManager = soundMgr; }

    void initialize(int studentCount,
        const std::vector<Discipline>& autumnDiscs,
        const std::vector<Discipline>& springDiscs,
        double minInitialKnowledge, double maxInitialKnowledge);

    void simulateDay();
    void conductLectures();
    void conductLabWork();
    void processExamSession();

    void nextSemester();
    void setSemesterParams(int p1, int p2, int p3);

    const std::vector<Student>& getStudents() const { return students; }
    const std::vector<Discipline>& getCurrentDisciplines() const;
    const std::vector<Discipline>& getAutumnDisciplines() const { return autumnDisciplines; }
    const std::vector<Discipline>& getSpringDisciplines() const { return springDisciplines; }

    int getCurrentDay() const { return currentDay; }
    int getCurrentSemester() const { return currentSemester; }
    int getDaysInSemester() const { return daysInSemester; }
    int getDaysInTheory() const { return daysInTheory; }
    int getDaysInSession() const { return daysInSession; }
    int getDaysInVacation() const { return daysInVacation; }
    int getLectureDaysPassed() const { return lectureDaysPassed; }
    std::string getCurrentSemesterName() const;

    // Статистика по ТЗ
    double getAverageKnowledge() const;
    int getStudentsWithLowAttendance() const;
    int getStudentsMissed25Percent() const;
    int getExpelledStudents() const;
    int getExpelledAfterAutumn() const { return expelledAfterAutumn; }
    int getExpelledAfterSpring() const { return expelledAfterSpring; }
    double getAverageCompletedLabs() const;
    int getLessonsWithLowAttendance() const { return lessonsWithLowAttendance; }
    double getUnsolvedLabsAtSemesterEnd() const;
    std::string getCurrentPeriod() const;

    Observable& getObservable() { return *this; }

private:
    bool isTheoryPeriod() const;
    bool isExamSession() const;
    bool isVacation() const;
    void resetSemesterStats();
    void updateAttendanceStatistics(int attendedCount, int totalStudents);
};