#include "GamemodeSelector.hpp"

GamemodeSelector::GamemodeSelector(Function<void(Gamemode)> callback, Function<void()> onDefaults)
    : m_callback(std::move(callback)), m_onDefaults(std::move(onDefaults)) {}

GamemodeSelector* GamemodeSelector::create(Function<void(Gamemode)> callback, Function<void()>  onDefaults) {
    auto ret = new GamemodeSelector(std::move(callback), std::move(onDefaults));

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool GamemodeSelector::init() {
    this->setAnchorPoint({1, 0.5f});
    this->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setGap(2.5f)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
    );

    m_defaultsButton = Button::createWithSpriteFrameName("defaults.png"_spr, [this](Button*) {
        std::string_view message;
        std::string_view name;
        
        switch (this->getSelectedGamemode()) {
            default:
            case Gamemode::Any: name = "All Gamemodes"; break;
            case Gamemode::Cube: name = "Cube"; break;
            case Gamemode::Ship: name = "Ship"; break;
            case Gamemode::Ball: name = "Ball"; break;
            case Gamemode::Ufo: name = "Ufo"; break;
            case Gamemode::Wave: name = "Wave"; break;
            case Gamemode::Robot: name = "Robot"; break;
            case Gamemode::Spider: name = "Spider"; break;
            case Gamemode::Swing: name = "Swing"; break;
        }

        createQuickPopup(
            "Warning",
            fmt::format("Are you sure you want to reset defaults for <cl>{}</c>?", name),
            "Cancel", "Yes",
            [this](auto, bool btn2) {
                if (btn2) {
                    m_onDefaults();
                }
            }
        );
    });
    m_defaultsButton->setScaleMultiplier(1.12f);
    m_defaultsButton->setScale(0.275f);
    
    this->addChild(m_defaultsButton);

    this->addChild(AxisGap::create(6.1f));
    
    const auto addToggle = [this](std::string_view name, std::string_view suffix, Gamemode gamemode) {
        auto toggle = Toggler::create(
            CCSprite::createWithSpriteFrameName(fmt::format("{}_off{}.png", name, suffix).c_str()),
            CCSprite::createWithSpriteFrameName(fmt::format("{}_on{}.png", name, suffix).c_str()),
            [this](Toggler* self, bool toggled) {
                if (!toggled) {
                    self->setToggled(true, false);
                    return;
                }

                auto gamemode = static_cast<Gamemode>(self->getTag());

                m_selectedGamemode = gamemode;

                m_callback(gamemode);

                for (auto toggle : m_toggles) {
                    if (toggle != self) {
                        toggle->setToggled(false, false);
                    }
                }
            }
        );
        toggle->setScale(0.5);
        toggle->setScaleMultiplier(1.12f);
        toggle->setTag(gamemode);

        this->addChild(toggle);

        m_toggles[toggle->getTag()] = toggle;
    };

    addToggle("any"_spr, "", Gamemode::Any);
    addToggle("gj_iconBtn", "_001", Gamemode::Cube);
    addToggle("gj_shipBtn", "_001", Gamemode::Ship);
    addToggle("gj_ballBtn", "_001", Gamemode::Ball);
    addToggle("gj_birdBtn", "_001", Gamemode::Ufo);
    addToggle("gj_dartBtn", "_001", Gamemode::Wave);
    addToggle("gj_robotBtn", "_001", Gamemode::Robot);
    addToggle("gj_spiderBtn", "_001", Gamemode::Spider);
    addToggle("gj_swingBtn", "_001", Gamemode::Swing);

    this->updateLayout();

    m_toggles.front()->setToggled(true, false);

    this->setDefaultsEnabled(false);
    
    return true;
}

Gamemode GamemodeSelector::getSelectedGamemode() {
    return m_selectedGamemode;
}

void GamemodeSelector::setDefaultsEnabled(bool enabled) {
    m_defaultsButton->setVisible(enabled);
}