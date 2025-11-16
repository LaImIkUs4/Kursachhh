#include "Application.h"
#include <iostream>
#include <windows.h>
#include <locale>

Application::Application()
    : window(sf::VideoMode(1600, 1000), L"Моделирование учебного процесса") {
}

void Application::setRussianConsole() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
}

void Application::setRussianLocale() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    std::locale::global(std::locale("ru_RU.UTF-8"));
}

bool Application::initialize() {
    setRussianConsole();
    setRussianLocale();

    // Связываем SimulationModel с InputPanel
    simulation.setInputPanel(&inputPanel);

    // Пытаемся загрузить сохраненные параметры
    inputPanel.loadParamsFromFile("params.txt");

    if (!renderer.loadFont()) {
        return false;
    }

    if (!buttonManager.loadFont()) {
        return false;
    }

    if (!inputPanel.loadFont()) {
        return false;
    }

#ifdef _WIN32
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        if (!font.loadFromFile("arial.ttf")) {
            return false;
        }
    }
#else
    if (!font.loadFromFile("/usr/share/fonts/truetype/freefont/FreeSans.ttf")) {
        if (!font.loadFromFile("arial.ttf")) {
            return false;
        }
    }
#endif

    setupUI();
    createButtons();

    simulation.getUniversity().getObservable().addObserver(&renderer);

    return true;
}

void Application::setupUI() {
    // Статус симуляции - оставляем на месте
    statusText.setFont(font);
    statusText.setCharacterSize(14);
    statusText.setFillColor(sf::Color::Red);
    statusText.setPosition(1300.0f, 520.0f);

    // Подсказка - перемещаем в самый низ окна
    hintText.setFont(font);
    hintText.setString(L"Горячие клавиши: S-старт, P-пауза, N-шаг, +/- - скорость, R-сброс, Esc-выход");
    hintText.setCharacterSize(12);
    hintText.setFillColor(sf::Color(100, 100, 100));
    hintText.setPosition(50.0f, 970.0f); // В самом низу основного окна
}

void Application::createButtons() {
    buttonManager.createMainButtons(
        [&]() { // СТАРТ
            simulation.startSimulation();
        },
        [&]() { // ПАУЗА
            if (simulation.getIsRunning() && !simulation.getIsPaused()) {
                simulation.pauseSimulation();
            }
            else if (simulation.getIsRunning() && simulation.getIsPaused()) {
                simulation.resumeSimulation();
            }
        },
        [&]() { // ШАГ
            simulation.nextStep();
            renderer.clearAnimations();
        },
        [&]() { // ЗВУК
            bool soundEnabled = simulation.getSoundManager().isEnabled();
            simulation.getSoundManager().setEnabled(!soundEnabled);
            buttonManager.updateSoundButtonText(!soundEnabled);
        }
    );

    // Добавляем обработчик для кнопки СБРОС
    buttonManager.getResetButton().action = [&]() {
        simulation.stopSimulation();
        simulation.startSimulation();
        std::cout << "Симуляция сброшена" << std::endl;
        };
}

void Application::handleHotkeys(sf::Event event) {
    if (event.key.code == sf::Keyboard::S) {
        simulation.startSimulation();
    }
    else if (event.key.code == sf::Keyboard::P) {
        if (simulation.getIsRunning() && !simulation.getIsPaused()) {
            simulation.pauseSimulation();
        }
        else if (simulation.getIsRunning() && simulation.getIsPaused()) {
            simulation.resumeSimulation();
        }
    }
    else if (event.key.code == sf::Keyboard::N) {
        simulation.nextStep();
        renderer.clearAnimations();
    }
    else if (event.key.code == sf::Keyboard::Add || event.key.code == sf::Keyboard::Equal) {
        // Увеличиваем скорость
        int currentSpeed = simulation.getSimulationSpeed();
        simulation.setSimulationSpeed(std::min(currentSpeed + 1, 10));
        std::cout << "Скорость симуляции: " << simulation.getSimulationSpeed() << "x" << std::endl;
    }
    else if (event.key.code == sf::Keyboard::Subtract || event.key.code == sf::Keyboard::Dash) {
        // Уменьшаем скорость
        int currentSpeed = simulation.getSimulationSpeed();
        simulation.setSimulationSpeed(std::max(currentSpeed - 1, 1));
        std::cout << "Скорость симуляции: " << simulation.getSimulationSpeed() << "x" << std::endl;
    }
    else if (event.key.code == sf::Keyboard::R) {
        // Сброс симуляции
        simulation.stopSimulation();
        simulation.startSimulation();
        std::cout << "Симуляция сброшена" << std::endl;
    }
}

void Application::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (inputPanel.getVisible()) {
            inputPanel.handleEvent(event);
        }
        else {
            buttonManager.handleEvent(event, window);

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }
                handleHotkeys(event);
            }
        }
    }
}

void Application::updateStatusText() {
    std::wstring statusStr = L"Статус: ";
    if (!simulation.getIsRunning()) {
        statusStr += L"Остановлено";
        statusText.setFillColor(sf::Color::Red);
    }
    else if (simulation.getIsPaused()) {
        statusStr += L"На паузе";
        statusText.setFillColor(sf::Color(255, 165, 0));
    }
    else {
        statusStr += L"Автозапуск";
        statusText.setFillColor(sf::Color::Green);
    }
    statusStr += L" | День: " + std::to_wstring(simulation.getCurrentDay());
    statusStr += L" | Скорость: " + std::to_wstring(simulation.getSimulationSpeed()) + L"x";
    statusText.setString(statusStr);
}

void Application::update() {
    renderer.updateAnimations();

    if (simulation.getIsRunning() && !simulation.getIsPaused()) {
        simulation.nextStep();
        renderer.clearAnimations();
        sf::sleep(sf::milliseconds(100));
    }

    updateStatusText();
}

void Application::render() {
    window.clear(sf::Color(240, 240, 240));

    if (inputPanel.getVisible()) {
        inputPanel.draw(window);
    }
    else {
        try {
            renderer.drawUniversity(window, simulation.getUniversity());
            renderer.drawStatistics(window, simulation.getUniversity(), simulation.getAverageKnowledge());
        }
        catch (const std::exception& e) {
            // Игнорируем ошибки отрисовки, переменная 'e' не используется
            (void)e; // Это убирает предупреждение о неиспользуемой переменной
        }

        buttonManager.draw(window);
        window.draw(statusText);
        window.draw(hintText);
    }

    window.display();

    if (simulation.getIsRunning() && !simulation.getIsPaused()) {
        sf::sleep(sf::milliseconds(1000 / simulation.getSimulationSpeed()));
    }
}

void Application::run() {
    while (window.isOpen()) {
        handleEvents();
        update();
        render();
    }
}