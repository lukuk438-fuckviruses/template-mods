#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "SettingsPopup.hpp"

using namespace geode::prelude;

// Adds a button to the pause menu that opens the mod's menu.
class $modify(BotPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto spr = ButtonSprite::create("Spin/Bot", 70, true, "goldFont.fnt", "GJ_button_01.png", 30.f, 0.6f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(BotPauseLayer::onSpinBotMenu));
        btn->setID("ship-spin-bot-button"_spr);

        CCNode* menu = this->getChildByID("right-button-menu");
        if (menu) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            auto winSize = CCDirector::get()->getWinSize();
            auto fallback = CCMenu::create();
            fallback->setPosition({winSize.width - 50.f, 30.f});
            fallback->addChild(btn);
            btn->setPosition({0.f, 0.f});
            this->addChild(fallback);
        }
    }

    void onSpinBotMenu(CCObject*) {
        SettingsPopup::create()->show();
    }
};
