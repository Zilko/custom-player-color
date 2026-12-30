#include "ColorSelector.hpp"

ColorSelector::ColorSelector(Function<void(PlayerColor)> callback)
    : m_callback(std::move(callback)) {}

ColorSelector* ColorSelector::create(Function<void(PlayerColor)> callback) {
    auto ret = new ColorSelector(std::move(callback));

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    
    delete ret;
    return nullptr;
}

bool ColorSelector::init() {
    this->setAnchorPoint({1, 0.5f});
    this->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setGap(6.7f)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
    );

    for (int i = 0; i < 3; i++) {
        auto btn = Button::createWithSpriteFrameName("GJ_colorBtn_001.png", [this](Button* self) {
            auto color = static_cast<PlayerColor>(self->getTag());

            this->setSelectedColor(color);
            
            m_callback(color);
        });
        btn->setScaleMultiplier(1.08f);
        btn->setScale(0.45f);
        btn->setTag(i);
        
        this->addChild(btn);

        m_buttons[i] = btn;
    }

    this->updateLayout();

    m_selectedSprite = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
    m_selectedSprite->setScale(0.55f);

    this->addChild(m_selectedSprite);

    this->setSelectedColor(PlayerColor::Main);
    
    return true;
}

void ColorSelector::setSelectedColor(PlayerColor color) {
    auto button = m_buttons[color];

    m_selectedSprite->setPosition(button->getPosition());

    for (auto _button : m_buttons) {
        _button->setEnabled(_button != button);
    }

    m_selectedColor = color;
}

PlayerColor ColorSelector::getSelectedColor() {
    return m_selectedColor;
}

void ColorSelector::setColor(PlayerColor playerColor, const ccColor3B& color) {
    m_buttons[playerColor]->setColor(color);
}

void ColorSelector::setColor(const ccColor3B& color) {
    m_buttons[m_selectedColor]->setColor(color);
}

const ccColor3B& ColorSelector::getColor(PlayerColor color) {
    return m_buttons[color]->getColor();
}

const ccColor3B& ColorSelector::getColor() {
    return m_buttons[m_selectedColor]->getColor();
}

ColorSet ColorSelector::getColorSet() {
    return ColorSet{
        this->getColor(PlayerColor::Main),
        this->getColor(PlayerColor::Secondary),
        this->getColor(PlayerColor::Glow)
    };
}

void ColorSelector::setGlowEnabled(bool enabled) {
    auto button = m_buttons[PlayerColor::Glow];

    button->setEnabled(enabled);
    button->setOpacity(enabled ? 255 : 50);

    if (!enabled && this->getSelectedColor() == PlayerColor::Glow) {
        this->setSelectedColor(PlayerColor::Main);
        m_callback(PlayerColor::Main);
    }
}