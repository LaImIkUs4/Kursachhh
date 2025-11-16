#include "StatisticsRenderer.h"
#include <sstream>
#include <iomanip>

StatisticsRenderer::StatisticsRenderer(sf::Font& fontRef) : font(fontRef) {
}

void StatisticsRenderer::drawStatistics(sf::RenderWindow& window, const University& university, double avgKnowledge) {
    // Фон панели статистики - убираем outline чтобы не было двойной рамки
    sf::RectangleShape statsPanel(sf::Vector2f(320.0f, 250.0f));
    statsPanel.setPosition(1280.0f, 50.0f);
    statsPanel.setFillColor(sf::Color(200, 200, 255, 220));
    // Убираем outline - была двойная рамка
    // statsPanel.setOutlineColor(sf::Color::Black);
    // statsPanel.setOutlineThickness(2);
    window.draw(statsPanel);

    // Заголовок статистики
    sf::Text statsTitle;
    statsTitle.setFont(font);
    statsTitle.setString(L"СТАТИСТИКА");
    statsTitle.setCharacterSize(16);
    statsTitle.setFillColor(sf::Color::Black);
    statsTitle.setPosition(1295.0f, 60.0f);
    window.draw(statsTitle);

    std::wstringstream stats;

    // Семестр и день
    std::string semesterName = university.getCurrentSemesterName();
    if (semesterName == "Осенний") {
        stats << L"Осенний семестр\n";
    }
    else {
        stats << L"Весенний семестр\n";
    }
    stats << L"День: " << university.getCurrentDay() << L"/" << university.getDaysInSemester() << L"\n";

    // Прогресс семестра с прогресс-баром
    double semesterProgress = static_cast<double>(university.getCurrentDay()) / university.getDaysInSemester() * 100;
    stats << L"Прогресс: " << static_cast<int>(semesterProgress) << L"%\n";

    // Визуальный прогресс-бар
    sf::RectangleShape progressBg(sf::Vector2f(120.0f, 8.0f));
    progressBg.setPosition(1295.0f, 125.0f);
    progressBg.setFillColor(sf::Color(200, 200, 200));
    progressBg.setOutlineColor(sf::Color::Black);
    progressBg.setOutlineThickness(1);
    window.draw(progressBg);

    sf::RectangleShape progressBar(sf::Vector2f(120.0f * static_cast<float>(semesterProgress / 100.0f), 8.0f));
    progressBar.setPosition(1295.0f, 125.0f);
    progressBar.setFillColor(sf::Color(0, 150, 0));
    window.draw(progressBar);

    // Основная статистика
    std::wstringstream mainStats;
    mainStats << L"Студентов: " << university.getStudents().size() << L"\n";
    mainStats << L"Ср. знания: " << static_cast<int>(avgKnowledge) << L"%\n";
    mainStats << L"Пропустили >25%: " << university.getStudentsMissed25Percent() << L"\n";
    mainStats << L"Отчислено всего: " << university.getExpelledStudents() << L"\n";
    mainStats << L" - осень: " << university.getExpelledAfterAutumn() << L"\n";
    mainStats << L" - весна: " << university.getExpelledAfterSpring() << L"\n";
    mainStats << L"Ср. лаб на студ: " << std::fixed << std::setprecision(1) << university.getAverageCompletedLabs() << L"\n";
    mainStats << L"Занятий <50%: " << university.getLessonsWithLowAttendance() << L"\n";

    // Несданные лабы
    double unsolvedLabs = university.getUnsolvedLabsAtSemesterEnd();
    if (unsolvedLabs >= 0) {
        mainStats << L"Не сдано лаб: " << std::fixed << std::setprecision(1) << unsolvedLabs;
    }
    else {
        mainStats << L"Не сдано лаб: -";
    }

    sf::Text statsText;
    statsText.setFont(font);
    statsText.setString(mainStats.str());
    statsText.setCharacterSize(11);
    statsText.setFillColor(sf::Color::Black);
    statsText.setPosition(1295.0f, 140.0f);
    window.draw(statsText);
}