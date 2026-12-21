#pragma once
#include "../../../tools/attribsys/runtime/attribsys.h"
class SndBase;
class EAX_CarState;
enum eSNDDATAPATH { SNDPATH_ROUTE = 0, SNDPATH_ENGINE = 1, SNDPATH_EVTSYS = 2, SNDPATH_FE = 3, SNDPATH_GLOBAL = 4, SNDPATH_INGAME = 5, SNDPATH_NOS = 6, SNDPATH_PATHFINDER = 7, SNDPATH_SKIDS = 8, SNDPATH_SPEECH = 9, SNDPATH_TURBO = 10, SNDPATH_SHIFT = 11, SNDPATH_FXEDIT = 12, MAX_SNDDATA_PATHS = 13 };
enum eSNDDATATYPE { SDT_NONE = -1, SDT_AEMS_AUDIOMEM = 0, SDT_AEMS_MAINMEM = 1, SDT_AEMS_SYNCSPU = 2, SDT_AEMS_ASYNCSPU = 3, SDT_AEMS_ASYNCSPUMEM = 4, SDT_GENERIC_DATA = 5 };
enum eBANK_SLOT_TYPE { eBANK_SLOT_NONE = -1, eBANK_SLOT_AI_AEMS_ENGINE = 0, eBANK_SLOT_AI_GINA_ENGINE = 1, eBANK_SLOT_AI_GIND_ENGINE = 2, eBANK_SLOT_PATHFINDER = 3, eBANK_SLOT_MAX_NUM = 4 };
// Original descriptor fields; native FileName alignment and complete32/40-byte
// descriptor sizes independently established by SndBase::LoadAsset.
struct stAssetDescription {
    eSNDDATATYPE eDataType;
    __declspec(align(8)) Attrib::StringKey FileName;
    eSNDDATAPATH DataPath;
    bool bLoadToTop;
    stAssetDescription();
    void Clear();
};
struct stSndAssetQueue {
    stAssetDescription Asset;
    SndBase* pThis;
    EAX_CarState* pCar;
    stSndAssetQueue();
    bool operator==(const stSndAssetQueue&) const;
};
static_assert(sizeof(stAssetDescription)==32,"native asset descriptor");
static_assert(sizeof(stSndAssetQueue)==40,"native asset queue entry");


inline stAssetDescription::stAssetDescription()
{
    Clear();
}


inline void stAssetDescription::Clear()
{
    eDataType=SDT_NONE;
    FileName=Attrib::StringKey("");
    DataPath=SNDPATH_ROUTE;
}

#include "../../../libs/support/utility/UStandard.h"
#include "../../misc/Timer.hpp"
enum eTEMPALLOCLOCATION { TMP_ALLOC_NONE=0, TMP_ALLOC_MAIN=1, TMP_ALLOC_TRACKSTREAMER=2, TMP_ALLOC_AUDIO=3 };
enum eEVTSYS { EVTSYS_MAIN=0, EVTSYS_FE=1, EVTSYS_ENGINE=2, EVTSYS_TURBO=3, EVTSYS_ENVIRO=4, EVTSYS_STITCH=5, EVTSYS_SIRENS=6, MAX_NFS_EVT_SYS=7 };
struct _type_ResAllocList;
struct _type_RefCountList;
class ResAllocList : public UTL::Std::vector<unsigned int, _type_ResAllocList> {};
class RefCountList : public UTL::Std::vector<EAX_CarState*, _type_RefCountList> {};
struct stSndDataLoadParams;
struct stBankSlot {
    eBANK_SLOT_TYPE Type;
    int BANKmemLocation;
    char* MAINmemLocation;
    char* pLastAlloc;
    int MAINmemSize, BANKMemSize, LoadFailed;
    unsigned char Index;
    stSndDataLoadParams* pAssetParams;
    stBankSlot();
    ~stBankSlot();
    void Clear();
};
// Original member declarations; native stride104 uses the recovered16-byte
// tagged vectors, including their NULL-labelled allocator and release order.
struct stSndDataLoadParams {
    stAssetDescription AssetDescription;
    eTEMPALLOCLOCATION MemLocation;
    stBankSlot* mBankSlot;
    void *pmem, *plocmem;
    int nSize, Handle;
    bool bResolvedAsync, bResolvedSync;
    ResAllocList resallocs;
    RefCountList RefCount;
    Timer t_req, t_load;
    stSndDataLoadParams();
    void Clear();
    stSndDataLoadParams& operator=(stSndDataLoadParams& copy);
};


inline void stBankSlot::Clear()
{
    Type=eBANK_SLOT_NONE;
    BANKmemLocation=0;
    MAINmemLocation=0;
    pLastAlloc=0;
    Index=0;
    pAssetParams=0;
    BANKMemSize=0;
    MAINmemSize=0;
    LoadFailed=0;
}


inline stBankSlot::stBankSlot()
{
    Clear();
}


inline stBankSlot::~stBankSlot()
{
    Clear();
}


inline bool stSndAssetQueue::operator==(const stSndAssetQueue& from) const
{
    return pThis==from.pThis && Asset.FileName==from.Asset.FileName;
}

// R24 native effect and original own header definition scope.
inline stSndDataLoadParams::stSndDataLoadParams()
{
    Clear();
}

// R25 complete PC reconstruction; see lane/evidence audit.
inline stSndAssetQueue::stSndAssetQueue()
    : pThis(0), pCar(0)
{

}

// R26 complete native clear, including releasing both vector allocations.
inline void stSndDataLoadParams::Clear()
{
    AssetDescription.Clear();
    MemLocation = TMP_ALLOC_NONE;
    mBankSlot = 0;
    pmem = 0;
    plocmem = 0;
    nSize = 0;
    Handle = -1;
    bResolvedAsync = false;
    bResolvedSync = false;
    resallocs.ReleaseStorage();
    RefCount.ReleaseStorage();
    t_req.ResetLow();
    t_load.ResetLow();
}

// PC 004CF720..004CF961. The original non-const assignment transfers the
// resource lists by copying their elements and releasing the source buffers.
inline stSndDataLoadParams& stSndDataLoadParams::operator=(stSndDataLoadParams& copy)
{
    AssetDescription = copy.AssetDescription;
    MemLocation = copy.MemLocation;
    mBankSlot = copy.mBankSlot;
    if (mBankSlot && mBankSlot->pAssetParams == &copy)
        mBankSlot->pAssetParams = this;
    pmem = copy.pmem;
    plocmem = copy.plocmem;
    nSize = copy.nSize;
    Handle = copy.Handle;
    bResolvedAsync = copy.bResolvedAsync;
    bResolvedSync = copy.bResolvedSync;

    resallocs.ReleaseStorage();
    resallocs.reserve(copy.resallocs.size());
    for (ResAllocList::iterator i = copy.resallocs.begin(); i != copy.resallocs.end(); ++i)
        resallocs.push_back(*i);
    copy.resallocs.ReleaseStorage();

    RefCount.ReleaseStorage();
    RefCount.reserve(copy.RefCount.size());
    for (RefCountList::iterator j = copy.RefCount.begin(); j != copy.RefCount.end(); ++j)
        RefCount.push_back(*j);
    copy.RefCount.ReleaseStorage();
    t_req = copy.t_req;
    t_load = copy.t_load;
    return *this;
}
static_assert(sizeof(stSndDataLoadParams) == 104, "Native audio load-record stride");
