#pragma once

#include "Includes.hpp"

class ColorSelector : public CCNode {

private:

    Function<void(PlayerColor)> m_callback;

    CCSprite* m_selectedSprite = nullptr;

    std::array<Button*, 3> m_buttons;

    PlayerColor m_selectedColor;

    bool init() override;

    ColorSelector(Function<void(PlayerColor)>);

public:

    static ColorSelector* create(Function<void(PlayerColor)>);

    void setSelectedColor(PlayerColor);
    PlayerColor getSelectedColor();
    
    void setColor(PlayerColor, const ccColor3B&);
    void setColor(const ccColor3B&);
    
    const ccColor3B& getColor(PlayerColor);
    const ccColor3B& getColor();

    ColorSet getColorSet();
    
    void setGlowEnabled(bool);
    
};