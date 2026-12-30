#pragma once

#include "Includes.hpp"

class ColorPicker : public CCNode, public ColorPickerDelegate {

private:

    Function<void(const ccColor3B&)> m_callback;

    CCControlColourPicker* m_picker = nullptr;
    TextInput* m_hexInput = nullptr;
    Button* m_colorButton = nullptr;

    bool m_ignoreDelegate = false;

    bool init() override;

    void colorValueChanged(ccColor3B) override;

    ColorPicker(Function<void(const ccColor3B&)>);

public:

    static ColorPicker* create(Function<void(const ccColor3B&)>);

    void setColor(const ccColor3B&);
    
};