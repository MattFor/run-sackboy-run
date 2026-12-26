// Stands between Android's touches and the game, which looks at them once per frame. On its own the game keeps only the
// last step of a finger, loses a touch that ends before it looks, and takes only a step of 40 layout units for a dash:
// 250 mm per second on a 6.8 inch phone, and twice that where the screen reports a finger twice per frame.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace zb::game {

class Touches {
public:
    enum class Gesture { kNone, kWait, kDash };

    static constexpr float kDash = 16;       // dp to the side: a dash. A tap stays below 8, Android's own limit
    static constexpr int kWindow = 9;        // frames in which the finger must go that far
    static constexpr int kShortest = 3;      // frames that the game needs to see a touch, or it does not jump
    static constexpr float kPace = 1.5f;     // dp per frame: a finger this fast may become a dash, so the jump waits,
    static constexpr int kLongestWait = 7;   // but not beyond this frame of the touch

    float dp = 1;  // pixels

    // Android's side. A finger that is already down counts as moved: the game reports all fingers with each new one.
    void down(uint32_t id, float x, float y) {
        if (id >= fingers_.size()) return;
        Finger& f = fingers_[id];
        if (f.state == kHeld || f.state == kIgnored) return move(id, x, y);
        const int shown = f.state == kLifted ? f.frames : 0;
        f = {kHeld, shown, x, y, x, y};
        f.trail.fill({x, y});
    }
    void move(uint32_t id, float x, float y) {
        if (id >= fingers_.size() || fingers_[id].state != kHeld) return;
        Finger& f = fingers_[id];
        f.fresh |= x != f.x || y != f.y;
        f.x = x;
        f.y = y;
    }
    void up(uint32_t id) {
        if (id >= fingers_.size()) return;
        State& s = fingers_[id].state;
        s = s == kHeld ? kLifted : s == kIgnored ? kFree : s;
    }
    void up_all() {
        for (uint32_t id = 0; id < fingers_.size(); id++) up(id);
    }
    // The game has used these touches: they do nothing more until they are lifted.
    void ignore() {
        for (Finger& f : fingers_) f.state = f.state == kHeld ? kIgnored : f.state == kLifted ? kFree : f.state;
    }

    // Once per frame, before the game looks: one began, moved or ended for each finger.
    template <class Game>
    void frame(Game&& game) {
        for (uint32_t id = 0; id < fingers_.size(); id++) {
            Finger& f = fingers_[id];
            if (f.state != kHeld && f.state != kLifted) continue;
            const bool waits = f.waiting && f.frames < kLongestWait;
            if (f.state == kLifted && f.frames >= kShortest && !f.fresh && !waits) {
                f.state = kFree;
                game.ended(id, f.x, f.y);
                continue;
            }
            f.frames ? game.moved(id, f.x, f.y) : game.began(id, f.x, f.y);
            f.trail[static_cast<size_t>(f.frames++ % kWindow)] = {f.x, f.y};
            f.fresh = false;
        }
    }

    // What the fingers do now. side: 1 if a dash goes to the right, -1 to the left. first: this touch has not jumped yet.
    // busy: the game takes no dash now, so the way counts on for the rest of the window.
    Gesture swipe(float side, bool first, bool busy) {
        bool wait = false, rest = false, other = false;
        for (Finger& f : fingers_) {
            f.waiting = false;
            if (f.state != kHeld && f.state != kLifted) continue;
            const auto way = [&](float x, float y) { return (f.x - x) * side > std::abs(f.y - y) ? (f.x - x) * side : 0; };
            if (std::any_of(f.trail.begin(), f.trail.end(), [&](Point p) { return way(p.x, p.y) >= kDash * dp; })) {
                if (!busy) f.trail.fill({f.x, f.y});  // the next dash needs a new way
                f.dashed = true;
                return Gesture::kDash;
            }
            (f.dashed ? rest : other) = true;
            if (f.dashed) continue;
            f.waiting = first && f.state == kHeld && f.frames < kLongestWait &&
                        way(f.start_x, f.start_y) >= kPace * dp * static_cast<float>(f.frames - 1);
            wait |= f.waiting;
        }
        return wait || (rest && !other) ? Gesture::kWait : Gesture::kNone;  // a finger that dashed does not jump
    }

private:
    enum State { kFree, kHeld, kLifted, kIgnored };
    struct Point { float x, y; };
    struct Finger {
        State state = kFree;
        int frames = 0;  // that the game saw it
        float x = 0, y = 0, start_x = 0, start_y = 0;
        bool fresh = false, waiting = false, dashed = false;
        std::array<Point, kWindow> trail{};  // where it was in the last frames
    };
    std::array<Finger, 10> fingers_;
};

}  // namespace zb::game
