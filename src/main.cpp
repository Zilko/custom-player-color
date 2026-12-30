#include "Includes.hpp"
#include "CustomColorLayer.hpp"

#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CharacterColorPage.hpp>
#include <Geode/modify/SimplePlayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/GJLevelScoreCell.hpp>
#include <Geode/modify/CommentCell.hpp>

#include <Geode/ui/Toggler.hpp>

static auto s_dummyColor = ccColor3B{ 0, 0, 0 };

$on_mod(Loaded) {
    loadColors();
};

class $modify(ProSimplePlayer, SimplePlayer) {

	struct Fields {
		IconType iconType = IconType::Cube;
	};

    Gamemode getGamemode() {
        switch (m_fields->iconType) {
            default: return Gamemode::Any;
            case IconType::Cube: return Gamemode::Cube;
            case IconType::Jetpack:
            case IconType::Ship: return Gamemode::Ship;
            case IconType::Ball: return Gamemode::Ball;
            case IconType::Ufo: return Gamemode::Ufo;
            case IconType::Wave: return Gamemode::Wave;
            case IconType::Robot: return Gamemode::Robot;
            case IconType::Spider: return Gamemode::Spider;
            case IconType::Swing: return Gamemode::Swing;
        }
    }

    void setCustomColors(bool p1) {
        auto glowEnabled = GameManager::get()->getPlayerGlow();
        auto gamemode = this->getGamemode();

        this->setColors(
            ::getColor(gamemode, p1, PlayerColor::Main),    
            ::getColor(gamemode, p1, PlayerColor::Secondary)    
        );

        if (glowEnabled) {
            this->setGlowOutline(
                ::getColor(gamemode, p1, PlayerColor::Glow)
            );
        }
    }

    $override
	void updatePlayerFrame(int p0, IconType type) {
        SimplePlayer::updatePlayerFrame(p0, type);
        m_fields->iconType = type;
    }

};

class $modify(CharacterColorPage) {

    struct Fields {
        CustomColorLayer* miLayer = nullptr;
        Toggler* miToggle = nullptr;
        CCMenuItemToggler* fineOutlineToggle = nullptr;

        bool didInit = false;

        ~Fields() {
            saveColors();
        }
    };
    
    static void onModify(auto& self) {
        (void)self.setHookPriorityAfterPost("CharacterColorPage::init", "mat.finest_outline");
    }

    void toggleMenu(bool on) {
        auto menu = m_mainLayer->getChildByID("buttons-menu");

        if (!menu) {
            return;
        }

        auto f = m_fields.self();

        f->miLayer->setVisible(on);

        for (auto child : menu->getChildrenExt()) {
            if (numFromString<int>(child->getID()).isOk()) {
                child->setVisible(!on);
            }
        }

        if (auto cursor = m_mainLayer->getChildByID("cursor-col1")) {
            cursor->setVisible(!on);
        }

        if (auto cursor = m_mainLayer->getChildByID("cursor-col2")) {
            cursor->setVisible(!on);
        }

        if (auto cursor = m_mainLayer->getChildByID("cursor-glow")) {
            cursor->setVisible(!on);
        }

        if (auto cursor = m_mainLayer->getChildByID("mat.finest_outline/cursor-line")) {
            cursor->setVisible(!on);
        }
    }

    void doInit() {
        if (this->getID() == "rooot.custom-gamemode-colors/gamemode-colors-page") {
            return;
        }

        auto winSize = CCDirector::get()->getWinSize();
        auto f = m_fields.self();

        f->didInit = true;

        this->updateIconColors();

        auto p2Label = Label::create("P2", "bigFont.fnt");
        p2Label->setOpacity(120);
        p2Label->setScale(0.25f);
        p2Label->setPosition(winSize / 2.f + CCPoint{200.5f, 112.f});
        p2Label->setVisible(false);

        m_mainLayer->addChild(p2Label);
        
        auto layer = CustomColorLayer::create([this, p2Label] {
            this->updateIconColors();

            auto f = m_fields.self();
            
            p2Label->setVisible(f->miLayer ? !f->miLayer->isP1Selected() : false);
        });
        layer->setVisible(false);
        layer->setID("layer"_spr);
        layer->setPosition(winSize / 2.f + CCPoint{0, -44});
        
        m_mainLayer->addChild(layer);

        f->miLayer = layer;

        auto toggle = Toggler::create(
            ButtonSprite::create("Custom", 40, false, "bigFont.fnt", "GJ_button_04.png", 20.f, 0.4f),
            ButtonSprite::create("Custom", 40, false, "bigFont.fnt", "GJ_button_01.png", 20.f, 0.4f),
            [this, f](Toggler* self, bool toggled) {
                if (!toggled) {
                    self->setToggled(true, false);
                    return;
                } else {
                    this->toggleMenu(true);
                }

                if (auto toggle = f->fineOutlineToggle) {
                    toggle->toggle(false);
                }

                this->CharacterColorPage::onMode(self);
            }
        );
        toggle->setTag(55);
        toggle->setID("toggle"_spr);
        toggle->setScale(0.85f);
        toggle->setContentSize(toggle->getContentSize());

        f->miToggle = toggle;

        if (auto menu = m_mainLayer->getChildByID("mat.finest_outline/color-tabs-menu")) {
            auto gap = CCNode::create();
            gap->setID("gap1"_spr);
            gap->setContentWidth(7.f);
            
            menu->addChild(gap);
            menu->addChild(toggle);
            
            auto fineOutlineToggle = static_cast<CCMenuItemToggler*>(menu->getChildByID("mat.finest_outline/outline-button"));

            f->fineOutlineToggle = fineOutlineToggle;

            gap = CCNode::create();
            gap->setID("gap2"_spr);
            gap->setContentWidth(3.5f);

            menu->insertBefore(gap, fineOutlineToggle);
            
            menu->updateLayout();

            return;
        }
        
        auto menu = m_mainLayer->getChildByID("buttons-menu");

        if (!menu) {
            return;
        }
        
        auto btn1 = menu->getChildByID("col1-button");
        auto btn2 = menu->getChildByID("col2-button");  
        auto btn3 = menu->getChildByID("glow-button");

        if (!btn1 || !btn2 || !btn3) {
            return;
        }

        toggle->setPosition({btn3->getPositionX() + btn3->getScaledContentWidth() / 2.f - toggle->getScaledContentWidth() / 2.f, btn3->getPositionY()});

        menu->addChild(toggle);

        auto gap = 4.f;
        
        btn1->setPositionX(btn1->getPositionX() - toggle->getScaledContentWidth() - gap);
        btn2->setPositionX(btn2->getPositionX() - toggle->getScaledContentWidth() - gap);
        btn3->setPositionX(btn3->getPositionX() - toggle->getScaledContentWidth() - gap);
    }

