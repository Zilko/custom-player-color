#include "OptionToggle.hpp"

OptionToggle* OptionToggle::create(ZStringView offSpr, ZStringView onSpr, ZStringView name) {
    auto ret = new OptionToggle();

    if (ret->init(offSpr, onSpr, name)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool OptionToggle::init(ZStringView offSpr, ZStringView onSpr, ZStringView name) {
    auto off = CCNode::create();
    off->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(5.f)
    );

    m_offSprite = CCSprite::createWithSpriteFrameName(offSpr.c_str());
    m_offSprite->setScale(0.425f);
    off->addChild(m_offSprite);

    m_offLabel = Label::create(name.c_str(), "bigFont.fnt");
    m_offLabel->setColor({200, 200, 200});
    m_offLabel->setOpacity(120);
    m_offLabel->setScale(0.297f);

    off->addChild(m_offLabel);

    off->updateLayout();

    m_offLabel->setPositionY(m_offLabel->getPositionY() + 0.8f);

    auto on = CCNode::create();
    on->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(5.f)
    );

    m_onSprite = CCSprite::createWithSpriteFrameName(onSpr.c_str());
    m_onSprite->setScale(0.435f);

    on->addChild(m_onSprite);

    m_onLabel = Label::create(name.c_str(), "bigFont.fnt");
    m_onLabel->setOpacity(220);
    m_onLabel->setScale(0.297f);

    on->addChild(m_onLabel);

    on->updateLayout();

    m_onLabel->setPositionY(m_onLabel->getPositionY() + 0.8f);

    if (!Toggler::init(off, on, nullptr)) {
        return false;
    }

    this->setScaleMultiplier(1.05f);

    return true;
}

void OptionToggle::setEnabled(bool enabled) {
    Toggler::setEnabled(enabled);

    m_offSprite->setOpacity(enabled ? 255 : 60);
    m_onSprite->setOpacity(enabled ? 255 : 60);
    m_offLabel->setOpacity(enabled ? 120 : 30);
    m_onLabel->setOpacity(enabled ? 220 : 30);
}