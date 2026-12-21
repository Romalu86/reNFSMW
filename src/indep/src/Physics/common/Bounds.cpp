#include "../Bounds.h"
#include "../behaviors/RigidBody.h"
#include "../../../bware/inc/bList.hpp"
#include "../../../bware/inc/bChunk.hpp"
#include "../../../libs/support/utility/FastMem.h"
#include "../../../libs/support/utility/UStandard.h"
#include <algorithm>
#include <new>

void CollisionGeometry::Bounds::GetTransform(UMath::Matrix4& to) const
{
    UMath::Quaternion orientation;
    GetOrientation(orientation);
    UMath::QuaternionToMatrix4(orientation,to);
    UMath::Vector3 position;
    GetPosition(position);
    { const UMath::Vector4 value = {position.x,position.y,position.z,1.0f}; to.v3 = value; }
}

struct _type_CollisionBoundsTable;
namespace CollisionGeometry {
// Original Bounds.cpp local class013BB390 and nested Table013BB384.
// Native geometry is28 bytes: node8, chunk4, original vector16.
class BoundsPack : public bTNode<BoundsPack> {
public:
    struct Pair {
        UCrc32 Name;
        CollisionGeometry::Collection* Collection;
        Pair(UCrc32,CollisionGeometry::Collection*);
        bool operator<(const Pair&) const;
    };
    class Table : public UTL::Std::vector<Pair,_type_CollisionBoundsTable> {
    public:
        void Add(CollisionGeometry::Collection* collection);
        CollisionGeometry::Collection* Find(UCrc32 name);
    };
    BoundsPack(bChunk*);  // Implicit cleanup, zero credit.
    static void* operator new(std::size_t);
    static void operator delete(void*,std::size_t);
    const CollisionGeometry::Collection* Find(UCrc32);
    bChunk* GetHeader() const;
private:
    bChunk* mChunk;
    Table mTable;
};
static_assert(sizeof(BoundsPack::Pair)==8,"PC named collision lookup pair");
// Exact original Bounds.cpp local type013BCE0C.
class Collections : public bTList<BoundsPack> {
public:
    // Native683550/683560 are the actual base-list construction/destruction;
    // original implicit member wrappers receive no authored-body credit.
     
    const Collection* Find(UCrc32);
    BoundsPack* Find(const bChunk*);
};
// Original file-static global01412E1C; PC0092C5B8 stores the list sentinel.
#pragma bss_seg(push, ".bss$X13")
static Collections TheCollections;
#pragma bss_seg(pop)
static_assert(sizeof(BoundsPack)==28&&sizeof(Collections)==8,"Native bounds storage");
}

float VU0_Atan2(float,float);
namespace Dynamics { namespace Articulation {
struct HJOINT__;
typedef HJOINT__* HJOINT;
enum eJointFlags { JF_NONE=0,JF_IMMOBILE_MALE=1,JF_IMMOBILE_FEMALE=2 };
enum eConstraint { PRISMATIC=0,HYPERBOLIC=1,CONICAL=2 };
HJOINT Create(IEntity*,const UMath::Vector3&,IEntity*,const UMath::Vector3&,eJointFlags);
void Constrain(HJOINT,IEntity*,const UMath::Matrix4&,float,float,const UMath::Vector3&,eConstraint);
} }

