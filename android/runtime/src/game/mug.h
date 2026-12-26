#pragma once
#include <algorithm>
#include <cmath>

// The cup on the Ko-fi button: a mug with a heart cut out, in a square of side 1 with y down.
inline bool mug(float x, float y) {
    auto box = [&](float left, float top, float right, float bottom, float round) {
        float dx = std::max({left + round - x, x - right + round, 0.0f});
        float dy = std::max({top + round - y, y - bottom + round, 0.0f});
        return dx * dx + dy * dy <= round * round;
    };
    const float hx = (x - 0.39f) / 0.17f, hy = (0.49f - y) / 0.17f, h = hx * hx + hy * hy - 1;
    if (h * h * h <= hx * hx * hy * hy * hy) return false;
    return box(0.04f, 0.13f, 0.74f, 0.50f, 0.03f) || box(0.04f, 0.15f, 0.74f, 0.88f, 0.18f) ||
           (box(0.56f, 0.24f, 0.98f, 0.70f, 0.18f) && !box(0.56f, 0.34f, 0.88f, 0.60f, 0.09f));
}

// How much of the pixel at x, y of a square of this many pixels the mug covers, 0 to 255.
inline unsigned mug_alpha(int x, int y, int size) {
    int hits = 0;
    for (int i = 0; i < 16; i++) hits += mug((x + (i % 4 + 0.5f) / 4) / size, (y + (i / 4 + 0.5f) / 4) / size);
    return hits * 255 / 16;
}
