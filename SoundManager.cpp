#include "SoundManager.h"
#include <iostream>

SoundManager::SoundManager() : enabled(true) {}

bool SoundManager::loadSounds() {
    // Список звуковых файлов
    std::vector<std::string> soundNames = {
        "lecture_start", "lab_complete", "student_expel", "semester_end"
    };

    std::vector<std::string> soundFiles = {
        "sounds/lecture_start.wav",
        "sounds/lab_complete.wav",
        "sounds/student_expel.wav",
        "sounds/semester_end.wav"
    };

    bool allLoaded = true;

    for (size_t i = 0; i < soundFiles.size(); ++i) {
        sf::SoundBuffer buffer;
        if (buffer.loadFromFile(soundFiles[i])) {
            soundBuffers[soundNames[i]] = buffer;
            sf::Sound sound;
            sound.setBuffer(soundBuffers[soundNames[i]]);
            sounds[soundNames[i]] = sound;
            std::cout << "Звук загружен: " << soundFiles[i] << std::endl;
        }
        else {
            std::cout << "Не удалось загрузить звук: " << soundFiles[i] << std::endl;
            allLoaded = false;
        }
    }

    if (!allLoaded) {
        std::cout << "Используются звуковые заглушки" << std::endl;
    }

    return allLoaded;
}

void SoundManager::playSound(const std::string& soundName) {
    if (!enabled) return;

    auto it = sounds.find(soundName);
    if (it != sounds.end()) {
        it->second.play();
        std::cout << "Воспроизведен звук: " << soundName << std::endl;
    }
}

void SoundManager::setEnabled(bool enable) {
    enabled = enable;
}

bool SoundManager::isEnabled() const {
    return enabled;
}

void SoundManager::onEvent(const Event& event) {
    if (!enabled) return;

    std::cout << "SoundManager получил событие: " << event.getType() << std::endl;

    if (event.getType() == "LectureAttended") {
        const LectureAttendedEvent& lectureEvent = static_cast<const LectureAttendedEvent&>(event);
        if (lectureEvent.wasAttended()) {
            std::cout << "Студент " << lectureEvent.getStudentId() << " посетил лекцию по " << lectureEvent.getDisciplineName() << std::endl;
            // Можно добавить звук успешного посещения лекции
            // playSound("lecture_attended");
        }
    }
    else if (event.getType() == "LabCompleted") {
        const LabCompletedEvent& labEvent = static_cast<const LabCompletedEvent&>(event);
        if (labEvent.wasSuccessful()) {
            std::cout << "Студент " << labEvent.getStudentId() << " сдал лабу по " << labEvent.getDisciplineName() << std::endl;
            playSound("lab_complete");
        }
    }
    else if (event.getType() == "StudentExpelled") {
        const StudentExpelledEvent& expelEvent = static_cast<const StudentExpelledEvent&>(event);
        std::cout << "Студент " << expelEvent.getStudentId() << " отчислен: " << expelEvent.getReason() << std::endl;
        playSound("student_expel");
    }
    else if (event.getType() == "SemesterChanged") {
        const SemesterChangedEvent& semesterEvent = static_cast<const SemesterChangedEvent&>(event);
        std::cout << "Семестр изменен на: " << semesterEvent.getSemesterName() << std::endl;
        playSound("semester_end");
    }
    else if (event.getType() == "DayAdvanced") {
        const DayAdvancedEvent& dayEvent = static_cast<const DayAdvancedEvent&>(event);
        std::cout << "День продвинут: " << dayEvent.getCurrentDay() << ", семестр: " << dayEvent.getCurrentSemester() << std::endl;
    }
}