    $override
    void updateIconColors() {
        CharacterColorPage::updateIconColors();
        
        auto f = m_fields.self();

        if (!f->didInit) {
            return;
        }
        
        auto p1 = f->miLayer ? f->miLayer->isP1Selected() : true;
        
        for (auto simplePlayer : CCArrayExt<SimplePlayer*>(m_playerObjects)) {
            static_cast<ProSimplePlayer*>(simplePlayer)->setCustomColors(p1);
        }
    }

    $override
    void toggleGlow(CCObject* sender) {
        CharacterColorPage::toggleGlow(sender);

        if (auto miLayer = m_fields->miLayer) {
            miLayer->updateGlow();
        }
    }

    $override
    void onPlayerColor(CCObject* sender) {
        CharacterColorPage::onPlayerColor(sender);

        if (auto miLayer = m_fields->miLayer) {
            miLayer->updateColors();
            miLayer->updateGlow();
        }
    }

    $override
    void onMode(CCObject* sender) {
        CharacterColorPage::onMode(sender);

        auto f = m_fields.self();
        
        if (f->miToggle && sender->getTag() != 55) {
            f->miToggle->setToggled(false, false);
            this->toggleMenu(false);
        }
    }
    
    $override
    bool init() {
        if (!CharacterColorPage::init()) {
            return false;
        }

        if (Loader::get()->isModLoaded("rooot.custom-gamemode-colors")) {
            queueInMainThread([this, ref = WeakRef(this)] {
                if (ref.lock()) {
                    this->doInit();
                }
            });
        } else {
            this->doInit();
        }
        
        return true;
    }
    
};

class $modify(PlayerObject) {

    Gamemode getCurrentGamemode() {
        if (m_isShip) return Gamemode::Ship;
        if (m_isBall) return Gamemode::Ball;
        if (m_isBird) return Gamemode::Ufo;
        if (m_isDart) return Gamemode::Wave;
        if (m_isRobot) return Gamemode::Robot;
        if (m_isSpider) return Gamemode::Spider;
        if (m_isSwing) return Gamemode::Swing;
        return Gamemode::Cube;
    }

    void updateFakeCube() {
        auto gamemode = this->getCurrentGamemode();

        if (gamemode != Gamemode::Ufo && gamemode != Gamemode::Ship) {
            return;
        }

        auto p1 = this->isPlayer1();

        m_iconSprite->setColor(::getColor(Gamemode::Cube, p1, PlayerColor::Main));
        m_iconSpriteSecondary->setColor(::getColor(Gamemode::Cube, p1, PlayerColor::Secondary));
        m_iconGlow->setColor(::getColor(Gamemode::Cube, p1, PlayerColor::Glow));
    }

    void updateGamemode() {
        if (!this->isVanillaPlayer()) {
            return;
        }

        this->PlayerObject::setColor(s_dummyColor);
        this->PlayerObject::setSecondColor(s_dummyColor);
        this->PlayerObject::updateGlowColor();
        this->updateFakeCube();
    }

    $override
    void setColor(const ccColor3B& color) {
        if (!this->isVanillaPlayer()) {
            PlayerObject::setColor(color);
            return;
        }

        PlayerObject::setColor(
            ::getColor(
                this->getCurrentGamemode(),
                this->isPlayer1(),
                PlayerColor::Main
            )
        );
        
        this->updateFakeCube();
    }

