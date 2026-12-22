/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (SCHLAFWAGEN) */
/* The view from the sleeping car: a city at night passing by, the reading lamp mirrored in the pane as the gain reduction scale. The more the cell remembers, the darker the windows out there. */
#include "FxCanvas.h"
using juce::Colour;

namespace
{
struct Pic : FxDisplay {
    struct House { float x, w, h; std::vector<juce::Point<float>> lit; };
    std::vector<House> row[3]; std::vector<juce::Point<float>> stars;
    float gr = 0, travel = 0, dim = 0, shown = -1; bool moving = false;
    static constexpr float LEN = 640;                                       /* the town repeats after this */
    Pic()
    {
        juce::Random r(8);
        const float mn[] = {18, 14, 10}, mx[] = {46, 40, 30}, wd[] = {7, 10, 13};
        for (int k = 0; k < 3; k++)
            for (float x = 0; x < LEN - 6;) {
                House h{x, (0.5f + 0.7f * r.nextFloat()) * wd[k], (mn[k] + (mx[k] - mn[k]) * r.nextFloat()) * (r.nextFloat() < 0.14f ? 1.25f : 0.8f), {}};
                const int cols = (int)(h.w / 1.9f), rows = (int)(h.h / 2.6f);
                for (int i = 0; i < cols * rows; i++) if (r.nextFloat() < 0.16f) h.lit.push_back({0.7f + 1.9f * (float)(i % juce::jmax(1, cols)), 2 + 2.6f * (float)(i / juce::jmax(1, cols))});
                row[k].push_back(h); x += h.w + r.nextFloat() * 1.7f - 0.5f;
            }
        for (int i = 0; i < 110; i++) stars.push_back({r.nextFloat() * 440, r.nextFloat() * 42});
    }
    bool advance(const fx::View &v) override
    {
        const float want = juce::jlimit(0.0f, 24.0f, v.meter(0)); gr += (want - gr) * (want > gr ? 0.35f : 0.18f); dim += (v.meter(2) - dim) * 0.05f;
        const bool runs = v.meter(1) > 0.0005f;                             /* the train only moves while there is sound */
        speed += ((runs ? 1.0f : 0.0f) - speed) * 0.04f; travel += speed * v.dt * 9;
        const bool go = speed > 0.01f || std::abs(gr - shown) > 0.01f; shown = gr; return go;
    }
    float speed = 0;
    void draw(const fx::View &, const fx::Layer &layer) override
    {
        layer([this](fx::Canvas &c) {
            juce::ColourGradient g(Colour(0xff080608), 0, 0, Colour(0xff8c4514), 0, 74, false); g.addColour(0.6, Colour(0xff3d1c0a)); c.g.setGradientFill(g); c.g.fillAll();
            for (size_t i = 0; i < stars.size(); i++) if (stars[i].x < c.A) c.dot(stars[i].x, stars[i].y, 0.10f + 0.22f * (float)(i % 5) / 5, juce::Colours::white.withAlpha(0.2f + 0.6f * (float)(i % 7) / 7));
        }, 0);
        layer([](fx::Canvas &c) { const float x = c.A * 0.70f; c.dot(x, 25, 9.5f, Colour(0xffffb95c)); for (auto p : {juce::Point<float>(-3, -2), {3, 3}, {2, -4}, {-2, 4.5f}}) c.dot(x + p.x, 25 + p.y, 1.6f, Colour(0x30806040)); }, 0.9f);
        const Colour col[] = {Colour(0xff2b160b), Colour(0xff130b06), Colour(0xff050303)}; const float base[] = {88, 94, 101}, par[] = {0.35f, 0.65f, 1.0f};
        for (int k = 0; k < 3; k++) {
            const float off = std::fmod(travel * par[k], LEN);
            const auto each = [&, k](fx::Canvas &c, auto f) { for (auto &h : row[k]) { float x = h.x - off; if (x + h.w < -2) x += LEN; if (x < c.A + 2) f(h, x); } };
            layer([&](fx::Canvas &c) { each(c, [&](const House &h, float x) { c.rect(x, base[k] - h.h, h.w, h.h + 20, col[k]); if ((int)(h.x * 7) % 3 == 0) { c.rect(x + h.w * 0.2f, base[k] - h.h - 3, h.w * 0.6f, 4, col[k]); c.rect(x + h.w * 0.48f, base[k] - h.h - 9, 0.35f, 8, col[k]); } }); }, 0);
            const float on = juce::jlimit(0.25f, 1.0f, 1 - dim / 14);
            layer([&](fx::Canvas &c) { each(c, [&](const House &h, float x) { for (size_t i = 0; i < h.lit.size(); i++) c.rect(x + h.lit[i].x, base[k] - h.h + h.lit[i].y, 0.8f, 1.0f, c.a.interpolatedWith(juce::Colours::white, 0.1f * (float)(i % 5)).withAlpha(on * (0.35f + 0.13f * (float)(i % 5)))); }); }, 0.35f + 0.2f * (float)k);
            if (k < 2) layer([&](fx::Canvas &c) { c.g.setGradientFill({Colour(0x00cc6b1f), 0, base[k] - 40, Colour(0x2ccc6b1f), 0, base[k] + 6, false}); c.g.fillRect(juce::Rectangle<float>(0, base[k] - 40, c.A, 60)); }, 0);
        }
        layer([](fx::Canvas &c) { c.g.setColour(Colour(0xe0080502)); c.g.fillRoundedRectangle(c.A * 0.27f - 27, 57.0f, 54, 7.4f, 1.5f); }, 0);
        layer([this](fx::Canvas &c) {
            const float X = c.A * 0.27f, Y = 71, R = 50; const char *n[] = {"20", "10", "7", "5", "3", "1", "0"}; const float at[] = {20, 10, 7, 5, 3, 1, 0};
            for (int i = 0; i < 25; i++) { const float t = (-145 + 110 * (float)i / 24) * fx::PI / 180, co = std::cos(t), si = std::sin(t); const bool b = i % 4 == 0; const float q = R + (b ? 4.5f : 2.4f);
                c.line(X + R * co, Y + R * si, X + q * co, Y + q * si, 0.6f, c.hi.withAlpha(b ? 0.95f : 0.55f)); if (b) c.text(n[i / 4], X + (R + 9) * co, Y + (R + 9) * si + 2.4f, 7.2f, c.hi, 0.5f, true); }
            float pos = 0; for (int i = 0; i < 6; i++) if (gr <= at[i] && gr >= at[i + 1]) pos = ((float)i + (at[i] - gr) / (at[i] - at[i + 1])) / 6;
            const float t = (-145 + 110 * pos) * fx::PI / 180; c.line(X + 21 * std::cos(t), Y + 21 * std::sin(t), X + (R + 1) * std::cos(t), Y + (R + 1) * std::sin(t), 0.9f, juce::Colours::white);
            c.text("GAIN REDUCTION", X, 62.8f, 5.9f, c.hi, 0.5f, true);
        }, 0.9f);
    }
};
} // namespace
std::unique_ptr<FxDisplay> fxMakeDisplay() { return std::make_unique<Pic>(); }
