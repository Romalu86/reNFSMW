#include "../Identifiers/MenuFlags.hpp"
#include "FEJoyPad.h"
#include <string.h>

FEJoyPad::FEJoyPad() {
    Reset();
}

void FEJoyPad::Reset() {
    CurMask = 0;
    LastMask = 0;
    for (int i = 0; i < 32; i++) {
        HeldCount[i] = 0;
    }
}

void FEJoyPad::Update(unsigned int NewMask, unsigned int tDelta) {
    LastMask = CurMask;
    CurMask = NewMask;
    for (int i = 0; i < 32; i++) {
        if (CurMask & (1u << i)) {
            if (LastMask & (1u << i)) {
                HeldCount[i] += tDelta;
            } else {
                HeldCount[i] = 0;
            }
        }
    }
}

unsigned int FEJoyPad::HeldFor(unsigned int Mask) {
    unsigned int uResult = FE_PAD_HOLD_UNSET;
    for (int i = 1; i - 1 < 32; i += 4) {
        if (Mask & (1u << (i-1)))
            uResult = uResult < HeldCount[i-1] ? uResult : HeldCount[i-1];
        if (Mask & (1u << (i)))
            uResult = uResult < HeldCount[i] ? uResult : HeldCount[i];
        if (Mask & (1u << (i+1)))
            uResult = uResult < HeldCount[i+1] ? uResult : HeldCount[i+1];
        if (Mask & (1u << (i+2)))
            uResult = uResult < HeldCount[i+2] ? uResult : HeldCount[i+2];
    }
    return uResult;
}

bool FEJoyPad::WasReleased(unsigned int Mask) {
    return (CurMask & Mask) != Mask && (LastMask & Mask) == Mask;
}

void FEJoyPad::DecrementHold(unsigned int Mask, unsigned int Amount) {
    for (int i = 0; i < 32; i++) {
        if (Mask & (1u << i)) {
            if (HeldCount[i] > Amount) {
                HeldCount[i] -= Amount;
            } else {
                HeldCount[i] = 0;
            }
        }
    }
}
