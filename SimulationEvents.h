#pragma once
#include "EventSystem.h"
#include "Student.h"
#include "Discipline.h"
#include <string>

// Событие посещения лекции
class LectureAttendedEvent : public Event {
private:
    int studentId;
    std::string disciplineName;
    bool attended;

public:
    LectureAttendedEvent(int studentId, const std::string& disciplineName, bool attended)
        : studentId(studentId), disciplineName(disciplineName), attended(attended) {
    }

    std::string getType() const override { return "LectureAttended"; }

    int getStudentId() const { return studentId; }
    std::string getDisciplineName() const { return disciplineName; }
    bool wasAttended() const { return attended; }
};

// Событие выполнения лабораторной работы
class LabCompletedEvent : public Event {
private:
    int studentId;
    std::string disciplineName;
    int labNumber;
    bool success;

public:
    LabCompletedEvent(int studentId, const std::string& disciplineName, int labNumber, bool success)
        : studentId(studentId), disciplineName(disciplineName), labNumber(labNumber), success(success) {
    }

    std::string getType() const override { return "LabCompleted"; }

    int getStudentId() const { return studentId; }
    std::string getDisciplineName() const { return disciplineName; }
    int getLabNumber() const { return labNumber; }
    bool wasSuccessful() const { return success; }
};

// Событие отчисления студента
class StudentExpelledEvent : public Event {
private:
    int studentId;
    std::string reason;

public:
    StudentExpelledEvent(int studentId, const std::string& reason)
        : studentId(studentId), reason(reason) {
    }

    std::string getType() const override { return "StudentExpelled"; }

    int getStudentId() const { return studentId; }
    std::string getReason() const { return reason; }
};

// Событие изменения семестра
class SemesterChangedEvent : public Event {
private:
    int semester;
    std::string semesterName;

public:
    SemesterChangedEvent(int semester, const std::string& semesterName)
        : semester(semester), semesterName(semesterName) {
    }

    std::string getType() const override { return "SemesterChanged"; }

    int getSemester() const { return semester; }
    std::string getSemesterName() const { return semesterName; }
};

// Событие дня симуляции
class DayAdvancedEvent : public Event {
private:
    int currentDay;
    int currentSemester;

public:
    DayAdvancedEvent(int currentDay, int currentSemester)
        : currentDay(currentDay), currentSemester(currentSemester) {
    }

    std::string getType() const override { return "DayAdvanced"; }

    int getCurrentDay() const { return currentDay; }
    int getCurrentSemester() const { return currentSemester; }
};