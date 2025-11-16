#include "Application.h"
#include <iostream>

int main() {
    try {
        Application app;
        if (app.initialize()) {
            app.run();
        }
        return 0;
    }
    catch (const std::exception& e) {
        std::cout << "КРИТИЧЕСКАЯ ОШИБКА: " << e.what() << std::endl;
        std::cout << "Нажмите любую клавишу для выхода..." << std::endl;
        system("pause");
        return -1;
    }
    catch (...) {
        std::cout << "НЕИЗВЕСТНАЯ КРИТИЧЕСКАЯ ОШИБКА" << std::endl;
        std::cout << "Нажмите любую клавишу для выхода..." << std::endl;
        system("pause");
        return -1;
    }
}