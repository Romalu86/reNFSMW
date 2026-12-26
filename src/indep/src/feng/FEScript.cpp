#include "../Identifiers/FrontEnd.hpp"
#include "FEScript.h"
#include <cstring>

void FEScript::Init()
{
    pName = 0;
    ID = 0;
    Length = 0;
    Flags = 0;
    pChainTo = 0;
    TrackCount = 0;
    pTracks = 0;
}

void FEScript::SetName(const char* pNewName)
{
    if (pName)
    {
        delete[] pName;
        pName = 0;
    }
    ID = DIALOG_MESSAGE_NOTHING;
    if (pNewName)
    {
        pName = new char[std::strlen(pNewName) + 1];
        std::strcpy(pName, pNewName);
        ID = FEHashUpper(pName);
    }
}

#include "FEKeyTrack.h"
#include "ObjectPool.h"

ObjectPool<FEScript,32> FEScript::NodePool;
FEScript::~FEScript()
{
    if (pTracks) delete[] pTracks;
    pTracks=0;
    if (pName) delete[] pName;
    pName=0;
}
FEScript::FEScript(FEScript& source,bool bReference)
{
    Init();
    SetName(source.GetName());
    ID=source.ID;
    Length=source.Length;
    CurTime=source.CurTime;
    Flags=source.Flags;
    SetTrackCount(source.TrackCount);
    if (bReference)
    {
        for (unsigned int i=0;i<TrackCount;++i)
        {
            pTracks[i].ParamType=source.pTracks[i].ParamType;
            pTracks[i].ParamSize=source.pTracks[i].ParamSize;
            pTracks[i].InterpType=source.pTracks[i].InterpType;
            pTracks[i].InterpAction=source.pTracks[i].InterpAction;
            pTracks[i].Length=source.pTracks[i].Length;
            pTracks[i].LongOffset=source.pTracks[i].LongOffset;
            pTracks[i].BaseKey=source.pTracks[i].BaseKey;
            pTracks[i].DeltaKeys.ReferenceList(&source.pTracks[i].DeltaKeys);
        }
    }
    else
        for (unsigned int i=0;i<TrackCount;++i) pTracks[i]=source.pTracks[i];
    Events=source.Events;
}
void* FEScript::operator new(std::size_t size)
{
    FEScript* script=NodePool.AllocSingle();
    script->Init();
    return script;
}
void FEScript::operator delete(void* pointer)
{
    static_cast<FEScript*>(pointer)->~FEScript();
    NodePool.FreeSingle(static_cast<FEScript*>(pointer));
}
void FEScript::SetTrackCount(int count)
{
    delete[] pTracks;
    pTracks=0;
    TrackCount=count;
    if (count) pTracks=new FEKeyTrack[count];
}
const unsigned int FETrackOffsets[11]={0,4,7,10,14,17,19,21,25,29,33};
FEKeyTrack* FEScript::FindTrack(FEKeyTrack_Indices TrackIndex) const
{
    unsigned int offset=FETrackOffsets[TrackIndex];
    for (unsigned int i=0;i<TrackCount;++i)
        if (static_cast<unsigned>(pTracks[i].LongOffset)==offset) return &pTracks[i];
    return 0;
}
