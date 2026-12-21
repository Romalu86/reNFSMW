#pragma once
// Original type00B18B40; header owner00C1DFB4. Native record stride24.
struct stREVERB_PARAMS {
    int GinsuWet, GinsuDry, AemsWet, AemsDry, FadeOut, FadeIn;
};
extern stREVERB_PARAMS g_REVERBFXMODULES[12];
static_assert(sizeof(stREVERB_PARAMS)==24, "PC reverb parameters");
