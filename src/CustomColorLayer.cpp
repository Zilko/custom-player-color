#include "CustomColorLayer.hpp"
#include "ColorPicker.hpp"
#include "GamemodeSelector.hpp"
#include "ColorSelector.hpp"
#include "OptionToggle.hpp"

#include <Geode/ui/Toggler.hpp>

CustomColorLayer::CustomColorLayer(Function<void()> callback)
    : m_callback(std::move(callback)) {}

CustomColorLayer* CustomColorLayer::create(Function<void()> callback) {
    auto ret = new CustomColorLayer(std::move(callback));

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool CustomColorLayer::init() {
    auto size = CCSize{420, 180};

    this->setAnchorPoint({0.5f, 0.5f});
    this->setContentSize(size);

    auto bg = NineSlice::create("square02_001.png");
    bg->setPosition(size / 2.f);
    bg->setContentSize(size);
    bg->setOpacity(45);
    
    this->addChild(bg);

    auto lbl = Label::create("Custom Color", "goldFont.fnt");
    lbl->setScale(0.6f);
    lbl->setPosition({size.width / 2.f, size.height - 12.f});
    
    this->addChild(lbl);

    auto cellContainer = CCNode::create();  
    cellContainer->setPosition({142.4f, 81});
    cellContainer->setAnchorPoint({0.5f, 0.5f});
    cellContainer->setLayout(
        SimpleAxisLayout::create(Axis::Column)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(5.f)
    );

    this->addChild(cellContainer);

    const auto createCell = [cellContainer](ZStringView title) -> CCNode* {
        auto size = CCSize{266, 45.33333f};

        auto cell = NineSlice::create("GJ_square06.png");
        cell->setColor({99, 99, 99});
        cell->setOpacity(128);
        cell->setContentSize(size);

        cellContainer->addChild(cell);

        auto lbl = Label::create(title.c_str(), "bigFont.fnt");
        lbl->setScale(0.3f);
        lbl->setOpacity(170);
        lbl->setPosition({size.width / 2.f, size.height - 9.3f});

        cell->addChild(lbl);

        auto line = CCSprite::createWithSpriteFrameName("floorLine_001.png");
        line->setOpacity(50);
        line->setPosition({size.width / 2.f, size.height - 16.5f});
        line->setScaleX(0.575f);
        line->setScaleY(0.5f);

        cell->addChild(line);
        
        return cell;
    };

    auto cell = createCell("Gamemode");

    lbl = Label::create("All", "bigFont.fnt");
    lbl->setScale(0.39f);
    lbl->setOpacity(220);
    lbl->setAnchorPoint({0, 0.5f});
    lbl->setPosition({13.f, 18.f});

    cell->addChild(lbl);
    
    m_gamemodeSelector = GamemodeSelector::create(
        [this, lbl](Gamemode gamemode) {
            switch (gamemode) {
                default:
                case Gamemode::Any: lbl->setString("All"); break;
                case Gamemode::Cube: lbl->setString("Cube"); break;
                case Gamemode::Ship: lbl->setString("Ship"); break;
                case Gamemode::Ball: lbl->setString("Ball"); break;
                case Gamemode::Ufo: lbl->setString("UFO"); break;
                case Gamemode::Wave: lbl->setString("Wave"); break;
                case Gamemode::Robot: lbl->setString("Robot"); break;
                case Gamemode::Spider: lbl->setString("Spider"); break;
                case Gamemode::Swing: lbl->setString("Swing"); break;
            }

            this->updateColors();
        },
        [this] {
            m_gamemodeSelector->setDefaultsEnabled(false);

            if (m_gamemodeSelector->getSelectedGamemode() == Gamemode::Any) {
                g_colors[m_showingP1 || g_linked] = {};
            } else {
                g_colors[m_showingP1 || g_linked][m_gamemodeSelector->getSelectedGamemode()] = std::nullopt;
            }

            this->updateColors();

            m_callback();
        }
    );
    m_gamemodeSelector->setScale(0.89f);
    m_gamemodeSelector->setPosition({cell->getContentWidth() - 13.f, 17.f});

    cell->addChild(m_gamemodeSelector);

    cell = createCell("Colors");

    lbl = Label::create("Main Color", "bigFont.fnt");
    lbl->setScale(0.39f);
    lbl->setOpacity(220);
    lbl->setAnchorPoint({0, 0.5f});
    lbl->setPosition({13.f, 18.f});

    cell->addChild(lbl);
    
    m_colorSelector = ColorSelector::create([this, lbl](PlayerColor color) {
        switch (color) {
            default:
            case PlayerColor::Main: lbl->setString("Main Color"); break;
            case PlayerColor::Secondary: lbl->setString("Secondary Color"); break;
            case PlayerColor::Glow: lbl->setString("Glow Color"); break;
        }

        m_colorPicker->setColor(m_colorSelector->getColor());
        
    });
    m_colorSelector->setScale(0.89f);
    m_colorSelector->setPosition({cell->getContentWidth() - 13.f, 17.f});
    
    cell->addChild(m_colorSelector);
    
    cell = createCell("Options");

    auto container = CCNode::create();
    container->setPosition({cell->getContentWidth() / 2.f, 17.f});
    container->setAnchorPoint({0.5f, 0.5f});
    container->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
    );

    cell->addChild(container);

    const auto addOption = [container](ZStringView offSpr, ZStringView onSpr, ZStringView name, bool last = false) -> OptionToggle* {
        auto toggle = OptionToggle::create(offSpr, onSpr, name);
        
        container->addChild(toggle);

        if (last) {
            return toggle;
        }

        container->addChild(AxisGap::create(10.f));

        auto line = CCSprite::createWithSpriteFrameName("vertical-line.png"_spr);
        line->setOpacity(70);
        line->setScaleX(0.09f);
        line->setScaleY(0.51f);
        
        container->addChild(line);

        container->addChild(AxisGap::create(10.f));

        return toggle;
    };

    auto linkToggle = addOption("unlinked.png"_spr, "linked.png"_spr, "Link to P1");
    auto showP1Toggle = addOption("show-p1-off.png"_spr, "show-p1-on.png"_spr, "Show P1");
    auto showP2Toggle = addOption("show-p2-off.png"_spr, "show-p2-on.png"_spr, "Show P2", true);

    showP1Toggle->setToggleCallback([this, showP2Toggle](Toggler* self, bool toggled) {
        if (!toggled) {
            self->setToggled(true, false);
            return;
        }

        showP2Toggle->setToggled(false, false);

        m_showingP1 = true;

        this->updateColors();

        m_callback();
    });

    showP2Toggle->setToggleCallback([this, showP1Toggle](Toggler* self, bool toggled) {
        if (!toggled) {
            self->setToggled(true, false);
            return;
        }

        showP1Toggle->setToggled(false, false);

        m_showingP1 = false;

        this->updateColors();

        m_callback();
    });
    
    linkToggle->setToggleCallback([this, showP1Toggle, showP2Toggle](Toggler*, bool toggled) {
        showP1Toggle->setEnabled(!toggled);
        showP2Toggle->setEnabled(!toggled);

        if (toggled) {
            showP1Toggle->setToggled(false, false);
            showP2Toggle->setToggled(false, false);
        } else {
            showP1Toggle->setToggled(m_showingP1, false);
            showP2Toggle->setToggled(!m_showingP1, false);
        }

        g_linked = toggled;
       
        this->updateColors();

        m_callback();
    });
    
    container->updateLayout();
    
    cellContainer->updateLayout();

    bg = NineSlice::create("GJ_square06.png");
    bg->setColor({99, 99, 99});
    bg->setPosition({347, 81});
    bg->setContentSize({129, 146});
    bg->setOpacity(128);

    this->addChild(bg);

    m_colorPicker = ColorPicker::create([this](const ccColor3B& color) {
        m_colorSelector->setColor(color);
        g_colors[m_showingP1 || g_linked][m_gamemodeSelector->getSelectedGamemode()] = m_colorSelector->getColorSet();
        m_gamemodeSelector->setDefaultsEnabled(true);
        m_callback();
    });
    m_colorPicker->setPosition({347, 82});
    
    this->addChild(m_colorPicker);

    linkToggle->setToggled(g_linked, true);
    
    if (!g_linked) {
        showP1Toggle->setToggled(true, false);
    }

    this->updateGlow();
    this->updateColors();

    return true;
}

