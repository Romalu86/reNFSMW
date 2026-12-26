#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/InterfaceLimits.hpp"
#include "../../../bware/inc/bware.hpp"
#include "FEngInterfaceFEMovies.hpp"

void FEngSetMovieName(FEMovie* movie, const char* name)
{
    if (movie)
    {
        bStrNCpy(reinterpret_cast<char*>(movie->Handle), name, FE_MOVIE_HANDLE_NAME_CAPACITY);
        movie->Flags |= FF_DIRTY_CODE;
    }
}
