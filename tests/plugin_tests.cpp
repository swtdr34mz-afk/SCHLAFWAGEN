#include "fxtest.h"
static float meter(std::vector<float> v, double dB, double hz, int which, double sec = 3) { auto e = fxMakeEngine(); e->prepare(48000, 256); run(v, sine(48000, sec, hz, dB), 48000, 256, e.get()); return e->m[(size_t)which]; }
enum { PEAK, GAIN, TUBE, EMPH, MIX, MODE, MEMORY, SCCUT };
static int back(std::vector<float> v, double sec, float to) { auto e = fxMakeEngine(); e->prepare(48000, 48); run(v, sine(48000, sec, 1000, -6), 48000, 48, e.get()); const float g = e->m[0]; auto z = sine(48000, 0.001, 1000, -90); int ms = 0; while (e->m[0] > g * to && ms < 20000) { run(v, z, 48000, 48, e.get()); ms++; } return ms; }
void pluginTests()
{
    auto v = values(); float last = -1;
    for (float k : {0.0f, 0.25f, 0.5f, 0.75f, 1.0f}) { v[PEAK] = k; const float g = meter(v, -10, 1000, 0); std::printf("  PEAK REDUCTION %.0f %%: %.1f dB\n", (double)k * 100, (double)g); CHECK(g >= last, "PEAK REDUCTION runs backwards"); last = g; }
    CHECK(last > 15, "too little"); v = values();
    const int half = back(v, 3, 0.55f), a = back(v, 0.15, 0.1f), b = back(v, 5, 0.1f); std::printf("  half back in %d ms, 90 %% after %d ms (short) and %d ms (long)\n", half, a, b);
    CHECK(half > 25 && half < 260, "the first half takes %d ms", half); CHECK(b > a * 1.15, "the cell has no memory"); CHECK(b < 12000, "never lets go");
    v[EMPH] = 1; const float hi = meter(v, -20, 6000, 0); v[EMPH] = 0; CHECK(hi > meter(v, -20, 6000, 0) + 2, "EMPHASIS does nothing");
    v = values(); v[PEAK] = 0; v[TUBE] = 1; auto o = run(v, sine(48000, 2, 1000, -10), 48000); const double h2 = toneDb(o.L, 2000, 48000, 48000) - toneDb(o.L, 1000, 48000, 48000); std::printf("  TUBE: second harmonic %.0f dB\n", h2); CHECK(h2 > -45 && h2 < -15, "TUBE %.0f dB", h2);
}
