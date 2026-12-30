#pragma once

#include "Includes.hpp"

class GamemodeSelector;
class ColorSelector;
class ColorPicker;

class CustomColorLayer : public CCNode {

private:

    Function<void()> m_callback;

    GamemodeSelector* m_gamemodeSelector = nullptr;
    ColorSelector* m_colorSelector = nullptr;
    ColorPicker* m_colorPicker = nullptr;

    bool m_showingP1 = true;

    bool init() override;

    CustomColorLayer(Function<void()>);
    
public:

    static CustomColorLayer* create(Function<void()>);

    void setSelectedColor(PlayerColor);
    void updateColors();
    void updateGlow();

    bool isP1Selected();
    
};