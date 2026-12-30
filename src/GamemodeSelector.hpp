#pragma once

#include "Includes.hpp"

#include <Geode/ui/Toggler.hpp>

class GamemodeSelector : public CCNode {

private:

    Function<void(Gamemode)> m_callback;
    Function<void()> m_onDefaults;

    Button* m_defaultsButton = nullptr;
    
    std::array<Toggler*, 9> m_toggles;

    Gamemode m_selectedGamemode = Gamemode::Any;

    bool init() override;

    GamemodeSelector(Function<void(Gamemode)>, Function<void()>);
    
public:

    static GamemodeSelector* create(Function<void(Gamemode)>, Function<void()>);

    Gamemode getSelectedGamemode();

    void setDefaultsEnabled(bool);
    
};
