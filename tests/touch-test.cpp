// g++ -std=c++20 touch-test.cpp && ./a.out: plays swipes and taps against the rules of Player::Update.
#include "../android/runtime/src/game/touch.h"

#undef NDEBUG
#include <cassert>
#include <cstdio>

using zb::game::Touches;

struct Player {
    Touches touches;
    int active = 0, held = 0, jumps = 0, dashes = 0, busy = 0, first_jump = -1, now = 0;
    bool jumped = false;
    void frame() {
        struct Game {
            Player& p;
            void began(uint32_t, float, float) { p.active++; }
            void moved(uint32_t, float, float) {}
            void ended(uint32_t, float, float) { p.active--; }
        };
        touches.frame(Game{*this});
        now++;
        busy = std::max(busy - 1, 0);
        if (!active) { held = 0; jumped = false; return; }
        if (held++ < 2) return;
        switch (touches.swipe(1, !jumped, busy > 0)) {
            case Touches::Gesture::kWait: return;
            case Touches::Gesture::kDash: if (!busy) { dashes++; busy = 20; } return;  // on the ground nothing marks it
            case Touches::Gesture::kNone: if (!jumped) { jumps++; jumped = true; if (first_jump < 0) first_jump = now; }
        }
    }
};

constexpr float kMm = 160 / 25.4f;  // dp

// A swipe of mm (across, down) in ms, seen hz times per second; soft: starts and ends slowly. offset: ms from the touch to a frame.
// rest: ms that the finger stays on the glass at its end.
Player play(float across, float down, float ms, float hz, bool soft, float offset, int busy = 0, float rest = 0) {
    Player p;
    p.touches.dp = 3.5f;
    p.busy = busy;
    const auto at = [&](float t) {
        const float s = std::min(t / ms, 1.0f), way = soft ? s * s * s * (10 - 15 * s + 6 * s * s) : s;
        return std::pair{1000 + across * kMm * 3.5f * way, 900 + down * kMm * 3.5f * way};
    };
    p.touches.down(0, 1000, 900);
    float next = 1000 / hz;
    bool up = false;
    for (float t = offset; t < ms + rest + 400; t += 1000 / 60.f) {
        for (; next <= std::min(t, ms); next += 1000 / hz) p.touches.move(0, at(next).first, at(next).second);
        if (!up && t >= ms) p.touches.move(0, at(ms).first, at(ms).second);
        if (!up && t >= ms + rest) {
            p.touches.up_all();
            up = true;
        }
        p.frame();
    }
    assert(p.active == 0);
    return p;
}

int main() {
    int swipes = 0, clean = 0;
    for (float hz : {60.f, 120.f, 240.f})
        for (float offset : {0.f, 4.f, 8.f, 12.f, 16.f}) {
            for (float ms : {20.f, 40.f, 60.f, 90.f, 120.f, 150.f})
                for (float mm : {5.f, 6.f, 8.f, 12.f, 20.f})
                    for (float slope : {-0.6f, 0.f, 0.6f})
                        for (bool soft : {false, true})
                            for (float rest : {0.f, 500.f}) {
                                Player p = play(mm, mm * slope, ms, hz, soft, offset, 0, rest);
                                assert(p.dashes == 1);
                                swipes++;
                                clean += !p.jumps;
                                assert(soft || !p.jumps);  // an even swipe never jumps, not before and not after
                            }
            for (float ms : {1.f, 10.f, 30.f, 60.f, 100.f, 200.f, 400.f})  // taps and long holds, also with a rolling thumb
                for (auto [x, y] : {std::pair{0.f, 0.f}, {0.6f, 0.3f}, {1.2f, -0.5f}, {-1.f, 1.f}, {0.5f, 12.f}, {4.f, -9.f}, {-15.f, 0.f}}) {
                    Player p = play(x, y, ms, hz, false, offset);
                    assert(p.jumps == 1 && p.dashes == 0);
                    assert(p.first_jump <= Touches::kLongestWait);
                    if (!x) assert(p.first_jump == 3);
                }
        }
    assert(play(6, 0, 80, 120, false, 5, 4).dashes == 1);  // begun while the last dash still runs
    assert(play(6, 0, 80, 120, false, 5, 60).dashes == 0);

    // A button of the game takes the touch: nothing of it is left, and a second finger does not bring it back.
    Player p;
    p.touches.down(0, 10, 10);
    p.frame();
    p.touches.ignore();
    p.active = 0;
    p.touches.down(0, 10, 10);
    p.touches.down(1, 500, 10);
    for (int i = 0; i < 5; i++) p.frame();
    assert(p.active == 1 && p.jumps == 1);
    p.touches.up(0);
    p.touches.up(1);
    p.frame();
    assert(p.active == 0);

    // One finger rests, the other swipes.
    p = {};
    p.touches.down(0, 100, 100);
    for (int i = 0; i < 30; i++) p.frame();
    p.touches.down(0, 100, 100);
    p.touches.down(1, 500, 100);
    for (int i = 1; i < 8; i++) { p.touches.move(1, 500 + 5.f * i, 100); p.frame(); }
    assert(p.jumps == 1 && p.dashes == 1);

    // The finger that dashed rests, the other taps.
    p = {};
    p.touches.down(0, 100, 100);
    for (int i = 1; i < 30; i++) { p.touches.move(0, 100 + 5.f * std::min(i, 8), 100); p.frame(); }
    assert(p.jumps == 0 && p.dashes == 1);
    p.touches.down(1, 500, 100);
    for (int i = 0; i < 5; i++) p.frame();
    assert(p.jumps == 1 && p.dashes == 1);
    printf("touch ok: %d swipes, %d without a jump\n", swipes, clean);
}
