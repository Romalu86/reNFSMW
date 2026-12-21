#pragma once
#include <cstddef>
#include "../generated/attribsys/classes/world.h"
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/UGroup.h"
#include "../../libs/support/utility/FastMem.h"
#include "../../bware/inc/bChunk.hpp"
namespace CARP { struct Map; }
// Original complete named36-byte PC declaration; no invented storage.
class WWorld
{
public:
    void* operator new(std::size_t n) { return gFastMem.Alloc(static_cast<unsigned int>(n),0); }
    void operator delete(void* p,std::size_t n) { if(p) gFastMem.Free(p,static_cast<unsigned int>(n),0); }
    WWorld(); ~WWorld();
    static bool IsPresent();
    static WWorld& Get() { return *fgWorld; }
    static void Init(); static void Shutdown();
    int Loader(bChunk*); int Unloader(bChunk*);
    bool Open(); void Close();
    const Attrib::Gen::world& GetAttributes() const;
    bool IsValid() { return fRootWorldGroup!=0; }
    const UGroup& GetMapGroup() const;
    const UGroup* GetMapGroup() { return fRootWorldGroup; }
    void GetStartPosition(UMath::Vector3&);
    static void Debug();
private:
    static WWorld* fgWorld;
    Attrib::Gen::world fAttributes;
    const UGroup* fRootWorldGroup;
    const void* fCarpData;
    unsigned int fCarpDataSize;
    CARP::Map* fMap;
    static UMath::Vector4 mStartPosition;
    WWorld(const WWorld&); WWorld& operator=(const WWorld&);
};
