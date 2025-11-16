#pragma once
#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <vector>
#include "SimulationEvents.h"
#include "EventSystem.h"
#include "SimulationEvents.h"

class SoundManager : public Observer {
private:
    std::map<std::string, sf::SoundBuffer> soundBuffers;
    std::map<std::string, sf::Sound> sounds;
    bool enabled;

public:
    SoundManager();
    bool loadSounds();
    void playSound(const std::string& soundName);
    void setEnabled(bool enable);
    bool isEnabled() const;

    // Реализация Observer - ДОЛЖЕН БЫТЬ ОБЪЯВЛЕН
    void onEvent(const Event& event) override;
};