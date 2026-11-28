#pragma once
#include <Geode/Geode.hpp>

namespace sb {
    // Hitbox bot on/off for this session (toggled with the M key)
    inline bool& botOn() {
        static bool v = false;
        return v;
    }

    inline void toggleBot() {
        botOn() = !botOn();
        geode::Notification::create(
            botOn() ? "Hitbox Bot: ON" : "Hitbox Bot: OFF",
            botOn() ? geode::NotificationIcon::Success : geode::NotificationIcon::Info,
            0.8f
        )->show();
    }
}
