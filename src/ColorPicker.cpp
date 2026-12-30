#include "ColorPicker.hpp"
#include "ColorCatalogPopup.hpp"

ColorPicker::ColorPicker(Function<void(const ccColor3B&)> callback)
    : m_callback(std::move(callback)) {}

ColorPicker* ColorPicker::create(Function<void(const ccColor3B&)> callback) {
    auto ret = new ColorPicker(std::move(callback));

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ColorPicker::init() {
    this->setAnchorPoint({0.5f, 0.5f});
    this->setLayout(
        SimpleAxisLayout::create(Axis::Column)
            ->setGap(5.5f)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
    );
    
    m_picker = CCControlColourPicker::create();
    m_picker->setScale(0.575f);
    m_picker->setDelegate(this);
    
    this->addChild(m_picker);

    auto container = CCNode::create();
    container->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
    );

    this->addChild(container);

    auto spr = CCSprite::createWithSpriteFrameName("hashtag.png"_spr);
    spr->setScale(0.085f);

    container->addChild(spr);

    container->addChild(AxisGap::create(3.f));

    m_hexInput = TextInput::create(84, "hex...");
    m_hexInput->setScale(0.5f);
    m_hexInput->setString("FFFFFF");
    m_hexInput->setFilter("0123456789ABCDEFabcdef");
    m_hexInput->setMaxCharCount(6);

    container->addChild(m_hexInput);

    container->addChild(AxisGap::create(15.5f));

    m_colorButton = Button::createWithSpriteFrameName("GJ_colorBtn_001.png", [this](Button* self) {
        ColorCatalogPopup::create([this, self](const ccColor3B& color) {
            m_picker->setColorValue(color);
            self->setColor(color);
        })->show();
    });
    m_colorButton->setScaleMultiplier(1.123f);
    m_colorButton->setScale(0.5f);
    m_colorButton->setPosition(m_colorButton->getScaledContentSize() / 2.f);

    container->addChild(m_colorButton);
    
    container->updateLayout();

    m_hexInput->setCallback([this](const std::string& str) {
        auto color = cc3bFromHexString(str).unwrapOr(ccColor3B{255, 255, 255});

        m_ignoreDelegate = true;
        
        m_picker->setColorValue(color);
        m_colorButton->setColor(color);
       
        m_ignoreDelegate = false;

        m_callback(color);
    });
    
    this->updateLayout();

    m_picker->setPosition(m_picker->getPosition() + m_picker->getScaledContentSize() / 2.f + CCPoint{3.15f, 0});
    m_colorButton->setPositionY(m_colorButton->getPositionY() - 0.1f);
    spr->setPositionY(spr->getPositionY() - 2.f);
    m_hexInput->setPositionY(m_hexInput->getPositionY() - 2.f);
    
    return true;
}

void ColorPicker::colorValueChanged(ccColor3B color) {
    if (m_ignoreDelegate) {
        return;
    }

    auto str = cc3bToHexString(color);

    if (utils::string::toLower(str) != utils::string::toLower(m_hexInput->getString())) {
        m_hexInput->setString(str);
    }
    
    m_colorButton->setColor(color);
    
    m_callback(color);
}

void ColorPicker::setColor(const ccColor3B& color) {
    m_ignoreDelegate = true;

    m_picker->setColorValue(color);

    auto str = cc3bToHexString(color);

    if (utils::string::toLower(str) != utils::string::toLower(m_hexInput->getString())) {
        m_hexInput->setString(str);
    }
    
    m_colorButton->setColor(color);
 
    m_ignoreDelegate = false;
}