void CustomColorLayer::setSelectedColor(PlayerColor color) {
    m_colorSelector->setSelectedColor(color);
}

void CustomColorLayer::updateColors() {
    auto gamemode = m_gamemodeSelector->getSelectedGamemode();

    m_colorSelector->setColor(PlayerColor::Main, getColor(gamemode, m_showingP1 || g_linked, PlayerColor::Main));
    m_colorSelector->setColor(PlayerColor::Secondary, getColor(gamemode, m_showingP1 || g_linked, PlayerColor::Secondary));
    m_colorSelector->setColor(PlayerColor::Glow, getColor(gamemode, m_showingP1 || g_linked, PlayerColor::Glow));
    m_colorPicker->setColor(m_colorSelector->getColor());

    if (gamemode != Gamemode::Any) {
        m_gamemodeSelector->setDefaultsEnabled(
            g_colors[m_showingP1 || g_linked][gamemode].has_value()
        );
    } else {
        for (const auto& optional : g_colors[m_showingP1 || g_linked]) {
            if (optional.has_value()) {
                m_gamemodeSelector->setDefaultsEnabled(true);
                break;
            }
        }
    }
}

void CustomColorLayer::updateGlow() {
    m_colorSelector->setGlowEnabled(GameManager::get()->getPlayerGlow());
}

bool CustomColorLayer::isP1Selected() {
    return m_showingP1 || g_linked;
}