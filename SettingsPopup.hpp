#pragma once
#include <Geode/Geode.hpp>
#include <cstdio>
#include "Shared.hpp"

using namespace geode::prelude;

// In-game menu (opened from the pause screen)
class SettingsPopup : public geode::Popup<> {
protected:
    CCLabelBMFont* m_speedLabel = nullptr;

    bool setup() override {
        this->setTitle("Ship Spin & Hitbox Bot");

        float w = m_size.width;
        float h = m_size.height;

        // --- Ship rotation toggle ---
        auto rotLabel = CCLabelBMFont::create("Spin ship when flying", "bigFont.fnt");
        rotLabel->setScale(0.5f);
        rotLabel->setAnchorPoint({0.f, 0.5f});
        rotLabel->setPosition({22.f, h - 70.f});
        m_mainLayer->addChild(rotLabel);

        auto rotToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SettingsPopup::onRotToggle), 0.8f
        );
        rotToggle->toggle(Mod::get()->getSettingValue<bool>("ship-rotate"));
        rotToggle->setPosition({w - 35.f, h - 70.f});
        m_buttonMenu->addChild(rotToggle);

        // --- Spin speed ---
        auto spdTitle = CCLabelBMFont::create("Spin speed", "bigFont.fnt");
        spdTitle->setScale(0.5f);
        spdTitle->setAnchorPoint({0.f, 0.5f});
        spdTitle->setPosition({22.f, h - 110.f});
        m_mainLayer->addChild(spdTitle);

        m_speedLabel = CCLabelBMFont::create("", "goldFont.fnt");
        m_speedLabel->setScale(0.6f);
        m_speedLabel->setPosition({w - 85.f, h - 110.f});
        m_mainLayer->addChild(m_speedLabel);

        auto minus = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("-", 20, true, "bigFont.fnt", "GJ_button_01.png", 25.f, 0.7f),
            this, menu_selector(SettingsPopup::onSpeedDown)
        );
        minus->setPosition({w - 125.f, h - 110.f});
        m_buttonMenu->addChild(minus);

        auto plus = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("+", 20, true, "bigFont.fnt", "GJ_button_01.png", 25.f, 0.7f),
            this, menu_selector(SettingsPopup::onSpeedUp)
        );
        plus->setPosition({w - 45.f, h - 110.f});
        m_buttonMenu->addChild(plus);

        // --- Hitbox bot toggle ---
        auto botLabel = CCLabelBMFont::create("Hitbox bot (key: M)", "bigFont.fnt");
        botLabel->setScale(0.5f);
        botLabel->setAnchorPoint({0.f, 0.5f});
        botLabel->setPosition({22.f, h - 150.f});
        m_mainLayer->addChild(botLabel);

        auto botToggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(SettingsPopup::onBotToggle), 0.8f
        );
        botToggle->toggle(sb::botOn());
        botToggle->setPosition({w - 35.f, h - 150.f});
        m_buttonMenu->addChild(botToggle);

        this->refreshSpeedLabel();
        return true;
    }

    void refreshSpeedLabel() {
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%.1fx", Mod::get()->getSettingValue<double>("rotate-speed"));
        m_speedLabel->setString(buf);
    }

    void onRotToggle(CCObject* sender) {
        // callback fires before the toggler flips, so the new value is the opposite
        bool now = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
        Mod::get()->setSettingValue<bool>("ship-rotate", now);
    }

    void onBotToggle(CCObject* sender) {
        sb::botOn() = !static_cast<CCMenuItemToggler*>(sender)->isToggled();
    }

    void changeSpeed(double delta) {
        double v = Mod::get()->getSettingValue<double>("rotate-speed") + delta;
        if (v < 0.1) v = 0.1;
        if (v > 5.0) v = 5.0;
        Mod::get()->setSettingValue<double>("rotate-speed", v);
        this->refreshSpeedLabel();
    }
    void onSpeedDown(CCObject*) { changeSpeed(-0.25); }
    void onSpeedUp(CCObject*) { changeSpeed(0.25); }

public:
    static SettingsPopup* create() {
        auto ret = new SettingsPopup();
        if (ret && ret->initAnchored(300.f, 190.f)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};
