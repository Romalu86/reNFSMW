#pragma once
#include "../../../libs/support/utility/UStandard.h"
// Original resource layout is20bytes; historical list ABI remains pending.
typedef unsigned int WGridNodeElemTag;
enum WGridNode_ElemType
{
    WGrid_kInstance=0, WGrid_kTrigger=1, WGrid_kObject=2,
    WGrid_kRoadSegment=3, WGrid_kElemTypeCount=4
};
struct WGridNodeElem
{
    WGridNodeElem() : fInd(0), fType(WGrid_kInstance) {}
    WGridNodeElem(unsigned int index,WGridNode_ElemType type) : fInd(index),fType(type) {}
    unsigned int fInd;
    WGridNode_ElemType fType;
};
struct WGridNodeElemList : UTL::Std::list<WGridNodeElem>
{
    static void* operator new(std::size_t size) { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }
    static void operator delete(void* memory,std::size_t size)
    { if (memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
};
class WGridNode
{
public:
    WGridNode();
    char GetRefCount() const;
    void IncRefCount();void DecRefCount();
    void ShutDown() { delete fDynElems; fDynElems=0; }
    void AddDynamic(unsigned int index,WGridNode_ElemType type)
    {
        if (!fDynElems) fDynElems=new WGridNodeElemList;
        WGridNodeElem element(index,type);
        fDynElems->push_back(element);
    }
    void RemoveDynamic(unsigned int index,WGridNode_ElemType type)
    {
        if (fDynElems)
            for (WGridNodeElemList::iterator it=fDynElems->begin();it!=fDynElems->end();++it)
                if (it->fInd==index && it->fType==type)
                { fDynElems->erase(it); return; }
    }
    unsigned int TotalSize() const;
    unsigned int GetNodeInd() const { return fNodeInd; }
    unsigned int GetElemTypeCount(WGridNode_ElemType type) const { return fElemCounts[type]; }
    const unsigned int* GetElemTypePtr(WGridNode_ElemType type) const
    { return reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this+1)+fElemOffsets[type]); }
    unsigned int GetElemType(unsigned int index,WGridNode_ElemType type) const
    { return GetElemTypePtr(type)[index]; }
    unsigned int GetDynamicElemTypeCount(WGridNode_ElemType) const;
    class iterator
    {
    public:
        iterator(const WGridNode* node,WGridNode_ElemType type)
            : fType(type),fNode(node),fNumEntriesRemaining(0),fElemInd(0),fValid(false),fDynamic(false),fIter()
        {
            fNumEntriesRemaining=static_cast<int>(node->GetElemTypeCount(type));
            if(fNumEntriesRemaining>0)
            {fValid=true;fElemInd=node->GetElemTypePtr(type);}
            if(node->fDynElems){fIter=node->fDynElems->begin();fValid=true;}
        }
        void Invalidate() { fElemInd=0; fValid=false; }
        const unsigned int* GetIndPtr()
        {
            if(!fValid)return 0;
            const unsigned int* result=0;
            if(!fDynamic && fNumEntriesRemaining>0)
            {
                result=fElemInd++;
                --fNumEntriesRemaining;
                fValid=true;
            }
            else if(fNode->fDynElems)
            {
                fDynamic=true;
                while(fIter!=fNode->fDynElems->end() && fIter->fType!=fType)++fIter;
                if(fIter!=fNode->fDynElems->end())
                {fElemInd=&fIter->fInd;result=fElemInd;++fIter;}
                else Invalidate();
            }
            else Invalidate();
            return result;
        }
    private:
        WGridNode_ElemType fType;
        const WGridNode* fNode;
        int fNumEntriesRemaining;
        const unsigned int* fElemInd;
        bool fValid,fDynamic;
        WGridNodeElemList::iterator fIter;
    };
private:
    WGridNodeElemList* fDynElems;
    unsigned short fNodeInd,fPad;
    unsigned char fElemCounts[4];
    unsigned short fElemOffsets[4];
};

inline unsigned int WGridNode::TotalSize() const
{
    return sizeof(WGridNode)+4*(static_cast<unsigned int>(fElemCounts[3])+fElemCounts[2]+fElemCounts[1]+fElemCounts[0]);
}