// Native006718F0..00672041. Original Bounds.cpp own definition013BD5BC.
bool CollisionGeometry::CreateJoint(IBoundable* ifemale,UCrc32 femalenode_name,
    IBoundable* imale,UCrc32 malenode_name,UMath::Vector3* out_female,
    UMath::Vector3* out_male,unsigned int joint_flags)
{
    const Bounds* female_node=ifemale->GetGeometryNode();
    const Bounds* male_node=imale->GetGeometryNode();
    if(!female_node||!male_node) return false;
    IDynamicsEntity* female=ifemale->PcQueryInterface<IDynamicsEntity>();
    if(!female) return false;
    IDynamicsEntity* male=imale->PcQueryInterface<IDynamicsEntity>();
    if(!male) return false;
    const Bounds* male_connector=0;
    for(unsigned int i=0;i<male_node->fNumChildren;++i)
    {
        const Bounds* b=male_node->GetChild(i);
        if(b->fNameHash.GetValue()==malenode_name.GetValue()&&(b->fFlags&kBounds_Joint_Male))
        {
            male_connector=b;
            break;
        }
    }
    if(!male_connector) return false;
    const Bounds* female_connector=0;
    for(unsigned int i=0;i<female_node->fNumChildren;++i)
    {
        const Bounds* b=female_node->GetChild(i);
        if(b->fNameHash.GetValue()==femalenode_name.GetValue()&&(b->fFlags&kBounds_Joint_Female))
        {
            female_connector=b;
            break;
        }
    }
    if(!female_connector) return false;
    UMath::Vector3 lever_male,lever_female;
    male_connector->GetPosition(lever_male);
    female_connector->GetPosition(lever_female);
    if(out_female) *out_female=lever_female;
    if(out_male) *out_male=lever_male;
    Dynamics::Articulation::HJOINT hjoint=Dynamics::Articulation::Create(
        female,lever_female,male,lever_male,
        static_cast<Dynamics::Articulation::eJointFlags>(joint_flags));
    if(!hjoint) return false;
    // Original function-local static at native0092C718; every call resets it.
    static UMath::Matrix4 fix;
    { const UMath::Vector4 value = {1.0f,0.0f,0.0f,0.0f}; fix.v0 = value; }
    { const UMath::Vector4 value = {0.0f,0.0f,-1.0f,0.0f}; fix.v1 = value; }
    { const UMath::Vector4 value = {0.0f,1.0f,0.0f,0.0f}; fix.v2 = value; }
    { const UMath::Vector4 value = {0.0f,0.0f,0.0f,1.0f}; fix.v3 = value; }
    for(unsigned int i=0;i<female_connector->fNumChildren;++i)
    {
        const Bounds* constraint=female_connector->GetChild(i);
        if(!(constraint->fFlags&(kBounds_Constraint_Conical|kBounds_Constraint_Prismatic))) continue;
        const Bounds* post=0;
        for(unsigned int j=0;j<male_connector->fNumChildren;++j)
        {
            const Bounds* b=male_connector->GetChild(j);
            if((b->fFlags&kBounds_Male_Post)&&b->fNameHash.GetValue()==constraint->fNameHash.GetValue())
            {
                post=b;
                break;
            }
        }
        if(!post) continue;
        UMath::Vector3 constraint_dim,post_dim;
        UMath::Vector4 constraint_orientation,female_connector_orientation;
        UMath::Vector4 post_orientation,male_connector_orientation,q;
        UMath::Matrix4 constraint_mat,post_mat;
        constraint->GetHalfDimensions(constraint_dim);
        constraint->GetOrientation(constraint_orientation);
        female_connector->GetOrientation(female_connector_orientation);
        PcMultiplyUMathQuaternionsReversedSequential(constraint_orientation,female_connector_orientation,q);
        VU0_quattom4(q,constraint_mat);
        VU0_MATRIX4_mult(fix,constraint_mat,constraint_mat);
        post->GetHalfDimensions(post_dim);
        post->GetOrientation(post_orientation);
        male_connector->GetOrientation(male_connector_orientation);
        PcMultiplyUMathQuaternionsReversedSequential(post_orientation,male_connector_orientation,q);
        VU0_quattom4(q,post_mat);
        VU0_MATRIX4_mult(fix,post_mat,post_mat);
        const long double postLength=(post_dim.y)+post_dim.y;
        UMath::Vector3 postArm;
        postArm.x=static_cast<float>((post_mat.v2.x)*postLength);
        postArm.y=static_cast<float>((post_mat.v2.y)*postLength);
        postArm.z=static_cast<float>((post_mat.v2.z)*postLength);
        const float angle=static_cast<float>(static_cast<long double>(VU0_Atan2(
            constraint_dim.x,static_cast<float>((constraint_dim.y)+constraint_dim.y)))*360.0f);
        if(constraint->fFlags&kBounds_Constraint_Conical)
            Dynamics::Articulation::Constrain(hjoint,female,constraint_mat,angle,angle,postArm,Dynamics::Articulation::CONICAL);
        else if(constraint->fFlags&kBounds_Constraint_Prismatic)
            Dynamics::Articulation::Constrain(hjoint,female,constraint_mat,angle,angle,postArm,Dynamics::Articulation::PRISMATIC);
    }
    return true;
}



const CollisionGeometry::Bounds* CollisionGeometry::Collection::GetChild(const Bounds* parent,UCrc32 name) const
{
    int first=parent->fChildIndex;
    if (first<0) return 0;
    int count=parent->fNumChildren;
    if (count<=0) return 0;
    const Bounds* bnds=GetBounds()+first;
    for (int idx=0;idx<count;++idx,++bnds)
        if (bnds->fNameHash.GetValue()==name.GetValue()) return bnds;
    return 0;
}


