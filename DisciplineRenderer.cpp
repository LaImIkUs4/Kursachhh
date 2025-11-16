#include "DisciplineRenderer.h"
#include <locale>
#include <codecvt>
#include <iostream>

DisciplineRenderer::DisciplineRenderer(sf::Font& fontRef) : font(fontRef) {
}

std::wstring DisciplineRenderer::stringToWide(const std::string& str) {
    try {
        std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
        return converter.from_bytes(str);
    }
    catch (const std::exception& e) {
        (void)e;
        std::wstring result;
        for (unsigned char c : str) {
            result += static_cast<wchar_t>(c);
        }
        return result;
    }
}

void DisciplineRenderer::drawDisciplines(sf::RenderWindow& window, const std::vector<Discipline>& disciplines, int currentDay) {
    if (disciplines.empty()) {
        return;
    }

    sf::Text title;
    title.setFont(font);
    title.setString(L"ДИСЦИПЛИНЫ СЕМЕСТРА");
    title.setCharacterSize(20);
    title.setFillColor(sf::Color::Black);
    title.setPosition(100.0f, 60.0f);
    window.draw(title);

    // Определяем активные занятия сегодня
    bool isSchoolDay = (currentDay % 7 < 5);
    int totalActivities = static_cast<int>(disciplines.size()) * 2;
    int activeActivityToday = 0;
    if (totalActivities > 0) {
        activeActivityToday = currentDay % totalActivities;
    }

    // Параметры сетки
    float cellWidth = 500.0f;
    float cellHeight = 60.0f;
    float horizontalSpacing = 520.0f;
    float verticalSpacing = 70.0f;
    int itemsPerRow = 2;

    for (size_t i = 0; i < disciplines.size() && i < 8; ++i) {
        const auto& disc = disciplines[i];

        // Расчет позиции в сетке
        int row = static_cast<int>(i) / itemsPerRow;
        int col = static_cast<int>(i) % itemsPerRow;

        // Базовые координаты для всей ячейки
        float baseX = 50.0f + static_cast<float>(col) * horizontalSpacing;
        float baseY = 100.0f + static_cast<float>(row) * verticalSpacing;

        // Проверка на выход за границы
        if (baseX + cellWidth > 1200.0f) {
            row++;
            col = 0;
            baseX = 50.0f;
            baseY = 100.0f + static_cast<float>(row) * verticalSpacing;
        }

        if (baseY + cellHeight > 400.0f) {
            break;
        }

        // === ЛЕКЦИЯ (левая часть) ===
        float lectureX = baseX;
        float lectureY = baseY;
        float lectureWidth = 240.0f;

        sf::RectangleShape lectureRect(sf::Vector2f(lectureWidth, cellHeight));
        lectureRect.setPosition(lectureX, lectureY);

        bool isLectureActive = isSchoolDay && (static_cast<int>(i * 2) == activeActivityToday);
        if (isLectureActive) {
            lectureRect.setFillColor(sf::Color(255, 255, 100));
            lectureRect.setOutlineThickness(3);
        }
        else {
            lectureRect.setFillColor(disc.isExam() ? sf::Color(255, 200, 200) : sf::Color(200, 200, 255));
            lectureRect.setOutlineThickness(1);
        }
        lectureRect.setOutlineColor(sf::Color::Black);
        window.draw(lectureRect);

        // РУССКОЕ НАЗВАНИЕ ДИСЦИПЛИНЫ - ОСНОВНОЕ
        std::wstring discName = L"";
        std::string discEngName = disc.getName();

        // ПРЕОБРАЗОВАНИЕ НАЗВАНИЙ
        if (discEngName == "Математика") discName = L"Математика";
        else if (discEngName == "Физика") discName = L"Физика";
        else if (discEngName == "История") discName = L"История";
        else if (discEngName == "Химия") discName = L"Химия";
        else if (discEngName == "Информатика") discName = L"Информатика";
        else if (discEngName == "Программирование") discName = L"Программирование";
        else if (discEngName == "Алгоритмы") discName = L"Алгоритмы";
        else if (discEngName == "Базы данных") discName = L"Базы данных";
        else if (discEngName == "Сети") discName = L"Сети";
        else if (discEngName == "ОС") discName = L"ОС";
        else if (discEngName.find("Экзамен_Осень") != std::string::npos) discName = L"Экзамен Осень";
        else if (discEngName.find("Зачет_Осень") != std::string::npos) discName = L"Зачет Осень";
        else if (discEngName.find("Экзамен_Весна") != std::string::npos) discName = L"Экзамен Весна";
        else if (discEngName.find("Зачет_Весна") != std::string::npos) discName = L"Зачет Весна";
        else discName = stringToWide(discEngName);

        // ОСНОВНОЕ НАЗВАНИЕ ДИСЦИПЛИНЫ (крупнее)
        sf::Text discNameText;
        discNameText.setFont(font);
        discNameText.setString(discName);
        discNameText.setCharacterSize(12); // Увеличили размер
        discNameText.setFillColor(sf::Color::Black);
        discNameText.setPosition(lectureX + 5.0f, lectureY + 5.0f);
        window.draw(discNameText);

        // Тип занятия (под названием)
        sf::Text typeText;
        typeText.setFont(font);
        typeText.setString(L"Лекция • " + std::wstring(disc.isExam() ? L"Экзамен" : L"Зачет"));
        typeText.setCharacterSize(10);
        typeText.setFillColor(sf::Color(0, 0, 139));
        typeText.setPosition(lectureX + 5.0f, lectureY + 25.0f);
        window.draw(typeText);

        // Требования для экзамена
        if (disc.isExam()) {
            sf::Text examReq;
            examReq.setFont(font);
            examReq.setString(L"Мин. экзамен: " + std::to_wstring(static_cast<int>(disc.getRequiredExamScore())) + L"%");
            examReq.setCharacterSize(9);
            examReq.setFillColor(sf::Color(139, 0, 0));
            examReq.setPosition(lectureX + 5.0f, lectureY + 40.0f);
            window.draw(examReq);
        }

        // Индикатор активной лекции
        if (isLectureActive) {
            sf::Text activeLectureText;
            activeLectureText.setFont(font);
            activeLectureText.setString(L"▶ СЕЙЧАС");
            activeLectureText.setCharacterSize(8);
            activeLectureText.setFillColor(sf::Color::Red);
            activeLectureText.setPosition(lectureX + 160.0f, lectureY + 25.0f);
            window.draw(activeLectureText);
        }

        // === ЛАБОРАТОРНЫЕ (правая часть) ===
        float labX = baseX + lectureWidth + 10.0f;
        float labY = baseY;
        float labWidth = 240.0f;

        sf::RectangleShape labRect(sf::Vector2f(labWidth, cellHeight));
        labRect.setPosition(labX, labY);

        bool isLabActive = isSchoolDay && (static_cast<int>(i * 2 + 1) == activeActivityToday);
        if (isLabActive) {
            labRect.setFillColor(sf::Color(255, 255, 100));
            labRect.setOutlineThickness(3);
        }
        else {
            labRect.setFillColor(disc.isExam() ? sf::Color(255, 220, 220) : sf::Color(220, 220, 255));
            labRect.setOutlineThickness(1);
        }
        labRect.setOutlineColor(sf::Color::Black);
        window.draw(labRect);

        // Название дисциплины для лаб
        sf::Text labNameText;
        labNameText.setFont(font);
        labNameText.setString(discName);
        labNameText.setCharacterSize(12);
        labNameText.setFillColor(sf::Color::Black);
        labNameText.setPosition(labX + 5.0f, labY + 5.0f);
        window.draw(labNameText);

        // Информация о лабораторных
        sf::Text labsInfo;
        labsInfo.setFont(font);
        labsInfo.setString(L"Лабораторные: " + std::to_wstring(disc.getTotalLabs()) + L" работ");
        labsInfo.setCharacterSize(10);
        labsInfo.setFillColor(sf::Color(0, 0, 139));
        labsInfo.setPosition(labX + 5.0f, labY + 25.0f);
        window.draw(labsInfo);

        // Требования для лабораторных
        if (!disc.getLabRequirements().empty()) {
            sf::Text labReq;
            labReq.setFont(font);

            std::wstring requirementsStr = L"Пороги знаний: ";
            for (size_t j = 0; j < disc.getLabRequirements().size() && j < 2; ++j) {
                requirementsStr += std::to_wstring(static_cast<int>(disc.getLabRequirements()[j])) + L"%";
                if (j < disc.getLabRequirements().size() - 1 && j < 1) {
                    requirementsStr += L", ";
                }
            }
            if (disc.getLabRequirements().size() > 2) {
                requirementsStr += L"...";
            }

            labReq.setString(requirementsStr);
            labReq.setCharacterSize(9);
            labReq.setFillColor(sf::Color(0, 100, 0));
            labReq.setPosition(labX + 5.0f, labY + 40.0f);
            window.draw(labReq);
        }

        // Индикатор активных лаб
        if (isLabActive) {
            sf::Text activeLabText;
            activeLabText.setFont(font);
            activeLabText.setString(L"▶ СЕЙЧАС");
            activeLabText.setCharacterSize(8);
            activeLabText.setFillColor(sf::Color::Red);
            activeLabText.setPosition(labX + 180.0f, labY + 25.0f);
            window.draw(activeLabText);
        }
    }
}