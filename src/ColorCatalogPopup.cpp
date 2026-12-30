#include "ColorCatalogPopup.hpp"

#include <Geode/ui/Button.hpp>

ColorCatalogPopup::ColorCatalogPopup(Function<void(const ccColor3B&)> onSelect)
    : m_onSelect(std::move(onSelect)) {}

ColorCatalogPopup* ColorCatalogPopup::create(Function<void(const ccColor3B&)> onSelect) {
    auto ret = new ColorCatalogPopup(std::move(onSelect));

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ColorCatalogPopup::init() {
    Popup::init(450, 245, "GJ_square05.png");

    this->setTitle("Select Color");

    const auto createButton = [this](int color, const CCPoint& pos) {
        auto btn = Button::createWithSpriteFrameName("GJ_colorBtn_001.png", [this](Button* sender) {
            m_onSelect(sender->getColor());
            this->onClose(nullptr);
        });
        btn->setColor(GameManager::get()->colorForIdx(color));
        btn->setScale(0.65f);
        btn->setPosition(pos + CCPoint{10, -23});

        m_mainLayer->addChild(btn);
    };

    createButton(51, {17, 217});
    createButton(19, {41, 217});
    createButton(48, {65, 217});
    createButton(9, {89, 217});
    createButton(62, {125, 217});
    createButton(63, {149, 217});
    createButton(10, {173, 217});
    createButton(29, {197, 217});
    createButton(70, {233, 217});
    createButton(42, {257, 217});
    createButton(11, {281, 217});
    createButton(27, {305, 217});
    createButton(72, {341, 217});
    createButton(73, {365, 217});
    createButton(0, {389, 217});
    createButton(1, {413, 217});
    createButton(37, {17, 193});
    createButton(53, {41, 193});
    createButton(54, {65, 193});
    createButton(55, {89, 193});
    createButton(26, {125, 193});
    createButton(59, {149, 193});
    createButton(60, {173, 193});
    createButton(61, {197, 193});
    createButton(71, {233, 193});
    createButton(14, {257, 193});
    createButton(31, {281, 193});
    createButton(45, {305, 193});
    createButton(105, {341, 193});
    createButton(28, {365, 193});
    createButton(32, {389, 193});
    createButton(20, {413, 193});
    createButton(25, {17, 169});
    createButton(56, {41, 169});
    createButton(57, {65, 169});
    createButton(58, {89, 169});
    createButton(30, {125, 169});
    createButton(64, {149, 169});
    createButton(65, {173, 169});
    createButton(66, {197, 169});
    createButton(46, {233, 169});
    createButton(67, {257, 169});
    createButton(68, {281, 169});
    createButton(69, {305, 169});
    createButton(2, {341, 169});
    createButton(38, {365, 169});
    createButton(79, {389, 169});
    createButton(80, {413, 169});
    createButton(74, {17, 135.4f});
    createButton(75, {41, 135.4f});
    createButton(44, {65, 135.4f});
    createButton(3, {89, 135.4f});
    createButton(83, {125, 135.4f});
    createButton(16, {149, 135.4f});
    createButton(4, {173, 135.4f});
    createButton(5, {197, 135.4f});
    createButton(52, {233, 135.4f});
    createButton(41, {257, 135.4f});
    createButton(6, {281, 135.4f});
    createButton(35, {305, 135.4f});
    createButton(98, {341, 135.4f});
    createButton(8, {365, 135.4f});
    createButton(36, {389, 135.4f});
    createButton(103, {413, 135.4f});
    createButton(40, {17, 111.399994f});
    createButton(76, {41, 111.399994f});
    createButton(77, {65, 111.399994f});
    createButton(78, {89, 111.399994f});
    createButton(22, {125, 111.399994f});
    createButton(39, {149, 111.399994f});
    createButton(84, {173, 111.399994f});
    createButton(50, {197, 111.399994f});
    createButton(47, {233, 111.399994f});
    createButton(23, {257, 111.399994f});
    createButton(92, {281, 111.399994f});
    createButton(93, {305, 111.399994f});
    createButton(7, {341, 111.399994f});
    createButton(13, {365, 111.399994f});
    createButton(24, {389, 111.399994f});
    createButton(104, {413, 111.399994f});
    createButton(33, {17, 87.399994f});
    createButton(21, {41, 87.399994f});
    createButton(81, {65, 87.399994f});
    createButton(82, {89, 87.399994f});
    createButton(34, {125, 87.399994f});
    createButton(85, {149, 87.399994f});
    createButton(86, {173, 87.399994f});
    createButton(87, {197, 87.399994f});
    createButton(49, {233, 87.399994f});
    createButton(95, {257, 87.399994f});
    createButton(96, {281, 87.399994f});
    createButton(97, {305, 87.399994f});
    createButton(43, {341, 87.399994f});
    createButton(99, {365, 87.399994f});
    createButton(100, {389, 87.399994f});
    createButton(101, {413, 87.399994f});
    createButton(106, {125, 63.399994f});
    createButton(88, {149, 63.399994f});
    createButton(89, {173, 63.399994f});
    createButton(90, {197, 63.399994f});
    createButton(12, {269, 53.799988f});
    createButton(91, {293, 53.799988f});
    createButton(17, {317, 53.799988f});
    createButton(102, {341, 53.799988f});
    createButton(18, {365, 53.799988f});
    createButton(94, {389, 53.799988f});
    createButton(15, {413, 53.799988f});

    return true;
}