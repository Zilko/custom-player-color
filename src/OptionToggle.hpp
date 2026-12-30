#pragma once

#include "Includes.hpp"

#include <Geode/ui/Toggler.hpp>

class OptionToggle : public Toggler {

private:

    CCSprite* m_offSprite;
    CCSprite* m_onSprite;
    Label* m_offLabel;
    Label* m_onLabel;

    bool init(ZStringView offSpr, ZStringView onSpr, ZStringView name);

public:

    static OptionToggle* create(ZStringView offSpr, ZStringView onSpr, ZStringView name);
    
    void setEnabled(bool) override;
    
};
