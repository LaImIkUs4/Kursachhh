#pragma once
#include <string>
#include <memory>
#include <vector>

// Базовый класс для всех событий
class Event {
public:
    virtual ~Event() = default;
    virtual std::string getType() const = 0;
};

// Интерфейс наблюдателя
class Observer {
public:
    virtual ~Observer() = default;
    virtual void onEvent(const Event& event) = 0;
};

class Observable {
private:
    std::vector<Observer*> observers;

public:
    virtual ~Observable() = default;  // Добавляем виртуальный деструктор

    void addObserver(Observer* observer) {
        observers.push_back(observer);
    }

    void removeObserver(Observer* observer) {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }

protected:
    void notifyObservers(const Event& event) {
        for (auto observer : observers) {
            observer->onEvent(event);
        }
    }
};