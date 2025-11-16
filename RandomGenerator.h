#pragma once
#include <random>
#include <type_traits>

class RandomGenerator {
private:
    static std::mt19937& getGen() {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        return gen;
    }

public:
    // Для целочисленных типов
    template<typename T>
    static typename std::enable_if<std::is_integral<T>::value, T>::type
        getUniform(T min, T max) {
        std::uniform_int_distribution<T> dist(min, max);
        return dist(getGen());
    }

    // Для вещественных типов
    template<typename T>
    static typename std::enable_if<std::is_floating_point<T>::value, T>::type
        getUniform(T min, T max) {
        std::uniform_real_distribution<T> dist(min, max);
        return dist(getGen());
    }

    // Специализированные методы для конкретных типов
    static double getDouble(double min, double max) {
        std::uniform_real_distribution<double> dist(min, max);
        return dist(getGen());
    }

    static float getFloat(float min, float max) {
        std::uniform_real_distribution<float> dist(min, max);
        return dist(getGen());
    }

    static int getInt(int min, int max) {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(getGen());
    }

    static unsigned int getUInt(unsigned int min, unsigned int max) {
        std::uniform_int_distribution<unsigned int> dist(min, max);
        return dist(getGen());
    }

    static int getInt(int max) {
        return getInt(0, max);
    }

    // Для bool
    static bool getBool() {
        std::uniform_int_distribution<int> dist(0, 1);
        return dist(getGen()) == 1;
    }

    // Для получения случайного элемента из вектора
    template<typename T>
    static const T& getRandomElement(const std::vector<T>& elements) {
        if (elements.empty()) {
            throw std::runtime_error("Empty vector in getRandomElement");
        }
        std::uniform_int_distribution<size_t> dist(0, elements.size() - 1);
        return elements[dist(getGen())];
    }
};