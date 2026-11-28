#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include "Shared.hpp"

using namespace geode::prelude;

// Press "M" while in a level to toggle the hitbox bot.
// NOTE: if your Geode/GD version has a different signature for this function,
// adjust the parameters to match the bindings.
class $modify(BotKeyDispatcher, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool isKeyRepeat) {
        if (down && !isKeyRepeat && key == KEY_M && PlayLayer::get()) {
            sb::toggleBot();
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, isKeyRepeat);
    }
};