const CollisionGeometry::Bounds* CollisionGeometry::Collection::GetChild(const Bounds* parent,unsigned int idx) const
{
    if (idx>=parent->fNumChildren) return 0;
    int first=parent->fChildIndex;
    if (first<0) return 0;
    return GetBounds()+first+idx;
}


const CollisionGeometry::PCloud* CollisionGeometry::Collection::GetPointCloud(const Bounds* parent) const
{
    const int count=GetPCHeader()->fNumPClouds;
    if (count>0 && parent->fPCloudIndex>=0)
    {
        const PCloud* pcloud=GetPCloud();
        for (int i=0;i<count;++i) {
            if (i==parent->fPCloudIndex) return pcloud;
            pcloud=reinterpret_cast<const PCloud*>(pcloud->fPList+pcloud->fNumVerts);
        }
    }
    return 0;
}


const CollisionGeometry::Bounds* CollisionGeometry::Collection::GetBounds(UCrc32 hash_name) const
{
    if (hash_name.GetValue()!=UCrc32::kNull.GetValue())
    {
        int count=fNumBounds;
        for (int i=0;i<count;++i)
            if (GetBounds()[i].fNameHash.GetValue()==hash_name.GetValue()) return GetBounds()+i;
    }
    return 0;
}


void CollisionGeometry::Collection::Init()
{
    if (!fIsResolved) {
        for (int i=0;i<fNumBounds;++i) {}
        PCloud* pcloud=GetPCloud();
        for (int i=0;i<GetPCHeader()->fNumPClouds;++i) {
            pcloud->fPList=reinterpret_cast<UMath::Vector4*>(pcloud+1);
            pcloud=reinterpret_cast<PCloud*>(pcloud->fPList+pcloud->fNumVerts);
        }
        fIsResolved=1;
    } else {
        PCloud* pcloud=GetPCloud();
        for (int i=0;i<GetPCHeader()->fNumPClouds;++i) {
            pcloud->fPList=reinterpret_cast<UMath::Vector4*>(pcloud+1);
            pcloud=reinterpret_cast<PCloud*>(pcloud->fPList+pcloud->fNumVerts);
        }
    }
    for (int i=0;i<fNumBounds;++i) GetBounds()[i].fCollection=this;
}


bool CollisionGeometry::Collection::AddTo(IBoundable* irbc,const Bounds* root,const SimSurface& defsurface,bool parsechildren) const
{
    bool added=false;
    if (!root) return false;
    if (parsechildren && root->fNumChildren) {
        for (unsigned int i=0;i<root->fNumChildren;++i) {
            if (AddNode(irbc,GetChild(root,i),defsurface,true)) added=true;
        }
        if (added) return added;
    }
    if (AddNode(irbc,root,defsurface,false)) return true;
    return added;
}

// Native0066A890..0066AC4E. The original local mesh scratch array has16
// vertices; the native loop uses the serialized count without adding a clamp.
bool CollisionGeometry::Collection::AddNode(IBoundable* iboundable,
    const Bounds* geom,const SimSurface& defsurface,bool ischild) const
{
    bool result=false;
    UMath::Vector3 offset,dim;
    UMath::Vector4 orientation;
    geom->GetHalfDimensions(dim);
    geom->GetPosition(offset);
    geom->GetOrientation(orientation);
    UMath::Matrix4 invmat=UMath::Matrix4::kIdentity;
    SimSurface surface(defsurface);
    if(geom->fSurface.GetValue())
    {
        surface=SimSurface(SimSurface::Lookup(geom->fSurface));
        if(surface.GetConstCollection()==SimSurface::kNull.GetConstCollection())
            surface=defsurface;
    }
    if(ischild==true)
    {
        if(geom->fFlags&kBounds_Internal) return false;
    }
    else if(ischild==false)
    {
        VU0_quattom4(orientation,invmat);
        { const UMath::Vector4 value = {offset.x,offset.y,offset.z,1.0f}; invmat.v3 = value; }
        ::OrthoInverse(invmat);
        offset=UMath::Vector3::kZero;
        orientation=UMath::Vector4::kIdentity;
    }
    if(geom->fFlags&(kBounds_PrimVsWorld|kBounds_PrimVsObjects|kBounds_PrimVsGround))
    {
        if(iboundable->AddCollisionPrimitive(geom->fNameHash,dim,geom->fRadius,
            offset,surface,orientation,static_cast<BoundFlags>(geom->fFlags)))
            result=true;
    }
    if(geom->fFlags&kBounds_MeshVsGround)
    {
        const PCloud* pcloud=GetPointCloud(geom);
        if(pcloud&&pcloud->fNumVerts>0)
        {
            if(!ischild)
            {
                UMath::Vector4 tmp[16];
                for(int i=0;i<pcloud->fNumVerts;++i)
                {
                    UMath::Vector4 in=pcloud->fPList[i];
                    in.w=1.0f;
                    PcTransformVector4ByMatrix4(in,invmat,tmp[i]);
                }
                iboundable->AddCollisionMesh(geom->fNameHash,tmp,
                    static_cast<unsigned int>(pcloud->fNumVerts),surface,
                    static_cast<BoundFlags>(geom->fFlags),false);
            }
            else
                iboundable->AddCollisionMesh(geom->fNameHash,pcloud->fPList,
                    static_cast<unsigned int>(pcloud->fNumVerts),surface,
                    static_cast<BoundFlags>(geom->fFlags),true);
            result=true;
        }
    }
    return result;
}


