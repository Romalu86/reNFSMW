#include "../../Identifiers/Attributes.hpp"
#include "../../Identifiers/Resources.hpp"
#include "../WWorld.h"
#include "../../world/WCollisionAssets.h"
#include "../../Sim/SimSurface.h"
#include "../../../libs/support/miscellaneous/CARP.h"

WWorld* WWorld::fgWorld=0;
#pragma bss_seg(push, ".bss$W21")
UMath::Vector4 WWorld::mStartPosition;
#pragma bss_seg(pop)

WWorld::WWorld()
    : fAttributes(ATTR_COLLECTION_DEFAULT_COLLECTION,0,0), fRootWorldGroup(0),fCarpData(0),fCarpDataSize(0) {}

WWorld::~WWorld() { fRootWorldGroup=0; }

void WWorld::Init()
{
    if(!fgWorld)
    {
        fgWorld=new WWorld;
        SimSurface::InitSystem();
    }
}

int WWorld::Loader(bChunk* chunk)
{
    if(chunk->GetID()!=WORLD_CHUNK_WORLD_DATA) return 0;
    fCarpData=chunk->GetAlignedData(16);
    fCarpDataSize=chunk->GetAlignedSize(16);
    Open();
    return 1;
}

int WWorld::Unloader(bChunk* chunk)
{
    if(chunk->GetID()!=WORLD_CHUNK_WORLD_DATA) return 0;
    fCarpData=0; fCarpDataSize=0;
    return 1;
}

int LoaderCarpWGrid(bChunk* chunk) { return WWorld::Get().Loader(chunk); }
int UnloaderCarpWGrid(bChunk* chunk) { return WWorld::Get().Unloader(chunk); }

bool WWorld::Open()
{
    const void* sources[3]={fCarpData,0,0};
    unsigned int sizes[3]={fCarpDataSize,0,0};
    const UGroup* group=UGroup::Deserialize(1,sizes,sources,0);
    CARP::ResolveTagReferences(group,0);
    WCollisionAssets::Init(group,0);
    fRootWorldGroup=group;
    unsigned int count=group->GroupCountType(WORLD_DATA_TAG_ARTICLE);
    const UGroup* article=fRootWorldGroup->GroupLocateFirst(WORLD_DATA_TAG_ARTICLE,~0u,~0u);
    for(unsigned int i=0;i<count;++i,++article)
    {
        article->DataLocateTag(WORLD_DATA_TAG_ARTICLE_S_BAR);
        article->DataEnd();
    }
    return fRootWorldGroup!=0;
}

void WWorld::Close() { WCollisionAssets::Shutdown(); }

void WWorld::GetStartPosition(UMath::Vector3& position)
{
    position.x=mStartPosition.x; position.y=mStartPosition.y; position.z=mStartPosition.z;
}

const Attrib::Gen::world& WWorld::GetAttributes() const { return fAttributes; }

bChunkLoader bChunkLoaderWGrid(WORLD_CHUNK_WORLD_DATA, LoaderCarpWGrid, UnloaderCarpWGrid);
