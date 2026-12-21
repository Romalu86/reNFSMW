#include "../WCollisionPack.h"
#include "../../../libs/support/utility/UGroup.h"
WCollisionPack::WCollisionPack(bChunk* chunk)
    :mSectionNumber(0),mInstanceNum(0),mInstanceList(0),mObjectNum(0),mObjectList(0),
     mCarpChunkHeader(reinterpret_cast<bChunkCarpHeader*>(chunk->GetAlignedData(16)))
{
    Init(chunk);
}
WCollisionPack::~WCollisionPack() { DeInit(); }
void WCollisionPack::DeInit()
{
    mSectionNumber=0;mInstanceList=0;mObjectList=0;mInstanceNum=0;mObjectNum=0;
}
void WCollisionPack::Init(bChunk*)
{
    if(!mCarpChunkHeader->IsResolved())mCarpChunkHeader->PlatformEndianSwap();
    mSectionNumber=mCarpChunkHeader->GetSectionNumber();
    const void* source[1]={mCarpChunkHeader+1};
    unsigned int sizes[1]={static_cast<unsigned int>(mCarpChunkHeader->GetCarpSize())};
    unsigned int delta=0;
    if(mCarpChunkHeader->IsResolved())
        delta=reinterpret_cast<unsigned int>(mCarpChunkHeader)-reinterpret_cast<unsigned int>(mCarpChunkHeader->GetLastAddress());
    const UGroup* group;
    if(mCarpChunkHeader!=mCarpChunkHeader->GetLastAddress())group=UGroup::Deserialize(1,sizes,source,delta);
    else group=static_cast<const UGroup*>(source[0]);
    const UGroup* tag = group->GroupLocateTag(0x41727469);
    Resolve(tag, 0);
    mCarpChunkHeader->SetLastAddress(mCarpChunkHeader);
    mCarpChunkHeader->SetResolved();
}
const WCollisionObject* WCollisionPack::Object(unsigned short index) const { return &mObjectList[index]; }

// PC007639B0..00763AFB. A zero relocation resolves article tags/surfaces;
// a nonzero relocation changes existing article pointers without resolving again.
void WCollisionPack::Resolve(const UGroup* cGroup,unsigned int deltaAddress)
{
    const UData* instanceUData=cGroup->DataLocateTag(0x63690000u);
    const UData* objectUData=cGroup->DataLocateTag(0x636F0000u);
    if(instanceUData!=(static_cast<const UData*>(cGroup->GetArray()) + (cGroup->fGroupCount + cGroup->fDataCount)))
    {
        mInstanceList=static_cast<const WCollisionInstance*>(instanceUData->GetDataConst());
        mInstanceNum=instanceUData->DataCount();
    }
    else { mInstanceList=0;mInstanceNum=0; }
    if(objectUData!=(static_cast<const UData*>(cGroup->GetArray()) + (cGroup->fGroupCount + cGroup->fDataCount)))
    {
        mObjectList=static_cast<const WCollisionObject*>(objectUData->GetDataConst());
        mObjectNum=objectUData->DataCount();
    }
    else { mObjectList=0;mObjectNum=0; }
    for(unsigned int i=0;i<mInstanceNum;++i)
    {
        WCollisionInstance& instance=const_cast<WCollisionInstance&>(mInstanceList[i]);
        if(!deltaAddress)
        {
            const unsigned int articleIndex=instance.fRenderInstanceInd;
            // Native movzx makes the -1 branch unreachable; keep the observed comparison.
            const unsigned int tag=articleIndex==0xFFFFFFFFu ? 0x63612020u : 0x63610000u|articleIndex;
            const UData* articleUData=cGroup->DataLocateTag(tag);
            WCollisionArticle* article=articleUData!=(static_cast<const UData*>(cGroup->GetArray()) + (cGroup->fGroupCount + cGroup->fDataCount))
                ? const_cast<WCollisionArticle*>(static_cast<const WCollisionArticle*>(articleUData->GetDataConst())) : 0;
            instance.fCollisionArticle=article;
            if(article) article->PcResolveSurfaceReferences();
        }
        else if(instance.fCollisionArticle)
        {
            instance.fCollisionArticle=reinterpret_cast<WCollisionArticle*>(
                reinterpret_cast<unsigned int>(instance.fCollisionArticle)+deltaAddress);
        }
    }
}
