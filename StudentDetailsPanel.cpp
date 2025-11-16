#include "StudentDetailsPanel.h"
#include <sstream>
#include <iomanip>

StudentDetailsPanel::StudentDetailsPanel(sf::Font& fontRef)
    : font(fontRef), isVisible(false), selectedStudent(nullptr), disciplines(nullptr) {

    panel.setSize(sf::Vector2f(400.0f, 500.0f));
    panel.setPosition(200.0f, 150.0f);
    panel.setFillColor(sf::Color(255, 255, 240, 240));
    panel.setOutlineColor(sf::Color::Blue);
    panel.setOutlineThickness(3);
}

void StudentDetailsPanel::setStudent(const Student* student, const std::vector<Discipline>* discs) {
    selectedStudent = student;
    disciplines = discs;
    isVisible = (student != nullptr);
}

void StudentDetailsPanel::draw(sf::RenderWindow& window) {
    if (!isVisible || !selectedStudent || !disciplines) return;

    window.draw(panel);

    // Заголовок
    sf::Text title;
    title.setFont(font);
    title.setString(L"ДЕТАЛЬНАЯ ИНФОРМАЦИЯ О СТУДЕНТЕ");
    title.setCharacterSize(18);
    title.setFillColor(sf::Color::Blue);
    title.setPosition(220.0f, 160.0f);
    window.draw(title);

    drawStudentInfo(window, 220.0f, 200.0f);
    drawDisciplineKnowledge(window, 220.0f, 280.0f);
    drawLabProgress(window, 220.0f, 400.0f);

    // Подсказка закрытия
    sf::Text hint;
    hint.setFont(font);
    hint.setString(L"Esc - закрыть");
    hint.setCharacterSize(12);
    hint.setFillColor(sf::Color::Black);
    hint.setPosition(220.0f, 620.0f);
    window.draw(hint);
}

void StudentDetailsPanel::drawStudentInfo(sf::RenderWindow& window, float x, float y) {
    sf::Text infoTitle;
    infoTitle.setFont(font);
    infoTitle.setString(L"ОСНОВНАЯ ИНФОРМАЦИЯ:");
    infoTitle.setCharacterSize(14);
    infoTitle.setFillColor(sf::Color::Black);
    infoTitle.setPosition(x, y);
    window.draw(infoTitle);

    std::wstringstream info;
    info << L"ID: " << selectedStudent->getId() << L"\n"
        << L"Ответственность: " << static_cast<int>(selectedStudent->getResponsibility()) << L"%\n"
        << L"Способность к обучению: " << static_cast<int>(selectedStudent->getLearningAbility()) << L"%";

    sf::Text infoText;
    infoText.setFont(font);
    infoText.setString(info.str());
    infoText.setCharacterSize(12);
    infoText.setFillColor(sf::Color::Black);
    infoText.setPosition(x + 10.0f, y + 25.0f);
    window.draw(infoText);
}

void StudentDetailsPanel::drawDisciplineKnowledge(sf::RenderWindow& window, float x, float y) {
    sf::Text knowledgeTitle;
    knowledgeTitle.setFont(font);
    knowledgeTitle.setString(L"ЗНАНИЯ ПО ДИСЦИПЛИНАМ:");
    knowledgeTitle.setCharacterSize(14);
    knowledgeTitle.setFillColor(sf::Color::Black);
    knowledgeTitle.setPosition(x, y);
    window.draw(knowledgeTitle);

    float currentY = y + 25.0f;
    for (const auto& discipline : *disciplines) {
        double knowledge = selectedStudent->getKnowledge(discipline.getName());

        // Название дисциплины и знания
        std::wstring discName = L"";
        if (discipline.getName() == "Математика") discName = L"Математика";
        else if (discipline.getName() == "Физика") discName = L"Физика";
        else if (discipline.getName() == "История") discName = L"История";
        else if (discipline.getName() == "Программирование") discName = L"Программирование";
        else if (discipline.getName() == "Алгоритмы") discName = L"Алгоритмы";
        else if (discipline.getName() == "Базы данных") discName = L"Базы данных";
        else discName = std::wstring(discipline.getName().begin(), discipline.getName().end());

        if (discName.length() > 15) {
            discName = discName.substr(0, 15) + L"...";
        }

        std::wstringstream knowledgeStr;
        knowledgeStr << discName << L": " << static_cast<int>(knowledge) << L"%";

        sf::Text knowledgeText;
        knowledgeText.setFont(font);
        knowledgeText.setString(knowledgeStr.str());
        knowledgeText.setCharacterSize(12);
        knowledgeText.setFillColor(knowledge < 30 ? sf::Color::Red :
            knowledge < 60 ? sf::Color(255, 165, 0) : sf::Color::Green);
        knowledgeText.setPosition(x + 10.0f, currentY);
        window.draw(knowledgeText);

        currentY += 20.0f;
    }
}

void StudentDetailsPanel::drawLabProgress(sf::RenderWindow& window, float x, float y) {
    sf::Text labsTitle;
    labsTitle.setFont(font);
    labsTitle.setString(L"ЛАБОРАТОРНЫЕ РАБОТЫ:");
    labsTitle.setCharacterSize(14);
    labsTitle.setFillColor(sf::Color::Black);
    labsTitle.setPosition(x, y);
    window.draw(labsTitle);

    float currentY = y + 25.0f;
    for (const auto& discipline : *disciplines) {
        int completed = selectedStudent->getCompletedLabsCount(discipline.getName());
        int inProgress = selectedStudent->getLabsInProgressCount(discipline.getName());
        int total = discipline.getTotalLabs();

        std::wstring discName = L"";
        if (discipline.getName() == "Математика") discName = L"Математика";
        else if (discipline.getName() == "Физика") discName = L"Физика";
        else if (discipline.getName() == "История") discName = L"История";
        else if (discipline.getName() == "Программирование") discName = L"Программирование";
        else if (discipline.getName() == "Алгоритмы") discName = L"Алгоритмы";
        else if (discipline.getName() == "Базы данных") discName = L"Базы данных";
        else discName = std::wstring(discipline.getName().begin(), discipline.getName().end());

        if (discName.length() > 12) {
            discName = discName.substr(0, 12) + L"...";
        }

        std::wstringstream labsStr;
        labsStr << discName << L": " << completed << L"/" << total;
        if (inProgress > 0) {
            labsStr << L" (+" << inProgress << L" в работе)";
        }

        sf::Text labsText;
        labsText.setFont(font);
        labsText.setString(labsStr.str());
        labsText.setCharacterSize(12);
        labsText.setFillColor(completed == total ? sf::Color::Green :
            completed + inProgress > 0 ? sf::Color(255, 165, 0) : sf::Color::Red);
        labsText.setPosition(x + 10.0f, currentY);
        window.draw(labsText);

        currentY += 20.0f;
    }
}