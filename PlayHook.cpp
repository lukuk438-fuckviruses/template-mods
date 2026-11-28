#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cmath>
#include <vector>
#include "Shared.hpp"

using namespace geode::prelude;

struct HBox {
    float x0, y0, x1, y1;
};

// A group of hazards (spikes) close together = one obstacle to jump over
struct Cluster {
    float x0, y0, x1, y1;
};

static float speedUnitsPerSec(float playerSpeed) {
    // GD speed portals (approx. units/second): 0.5x,1x,2x,3x,4x
    static const float keys[] = {0.7f, 0.9f, 1.1f, 1.3f, 1.6f};
    static const float vals[] = {251.16f, 311.58f, 387.42f, 468.0f, 576.0f};
    int best = 1;
    float bd = 1e9f;
    for (int i = 0; i < 5; i++) {
        float d = std::fabs(keys[i] - playerSpeed);
        if (d < bd) { bd = d; best = i; }
    }
    return vals[best];
}

class $modify(BotPlayLayer, PlayLayer) {
    struct Fields {
        float spin = 0.f;
        CCDrawNode* draw = nullptr;
        CCLabelBMFont* label = nullptr;
        bool cached = false;
        float maxWidth = 0.f;
        std::vector<HBox> solids;   // sorted by x0
        std::vector<HBox> hazards;  // sorted by x0
        std::vector<Cluster> clusters; // sorted by x0
    };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto f = m_fields.self();
        f->draw = CCDrawNode::create();
        m_objectLayer->addChild(f->draw, 9999);

        f->label = CCLabelBMFont::create("JUMP!", "bigFont.fnt");
        f->label->setScale(0.45f);
        f->label->setVisible(false);
        m_objectLayer->addChild(f->label, 10000);
    }

    void buildCache() {
        auto f = m_fields.self();
        f->cached = true;
        f->solids.clear();
        f->hazards.clear();
        f->clusters.clear();
        f->maxWidth = 0.f;

        for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
            if (!obj) continue;
            auto type = obj->m_objectType;
            if (type != GameObjectType::Hazard && type != GameObjectType::Solid) continue;

            CCRect r = obj->getObjectRect();
            HBox b{r.getMinX(), r.getMinY(), r.getMaxX(), r.getMaxY()};
            f->maxWidth = std::max(f->maxWidth, b.x1 - b.x0);

            if (type == GameObjectType::Hazard) f->hazards.push_back(b);
            else f->solids.push_back(b);
        }

        auto cmp = [](HBox const& a, HBox const& b) { return a.x0 < b.x0; };
        std::sort(f->solids.begin(), f->solids.end(), cmp);
        std::sort(f->hazards.begin(), f->hazards.end(), cmp);

        // merge nearby hazards into clusters
        for (auto const& h : f->hazards) {
            if (!f->clusters.empty()) {
                auto& c = f->clusters.back();
                if (h.x0 - c.x1 <= 30.f && std::fabs(h.y0 - c.y0) <= 45.f) {
                    c.x1 = std::max(c.x1, h.x1);
                    c.y1 = std::max(c.y1, h.y1);
                    c.y0 = std::min(c.y0, h.y0);
                    continue;
                }
            }
            f->clusters.push_back({h.x0, h.y0, h.x1, h.y1});
        }
    }

    static bool isCube(PlayerObject* p) {
        return !(p->m_isShip || p->m_isBird || p->m_isBall || p->m_isDart ||
                 p->m_isRobot || p->m_isSpider || p->m_isSwing);
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto f = m_fields.self();
        auto mod = Mod::get();

        // ---------- ship spin (persistent setting) ----------
        if (mod->getSettingValue<bool>("ship-rotate")) {
            float speed = static_cast<float>(mod->getSettingValue<double>("rotate-speed"));
            f->spin = std::fmod(f->spin + dt * 360.f * speed, 360.f);

            for (auto p : {m_player1, m_player2}) {
                if (p && p->m_isShip && !p->m_isDead) {
                    p->setRotation(p->m_isUpsideDown ? -f->spin : f->spin);
                }
            }
        }

        // ---------- hitbox bot ----------
        if (f->draw) f->draw->clear();
        if (f->label) f->label->setVisible(false);
        if (!sb::botOn() || !f->draw || !m_player1) return;

        if (!f->cached) this->buildCache();

        float px = m_player1->getPositionX();
        float py = m_player1->getPositionY();
        float range = static_cast<float>(mod->getSettingValue<double>("bot-range"));

        // draw solids (blue) and hazards (red) in range
        auto drawList = [&](std::vector<HBox> const& list, ccColor4F fill, ccColor4F border) {
            float lo = px - 120.f - f->maxWidth;
            auto it = std::lower_bound(list.begin(), list.end(), lo,
                [](HBox const& b, float v) { return b.x0 < v; });
            for (; it != list.end() && it->x0 <= px + range; ++it) {
                if (it->x1 < px - 120.f) continue;
                f->draw->drawRect({it->x0, it->y0}, {it->x1, it->y1}, fill, 1.f, border);
            }
        };
        drawList(f->solids, {0.2f, 0.4f, 1.f, 0.15f}, {0.3f, 0.5f, 1.f, 1.f});
        drawList(f->hazards, {1.f, 0.1f, 0.1f, 0.25f}, {1.f, 0.2f, 0.2f, 1.f});

        // player hitbox (yellow)
        CCRect pr = m_player1->getObjectRect();
        f->draw->drawRect({pr.getMinX(), pr.getMinY()}, {pr.getMaxX(), pr.getMaxY()},
                          {1.f, 1.f, 0.f, 0.15f}, 1.f, {1.f, 1.f, 0.f, 1.f});

        // jump hint (cube only)
        if (!isCube(m_player1)) return;

        float airtime = static_cast<float>(mod->getSettingValue<double>("bot-airtime"));
        float D = speedUnitsPerSec(m_player1->m_playerSpeed) * airtime; // horizontal jump distance
        const float arcHeight = 64.f;

        for (auto const& c : f->clusters) {
            if (c.x0 > px + range) break;
            if (c.x1 < px) continue;
            // must be roughly on the player's height
            if (c.y0 > py + 70.f || c.y1 < py - 70.f) continue;

            float center = (c.x0 + c.x1) * 0.5f;
            float width = c.x1 - c.x0;
            float takeoff = center - D * 0.5f;
            if (takeoff < px - 15.f) continue; // already passed the takeoff point

            bool tooWide = width > D * 0.9f;
            ccColor4F col = tooWide ? ccColor4F{1.f, 0.6f, 0.f, 1.f} : ccColor4F{0.f, 1.f, 0.4f, 1.f};

            // takeoff line
            f->draw->drawSegment({takeoff, py - 40.f}, {takeoff, py + 40.f}, 1.5f, col);

            if (!tooWide) {
                // predicted jump arc
                const int N = 16;
                CCPoint prev{takeoff, py};
                for (int i = 1; i <= N; i++) {
                    float t = static_cast<float>(i) / N;
                    CCPoint cur{takeoff + D * t, py + arcHeight * 4.f * t * (1.f - t)};
                    f->draw->drawSegment(prev, cur, 0.8f, {0.f, 1.f, 0.4f, 0.7f});
                    prev = cur;
                }
            }

            f->label->setString(tooWide ? "TOO WIDE" : "JUMP!");
            f->label->setColor(tooWide ? ccColor3B{255, 160, 0} : ccColor3B{0, 255, 100});
            f->label->setPosition({takeoff, py + 70.f});
            f->label->setVisible(true);
            break; // only show the next obstacle
        }
    }
};
