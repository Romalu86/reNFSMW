#include "../WWorld.h"
#include "../../world/WCollisionAssets.h"
#include "../../Sim/SimSurface.h"
#include "../../../libs/support/miscellaneous/CARP.h"

WWorld* WWorld::fgWorld=0;
#pragma bss_seg(push, ".bss$W21")
UMath::Vector4 WWorld::mStartPosition;
#pragma bss_seg(pop)

// PC007708B0. fMap has no initialization in this constructor.
WWorld::WWorld()
    : fAttributes(0xEEC2271Au,0,0), fRootWorldGroup(0),fCarpData(0),fCarpDataSize(0) {}
// PC00767140: root cleared, then the original attrib member destructor.
WWorld::~WWorld() { fRootWorldGroup=0; }
// PC007708F0. PC has no WSurface::InitSystem operation here.
void WWorld::Init()
{
    if(!fgWorld)
    {
        fgWorld=new WWorld;
        SimSurface::InitSystem();
    }
}
// PC0078A0E0.
int WWorld::Loader(bChunk* chunk)
{
    if(chunk->GetID()!=0x3B800u) return 0;
    fCarpData=chunk->GetAlignedData(16);
    fCarpDataSize=chunk->GetAlignedSize(16);
    Open();
    return 1;
}
// PC007670F0.
int WWorld::Unloader(bChunk* chunk)
{
    if(chunk->GetID()!=0x3B800u) return 0;
    fCarpData=0; fCarpDataSize=0;
    return 1;
}
// PC0078A120 /00767110.
int LoaderCarpWGrid(bChunk* chunk) { return WWorld::Get().Loader(chunk); }
int UnloaderCarpWGrid(bChunk* chunk) { return WWorld::Get().Unloader(chunk); }

// PC00789BE0: retain both per-article calls even though their results are unused.
bool WWorld::Open()
{
    const void* sources[3]={fCarpData,0,0};
    unsigned int sizes[3]={fCarpDataSize,0,0};
    const UGroup* group=UGroup::Deserialize(1,sizes,sources,0);
    CARP::ResolveTagReferences(group,0);
    WCollisionAssets::Init(group,0);
    fRootWorldGroup=group;
    unsigned int count=group->GroupCountType(0x41727469u);
    const UGroup* article=fRootWorldGroup->GroupLocateFirst(0x41727469u,~0u,~0u);
    for(unsigned int i=0;i<count;++i,++article)
    {
        article->DataLocateTag(0x53426172u);
        article->DataEnd();
    }
    return fRootWorldGroup!=0;
}
// PC0078A160. The called assets lifecycle implementation remains a separate gate.
void WWorld::Close() { WCollisionAssets::Shutdown(); }
// PC00767150, xyz only.
void WWorld::GetStartPosition(UMath::Vector3& position)
{
    position.x=mStartPosition.x; position.y=mStartPosition.y; position.z=mStartPosition.z;
}

// Native world+0 is the existing Attrib::Gen::world subobject, used by6343C6.
const Attrib::Gen::world& WWorld::GetAttributes() const { return fAttributes; }
static_assert(sizeof(WWorld)==36,"Native complete WWorld extent");

bChunkLoader bChunkLoaderWGrid(0x0003B800u, LoaderCarpWGrid, UnloaderCarpWGrid);
