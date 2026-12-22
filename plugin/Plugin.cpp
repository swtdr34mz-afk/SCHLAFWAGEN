/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (SCHLAFWAGEN) */
/* SCHLAFWAGEN: a slow opto compressor. A lamp shines on a light cell; the cell answers in about 10 ms and forgets in
 * two steps - half of it in some 60 ms, the rest over seconds, the longer the lamp was on. Behind it a tube. */
#include "FxCore.h"
using namespace fx;

enum { PEAK, GAIN, TUBE, EMPH, MIX, MODE, MEMORY, SCCUT };
static const char *const kMode[] = {"COMP", "LIMIT"};
const Spec &fxSpec()
{
    static const Spec s{
        "SCHLAFWAGEN", "SCHLAFWAGEN", "schlafwagen", "OPTO COMPRESSOR", 0xffffa726u, 6, Lay::L1,
        {{"peak", "Peak Reduction", 0, 1, 0.45f},
         {"gain", "Gain", -12, 12, 0, Unit::Db},
         {"tube", "Tube", 0, 1, 0.3f},
         {"emphasis", "Emphasis", 0, 1, 0},
         {"mix", "Mix", 0, 1, 1},
         {"mode", "Mode", 0, 1, 0, Unit::Choice, 0, kMode},
         {"memory", "Memory", 0, 1, 0.5f},
         {"sccut", "Low Cut", 20, 300, 20, Unit::Hz, 90, nullptr, "OFF"}},
        -1, "", {PEAK, GAIN, TUBE, EMPH, MIX}, {PEAK, MODE, MEMORY, SCCUT, EMPH, TUBE, GAIN, MIX},
        {{"INIT", {}},
         {"LATE NIGHT VOICE", {{PEAK, 0.55f}, {EMPH, 0.35f}, {TUBE, 0.45f}, {MEMORY, 0.6f}}},
         {"BASS ON RAILS", {{PEAK, 0.6f}, {TUBE, 0.6f}, {MEMORY, 0.35f}, {MODE, 1}}},
         {"PAD BLANKET", {{PEAK, 0.7f}, {MEMORY, 0.9f}, {SCCUT, 120}, {TUBE, 0.25f}, {MIX, 0.8f}}}}};
    return s;
}
namespace
{
struct Opto : Engine {
    double sr = 48000;
    Biquad hp[2], sh[2], dc[2]; Over4 os[2]; Delay dry[2];
    Smooth sPk, sGain, sTube, sMix;
    float fast = 0, slow = 0, heat = 0, cut = -1, em = -1;
    int latency() const override { return Over4::latency; }
    void prepare(double r, int) override { sr = r; sPk.prepare(sr, 40); sGain.prepare(sr); sTube.prepare(sr); sMix.prepare(sr); for (auto &d : dry) d.prepare(Over4::latency); for (auto &b : dc) b.hp(6, 0.7071, sr); reset(); }
    void reset() override { for (int c = 0; c < 2; c++) { hp[c].reset(); sh[c].reset(); dc[c].reset(); os[c].reset(); dry[c].reset(); } fast = slow = heat = 0; cut = em = -1; for (auto *s : {&sPk, &sGain, &sTube, &sMix}) s->first = true; }
    void process(float *L, float *R, int n, const float *p, const Host &) override
    {
        const bool lim = p[MODE] > 0.5f; const float slope = lim ? 0.88f : 0.68f, knee = lim ? 8.0f : 14.0f;
        if (p[SCCUT] != cut) { cut = p[SCCUT]; for (auto &b : hp) b.hp(cut, 0.7071, sr); }
        if (p[EMPH] != em) { em = p[EMPH]; for (auto &b : sh) b.shelf(true, 1800, 14 * em, sr); }
        const float kA = coef(9, sr), kF = coef(60, sr), kHeat = coef(3500, sr);
        float top = 0, pk = 0;
        for (int i = 0; i < n; i++) {
            const float thr = -2 - 40 * sPk(p[PEAK]);
            float d0 = L[i], d1 = R[i];
            if (cut > 21) { d0 = hp[0](d0); d1 = hp[1](d1); }
            if (em > 0.001f) { d0 = sh[0](d0); d1 = sh[1](d1); }
            const float over = lin2db(std::max(std::fabs(d0), std::fabs(d1))) + 2 - thr;
            const float want = over <= -knee / 2 ? 0 : over < knee / 2 ? slope * (over + knee / 2) * (over + knee / 2) / (2 * knee) : slope * over;
            /* the cell: half lets go quickly, half remembers - longer when the lamp has been on for a while */
            const float half = want * 0.5f;
            fast = half > fast ? half + kA * (fast - half) : half + kF * (fast - half);
            heat = want + kHeat * (heat - want);
            const float rel = (400 + 3200 * p[MEMORY]) * (0.35f + std::min(1.0f, heat / 10));
            const float kS = 1 - 1000.0f / (rel * (float)sr), kSA = 1 - 1000.0f / (22.0f * (float)sr);
            slow = half > slow ? half + kSA * (slow - half) : half + kS * (slow - half);
            const float gr = fast + slow;
            top = std::max(top, gr);
            const float ref = -10 + 2 - thr, lost = ref > 0 ? ref * slope : 0;
            const float g = db2lin(sGain(p[GAIN]) + 0.62f * lost - gr), t = sTube(p[TUBE]), w = sMix(p[MIX]);
            const float dr = 0.25f + 1.5f * t, bi = 0.32f * t, tb = std::tanh(bi), sl = 1 / (dr * (1 - tb * tb));
            float *c[2] = {L, R};
            for (int ch = 0; ch < 2; ch++) {
                const float s = dc[ch](os[ch](c[ch][i] * g, [&](float v) { return (std::tanh(v * dr + bi) - tb) * sl; }));
                const float d = dry[ch](c[ch][i]);
                c[ch][i] = w > 0.0001f ? d + w * (s - d) : d;
                pk = std::max(pk, std::fabs(c[ch][i]));
            }
        }
        m[0] = top; m[1] = pk; m[2] = slow;
    }
};
} // namespace
std::unique_ptr<Engine> fxMakeEngine() { return std::make_unique<Opto>(); }
