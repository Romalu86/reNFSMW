#include "../Identifiers/MenuFlags.hpp"
#include "FEKeyTrack.h"
#include "ObjectPool.h"

int FEKeyInterpDefault[7] = {0, 1, 1, 1, 1, 1, 1};

void FEKeyInterp(FEKeyTrack* pTrack,int tTime,void* pOutDataPtr);
ObjectPool<FEKeyNode,256> FEKeyNode::NodePool;
void* FEKeyNode::operator new(std::size_t size) { return NodePool.AllocSingle(); }
void FEKeyNode::operator delete(void* pointer)
{
    static_cast<FEKeyNode*>(pointer)->~FEKeyNode();
    NodePool.FreeSingle(static_cast<FEKeyNode*>(pointer));
}
void FEKeyTrack::operator=(FEKeyTrack& source)
{
    DeltaKeys.Purge();
    ParamType=source.ParamType;
    ParamSize=source.ParamSize;
    InterpType=source.InterpType;
    InterpAction=source.InterpAction;
    Length=source.Length;
    LongOffset=source.LongOffset;
    BaseKey.tTime=source.BaseKey.tTime;
    BaseKey.Val=source.BaseKey.Val;
    if (source.IsReference())
    {
        DeltaKeys.ReferenceList(source.DeltaKeys.GetRefSource());
        return;
    }
    for (FEKeyNode* sourceKey=source.GetFirstDeltaKey(); sourceKey; sourceKey=sourceKey->GetNext())
    {
        FEKeyNode* key=new FEKeyNode;
        key->tTime=sourceKey->tTime;
        key->Val=sourceKey->Val;
        DeltaKeys.AddTail(key);
    }
}
unsigned int FEKeyTrack::ComputeSize()
{
    return sizeof(FEKeyTrack)+DeltaKeys.GetNumElements()*sizeof(FEKeyNode);
}
FEKeyNode* FEKeyTrack::GetKeyAt(int time)
{
    if (time<=-1) return &BaseKey;
    FEKeyNode* key=GetFirstDeltaKey();
    if (!key) return &BaseKey;
    while (key->GetNext() && key->GetKeyData()->tTime<time) key=key->GetNext();
    return key;
}
FEKeyNode* FEKeyTrack::GetDeltaKeyAt(int time)
{
    FEKeyNode* key=GetFirstDeltaKey();
    if (!key) return 0;
    while (key->GetNext() && key->GetKeyData()->tTime<time) key=key->GetNext();
    return key;
}
void FEKeyTrack::InsertKey(FEKeyNode* pNewKey)
{
    FEKeyNode* previous=GetFirstDeltaKey();
    if (previous && pNewKey->tTime<previous->tTime)
    {
        DeltaKeys.AddHead(pNewKey);
        return;
    }
    while (previous && previous->GetNext() && previous->GetNext()->tTime<=pNewKey->tTime)
        previous=previous->GetNext();
    DeltaKeys.AddNode(previous,pNewKey);
}
FEKeyNode* FEKeyTrack::CreateKeyAt(int time)
{
    FEKeyNode* key=GetFirstDeltaKey();
    while (key && key->tTime<time) key=key->GetNext();
    if (key && key->tTime==time) return key;
    key=new FEKeyNode;
    key->tTime=time;
    InsertKey(key);
    return key;
}
void FEKeyTrack::BreakReference()
{
    if (!IsReference()) return;
    FEKeyNode* source=static_cast<FEKeyNode*>(DeltaKeys.GetRefSource()->GetHead());
    DeltaKeys.ReferenceList(0);
    while (source)
    {
        FEKeyNode* key=new FEKeyNode;
        key->tTime=source->tTime;
        key->Val=source->Val;
        DeltaKeys.AddTail(key);
        source=source->GetNext();
    }
}
bool FEKeyTrack::SetKeyValueAt(int time,int& value)
{
    bool created=false;
    if (time==-1) BaseKey.Val=value;
    else
    {
        FEKeyNode* key=GetKeyAt(time);
        if (key->tTime!=time) { created=true; key=CreateKeyAt(time); }
        int delta=static_cast<int>(static_cast<unsigned int>(value)-BaseKey.Val.Data[0]);
        key->Val=delta;
    }
    InterpAction&=FE_TRACK_INTERPOLATION_ACTION_MASK;
    return created;
}
bool FEKeyTrack::SetKeyValueAt(int time,FEVector2& value)
{
    bool created=false;
    if (time==-1) BaseKey.Val=value;
    else
    {
        FEKeyNode* key=GetKeyAt(time);
        if (key->tTime!=time) { created=true; key=CreateKeyAt(time); }
        key->Val=value-*reinterpret_cast<FEVector2*>(BaseKey.Val.Data);
    }
    InterpAction&=FE_TRACK_INTERPOLATION_ACTION_MASK;
    return created;
}
bool FEKeyTrack::SetKeyValueAt(int time,FEVector3& value)
{
    bool created=false;
    if (time==-1) BaseKey.Val=value;
    else
    {
        FEKeyNode* key=GetKeyAt(time);
        if (key->tTime!=time) { created=true; key=CreateKeyAt(time); }
        key->Val=value-*reinterpret_cast<FEVector3*>(BaseKey.Val.Data);
    }
    InterpAction&=FE_TRACK_INTERPOLATION_ACTION_MASK;
    return created;
}
bool FEKeyTrack::SetKeyValueAt(int time,FEColor& value)
{
    bool created=false;
    if (time==-1) BaseKey.Val=value;
    else
    {
        FEKeyNode* key=GetKeyAt(time);
        if (key->tTime!=time) { key=CreateKeyAt(time); created=true; }
        key->Val=value-*reinterpret_cast<FEColor*>(BaseKey.Val.Data);
    }
    InterpAction&=FE_TRACK_INTERPOLATION_ACTION_MASK;
    return created;
}
bool FEKeyTrack::SetKeyValueAt(int time,FEQuaternion& value)
{
    bool created=false;
    if (time==-1) BaseKey.Val=value;
    else
    {
        FEKeyNode* key=GetKeyAt(time);
        if (key->tTime!=time) { created=true; key=CreateKeyAt(time); }
        FEQuaternion base=*static_cast<FEQuaternion*>(BaseKey.Val);
        base.Conjugate();
        key->Val=value*base;
    }
    InterpAction&=FE_TRACK_INTERPOLATION_ACTION_MASK;
    return created;
}
bool FEKeyTrack::GenerateNewKeyAt(int time)
{
    FEKeyNode* key=GetKeyAt(time);
    if (!key || key->GetKeyData()->tTime==time) return false;
    switch (ParamType)
    {
        case 1: { int value; FEKeyInterp(this,time,&value); return SetKeyValueAt(time,value); }
        case 3: { FEVector2 value; FEKeyInterp(this,time,&value); return SetKeyValueAt(time,value); }
        case 4: { FEVector3 value; FEKeyInterp(this,time,&value); return SetKeyValueAt(time,value); }
        case 5: { FEQuaternion value; FEKeyInterp(this,time,&value); return SetKeyValueAt(time,value); }
        case 6: { FEColor value; FEKeyInterp(this,time,&value); return SetKeyValueAt(time,value); }
        default: return false;
    }
}

unsigned int FEKeyTypeSize[7] = { 4, 4, 4, 8, 12, 16, 16 };