    $override
    void setSecondColor(const ccColor3B& color) {
        if (!this->isVanillaPlayer()) {
            PlayerObject::setSecondColor(color);
            return;
        }

        PlayerObject::setSecondColor(
            ::getColor(
                this->getCurrentGamemode(),
                this->isPlayer1(),
                PlayerColor::Secondary
            )
        );
        
        this->updateFakeCube();
    }

    $override
    void updateGlowColor() {
        if (!this->isVanillaPlayer()) {
            PlayerObject::updateGlowColor();
            return;
        }

        if (m_hasCustomGlowColor) {
            m_glowColor = ::getColor(
                this->getCurrentGamemode(),
                this->isPlayer1(),
                PlayerColor::Glow
            );
        }

        PlayerObject::updateGlowColor();

        this->updateFakeCube();
    }

    $override
    void toggleFlyMode(bool p0, bool p1) {
        PlayerObject::toggleFlyMode(p0, p1);
        this->updateGamemode();
    }

    $override
    void toggleBirdMode(bool p0, bool p1) {
        PlayerObject::toggleBirdMode(p0, p1);
        this->updateGamemode();
    }

    $override
    void toggleRollMode(bool p0, bool p1) {
        PlayerObject::toggleRollMode(p0, p1);
        this->updateGamemode();
    }

    $override
    void toggleDartMode(bool p0, bool p1) {
        PlayerObject::toggleDartMode(p0, p1);
        this->updateGamemode();
    }

    $override
    void toggleSwingMode(bool p0, bool p1) {
        PlayerObject::toggleSwingMode(p0, p1);
        this->updateGamemode();
    }

    $override
    void toggleSpiderMode(bool p0, bool p1) {
        PlayerObject::toggleSpiderMode(p0, p1);
        this->updateGamemode();
    }

    $override
    void toggleRobotMode(bool p0, bool p1) {
        PlayerObject::toggleRobotMode(p0, p1);
        this->updateGamemode();
    }

};

class $modify(GJGarageLayer) {

    static void onModify(auto& self) {
        (void)self.setHookPriorityAfterPost("GJGarageLayer::init", "rooot.custom-gamemode-colors");
        (void)self.setHookPriorityAfterPost("GJGarageLayer::playerColorChanged", "rooot.custom-gamemode-colors");
        (void)self.setHookPriorityAfterPost("GJGarageLayer::onSelect", "rooot.custom-gamemode-colors");
    }

    $override
    void playerColorChanged() {
        GJGarageLayer::playerColorChanged();
        
        if (m_playerObject) {
            static_cast<ProSimplePlayer*>(m_playerObject)->setCustomColors(true);
        }
    }

    $override
    void onSelect(CCObject* p0) {
        GJGarageLayer::onSelect(p0);
        
        if (m_playerObject) {
            static_cast<ProSimplePlayer*>(m_playerObject)->setCustomColors(true);
        }
    }

    $override
    bool init() {
        if (!GJGarageLayer::init()) {
            return false;
        }
        
        if (m_playerObject) {
            static_cast<ProSimplePlayer*>(m_playerObject)->setCustomColors(true);
        }

        return true;
    }

};

class $modify(ProfilePage) {

    static void onModify(auto& self) {
        (void)self.setHookPriorityAfterPost("ProfilePage::loadPageFromUserInfo", "rooot.custom-gamemode-colors");
    }
    
    void loadPageFromUserInfo(GJUserScore* p0) {
        ProfilePage::loadPageFromUserInfo(p0);

        if (!p0 || !p0->isCurrentUser()) {
            return;
        }

        auto menu = m_mainLayer->getChildByID("player-menu");

        if (!menu) {
            return;
        }

        for (auto node : menu->getChildrenExt()) {
            auto child = node->getChildByIndex(0);

            if (!child) {
                continue;
            }

            if (auto simplePlayer = typeinfo_cast<SimplePlayer*>(child)) {
                static_cast<ProSimplePlayer*>(simplePlayer)->setCustomColors(true);
            }
        }
    }
    
};

class $modify(GJLevelScoreCell) {

    void loadFromScore(GJUserScore* p0) {
        GJLevelScoreCell::loadFromScore(p0);

        if (!p0 || !p0->isCurrentUser()) {
            return;
        }

        if (auto simplePlayer = static_cast<SimplePlayer*>(m_mainLayer->getChildByID("player-icon"))) {
            static_cast<ProSimplePlayer*>(simplePlayer)->setCustomColors(true);
        }
    }

};

class $modify(CommentCell) {

    void loadFromComment(GJComment* p0) {
        CommentCell::loadFromComment(p0);

        if (!p0 || !p0->m_userScore || !p0->m_userScore->isCurrentUser()) {
            return;
        }

        if (auto simplePlayer = static_cast<SimplePlayer*>(m_mainLayer->querySelector(" > main-menu > user-menu > player-icon"))) {
            static_cast<ProSimplePlayer*>(simplePlayer)->setCustomColors(true);
        }
    }
    
};