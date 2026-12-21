#include "../../../bware/inc/bware.hpp"
#include "FEngInterfaceFEMovies.hpp"

// PC 00515E60 | PS2 FEngSetMovieName__FP7FEMoviePCc
void FEngSetMovieName(FEMovie* movie, const char* name)
{
    if (movie)
    {
        bStrNCpy(reinterpret_cast<char*>(movie->Handle), name, 0x100);
        movie->Flags |= 0x00400000u;
    }
}