const CollisionGeometry::Collection* CollisionGeometry::Lookup(UCrc32 object_name_hash)
{
    return TheCollections.Find(object_name_hash);
}


inline void* CollisionGeometry::BoundsPack::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}


void CollisionGeometry::BoundsPack::operator delete(void* memory,std::size_t size)
{
    if (memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0);
}


inline bChunk* CollisionGeometry::BoundsPack::GetHeader() const
{
    return mChunk;
}


inline CollisionGeometry::BoundsPack::Pair::Pair(UCrc32 name,CollisionGeometry::Collection* collection)
    : Name(name),Collection(collection)
{
}


CollisionGeometry::BoundsPack* CollisionGeometry::Collections::Find(const bChunk* header)
{
    for (BoundsPack* bp=GetHead();bp!=EndOfList();bp=bp->GetNext())
        if (bp->GetHeader()==header) return bp;
    return 0;
}


const CollisionGeometry::Collection* CollisionGeometry::Collections::Find(UCrc32 name)
{
    for (BoundsPack* bp=GetHead();bp!=EndOfList();bp=bp->GetNext()) {
        const Collection* col=bp->Find(name);
        if (col) return col;
    }
    return 0;
}

bool CollisionGeometry::BoundsPack::Pair::operator<(const Pair& other) const
{
    return Name.GetValue()<other.Name.GetValue();
}

CollisionGeometry::Collection* CollisionGeometry::BoundsPack::Table::Find(UCrc32 name)
{
    iterator found=std::lower_bound(begin(),end(),Pair(name,0));
    if(found!=end()&&found->Name.GetValue()==name.GetValue()) return found->Collection;
    return 0;
}

void CollisionGeometry::BoundsPack::Table::Add(CollisionGeometry::Collection* collection)
{
    Pair pair(collection->GetObjectName(),collection);
    insert(std::upper_bound(begin(),end(),pair),pair);
}

const CollisionGeometry::Collection* CollisionGeometry::BoundsPack::Find(UCrc32 name)
{
    return mTable.Find(name);
}

CollisionGeometry::BoundsPack::BoundsPack(bChunk* pack) : mChunk(pack)
{
    bChunk* last_chunk=pack->GetLastChunk();
    unsigned int count=0;
    for(bChunk* chunk=pack->GetFirstChunk();chunk<last_chunk;chunk=chunk->GetNext()) ++count;
    mTable.reserve(count);
    for(bChunk* chunk=pack->GetFirstChunk();chunk<last_chunk;chunk=chunk->GetNext())
    {
        CollisionGeometry::Collection* collection=reinterpret_cast<CollisionGeometry::Collection*>(chunk->GetAlignedData(16));
        if(!mTable.Find(collection->GetObjectName()))
        {
            collection->Init();
            mTable.Add(collection);
        }
    }
}

int LoaderBounds(bChunk* chunk)
{
    if(chunk->GetID()!=0x8003B900u) return 0;
    CollisionGeometry::BoundsPack* pack=new CollisionGeometry::BoundsPack(chunk);
    CollisionGeometry::TheCollections.AddHead(pack);
    return 1;
}

int UnloaderBounds(bChunk* chunk)
{
    if(chunk->GetID()!=0x8003B900u) return 0;
    CollisionGeometry::BoundsPack* pack=CollisionGeometry::TheCollections.Find(chunk);
    if(pack)
    {
        pack->Remove();
        delete pack;
    }
    return 1;
}
