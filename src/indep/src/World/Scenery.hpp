#pragma once
#include "../Identifiers/WorldFlags.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "../../libs/support/utility/UCrc.h"

enum SceneryDetailLevel
{
    SCENERY_DETAIL_NONE=-1,SCENERY_DETAIL_HIGH=0,SCENERY_DETAIL_MEDIUM=1,
    SCENERY_DETAIL_LOW=2,SCENERY_DETAIL_REFLECTION=3,NUM_SCENERY_DETAIL_LEVELS=4
};
extern SceneryDetailLevel ForceAllSceneryDetailLevels;

enum ePrecullerMode
{
    PRECULLER_MODE_OFF=0,PRECULLER_MODE_ON=1,
    PRECULLER_MODE_BLINKING=2,PRECULLER_MODE_HIGH_SPEED=3
};
extern ePrecullerMode PrecullerMode;

class eModel;
struct ModelHeirarchy
{
    enum Flags { F_INTERNAL=1 };
    struct Node
    {
        UCrc32 mNodeName;
        unsigned int mModelHash;
        eModel* mModel;
        unsigned char mFlags,mParent,mNumChildren,mChildIndex;
    };
    unsigned int mNameHash;
    unsigned char mNumNodes,mFlags;
    unsigned short pad;
    const Node* GetNodes() const { return reinterpret_cast<const Node*>(this+1); }
    Node* GetNodes();
    unsigned int GetSize() const;
};

struct SceneryCullInfo;
struct SceneryTreeNode;
class tPrecullerInfo
{

    unsigned char VisibilityBits[128];
public:
    int IsNotVisible(int section);
    int IsVisible(int section);
};
struct ScenerySectionHeader;

struct SceneryInfo
{
    char DebugName[24];
    unsigned int NameHash[4];
    eModel* pModel[4];
    float Radius;
    unsigned int MeshChecksum,mHeirarchyNameHash;
    ModelHeirarchy* mHeirarchy;
};

struct SceneryBoundingBox
{
    float BBoxMin[3],BBoxMax[3];
    void GetBBox(bVector3* minimum,bVector3* maximum);
    void SetBBox(const bVector3* minimum,const bVector3* maximum);
};
struct SceneryTreeNode : public SceneryBoundingBox
{
    short NumChildren;
    short ChildCodes[5];
};
struct SceneryInstance : public SceneryBoundingBox
{
    unsigned int ExcludeFlags;
    int PrecullerInfoIndex;
    float Position[3];
    short Rotation[9],SceneryInfoNumber;

    void GetRotation(bMatrix4* matrix)
    {
        matrix->v0.x=Rotation[0]*0.0001220703125f;
        matrix->v0.y=Rotation[1]*0.0001220703125f;
        matrix->v0.z=Rotation[2]*0.0001220703125f;
        matrix->v0.w=0.0f;
        matrix->v1.x=Rotation[3]*0.0001220703125f;
        matrix->v1.y=Rotation[4]*0.0001220703125f;
        matrix->v1.z=Rotation[5]*0.0001220703125f;
        matrix->v1.w=0.0f;
        matrix->v2.x=Rotation[6]*0.0001220703125f;
        matrix->v2.y=Rotation[7]*0.0001220703125f;
        matrix->v2.z=Rotation[8]*0.0001220703125f;
        matrix->v2.w=0.0f;
    }
    bVector3* GetPosition();
    void GetPosition(bVector4* position);
    void GetMatrix(bMatrix4* matrix);

    void SetMatrix(const bMatrix4* matrix)
    {
        Rotation[0]=static_cast<short>(matrix->v0.x*8192.0f);
        Rotation[1]=static_cast<short>(matrix->v0.y*8192.0f);
        Rotation[2]=static_cast<short>(matrix->v0.z*8192.0f);
        Rotation[3]=static_cast<short>(matrix->v1.x*8192.0f);
        Rotation[4]=static_cast<short>(matrix->v1.y*8192.0f);
        Rotation[5]=static_cast<short>(matrix->v1.z*8192.0f);
        Rotation[6]=static_cast<short>(matrix->v2.x*8192.0f);
        Rotation[7]=static_cast<short>(matrix->v2.y*8192.0f);
        Rotation[8]=static_cast<short>(matrix->v2.z*8192.0f);
        Position[0]=matrix->v3.x;Position[1]=matrix->v3.y;Position[2]=matrix->v3.z;
    }
};
struct SceneryOverrideInfo
{
    short SectionNumber,InstanceNumber;
    unsigned short ExcludeFlags;
    void AssignOverrides(ScenerySectionHeader* section_header);
    void AssignOverrides();
    void SetExcludeFlags(unsigned short exclude_flag_mask,unsigned short exclude_flag_override);
    void EnableRendering();
    void DisableRendering();
};
struct SceneryGroup : public bTNode<SceneryGroup>
{
    unsigned int NameHash;
    short GroupNumber,NumObjects;
    signed char BarrierFlag,DriveThroughBarrierFlag;
    short Pad2;
    unsigned short OverrideInfoNumbers[16384];

    int GetMemoryImageSize() { return (NumObjects*2+23)&~3; }

    int GetNumObjects() { return NumObjects; }
    int GetOverrideInfoNumber(int index);
    SceneryOverrideInfo* GetOverrideInfo(int index);
    void EnableRendering(bool flip);
    void DisableRendering();
};
struct ScenerySectionHeader : public bTNode<ScenerySectionHeader>
{
    static float mLodLevelDistance[3];
    int ChunksLoaded,SectionNumber,NumPolygonsInMemory,NumPolygonsInWorld;
    SceneryInfo* pSceneryInfo;
    int NumSceneryInfo;
    SceneryInstance* pSceneryInstance;
    int NumSceneryInstances;
    SceneryTreeNode* SceneryTreeNodeTable;
    int NumSceneryTreeNodes;
    tPrecullerInfo* PrecullerInfoTable;
    int NumPrecullerInfos,ViewsVisibleThisFrame;
    int IsVisible(SceneryCullInfo* scenery_cull_info);
    void DrawAScenery(int scenery_instance_number, SceneryCullInfo* scenery_cull_info, int visibility_state);
    void CullBruteForce(SceneryCullInfo* scenery_cull_info);
    void TreeCull(SceneryCullInfo* scenery_cull_info);
    SceneryInfo* GetSceneryInfo(int index);
    int GetSceneryInstanceNumber(SceneryInstance* instance);
    tPrecullerInfo* GetPrecullerInfo(int index);
};
extern bTList<SceneryGroup> SceneryGroupList;
extern bTList<ScenerySectionHeader> ScenerySectionHeaderList;
extern signed char SceneryGroupEnabledTable[4096];
extern SceneryOverrideInfo* SceneryOverrideInfoTable;
extern int NumSceneryOverrideInfos;
extern unsigned short SceneryOverrideHashTable[257];

inline void SceneryGroup::EnableRendering(bool flip)
{
    unsigned short flags=flip?SCENERY_OVERRIDE_FLIP_INT:0;
    for(int i=0;i<NumObjects;++i)
    {
        SceneryOverrideInfo* info=SceneryOverrideInfoTable+OverrideInfoNumbers[i];
        info->ExcludeFlags=static_cast<unsigned short>((info->ExcludeFlags&SCENERY_OVERRIDE_CLEAR_HIDDEN_AND_FLIP)|flags);
        info->AssignOverrides();
    }
}

inline void SceneryGroup::DisableRendering()
{
    for(int i=0;i<NumObjects;++i)
    {
        SceneryOverrideInfo* info=SceneryOverrideInfoTable+OverrideInfoNumbers[i];
        info->ExcludeFlags|=SCENERY_OVERRIDE_HIDDEN_INT;
        info->AssignOverrides();
    }
}

void BuildSceneryOverrideHashTable();
SceneryOverrideInfo* FindSceneryOverrideInfo(short section,short instance);
SceneryOverrideInfo* GetSceneryOverrideInfo(int index);
SceneryGroup* FindSceneryGroup(unsigned int hash);
void EnableSceneryGroup(unsigned int hash,bool flip);
void DisableSceneryGroup(unsigned int hash);
void DisableAllSceneryGroups();
int LoaderSceneryGroup(bChunk* chunk);
int UnloaderSceneryGroup(bChunk* chunk);
ScenerySectionHeader* GetScenerySectionHeader(int section);
SceneryInfo* FindSceneryInfo(unsigned int hash);
char* GetSceneryInfoName(SceneryInfo* info);
SceneryInstance* FindSceneryInstance(unsigned int hash);
SceneryInstance* FindSceneryInstance(int section,int instance);
int IsInTable(short* table,int count,int value);
int ToggleIsInTable(short* table,int count,int capacity,int value);

inline void SceneryOverrideInfo::EnableRendering()
{
    SetExcludeFlags(SCENERY_OVERRIDE_CLEAR_HIDDEN,0);
}

inline void SceneryOverrideInfo::DisableRendering()
{
    SetExcludeFlags(SCENERY_OVERRIDE_PRESERVE_FLAGS,SCENERY_OVERRIDE_HIDDEN);
}

inline void SceneryBoundingBox::GetBBox(bVector3* minimum, bVector3* maximum)
{
    float pcZ = BBoxMin[2], pcY = BBoxMin[1], pcX = BBoxMin[0];
    minimum->x = pcX;
    minimum->y = pcY;
    minimum->z = pcZ;
    pcZ = BBoxMax[2]; pcY = BBoxMax[1]; pcX = BBoxMax[0];
    maximum->x = pcX;
    maximum->y = pcY;
    maximum->z = pcZ;
}

inline bVector3* SceneryInstance::GetPosition()
{
    return reinterpret_cast<bVector3*>(Position);
}

inline void SceneryInstance::GetPosition(bVector4* position)
{
    const float pcX = Position[0], pcY = Position[1], pcZ = Position[2];
    position->x = pcX;
    position->y = pcY;
    position->w = 1.0f;
    position->z = pcZ;
}

inline void SceneryInstance::GetMatrix(bMatrix4* matrix)
{
    GetRotation(matrix);
    GetPosition(&matrix->v3);
}

inline SceneryInfo* ScenerySectionHeader::GetSceneryInfo(int index)
{
    return pSceneryInfo + index;
}

inline int ScenerySectionHeader::GetSceneryInstanceNumber(SceneryInstance* instance)
{
    return static_cast<int>(instance - pSceneryInstance);
}

inline tPrecullerInfo* ScenerySectionHeader::GetPrecullerInfo(int index)
{
    return PrecullerInfoTable + index;
}

inline int tPrecullerInfo::IsNotVisible(int section)
{
    return VisibilityBits[section >> 3] & (1u << (static_cast<unsigned int>(section) & 7u));
}

inline int tPrecullerInfo::IsVisible(int section)
{
    return (VisibilityBits[section >> 3] & (1u << (static_cast<unsigned int>(section) & 7u))) == 0;
}

ModelHeirarchy* FindSceneryHeirarchyByName(unsigned int name_hash);
int LoaderScenery(bChunk* chunk);
int UnloaderScenery(bChunk* chunk);

class eView;
struct SceneryDrawInfo
{
    eModel* pModel;
    bMatrix4* pMatrix;
    SceneryInstance* SceneryInst;
};
struct SceneryCullInfo
{
    bMatrix4 FacadeMatrix, ClipMatrix;
    eView* pView;
    int ExcludeFlags;
    SceneryDrawInfo* pFirstDrawInfo;
    SceneryDrawInfo* pCurrentDrawInfo;
    SceneryDrawInfo* pTopDrawInfo;
    __declspec(align(16)) bVector3 Position;
    bVector3 Direction;
    float H;
    int PrecullerSectionNumber;
};
struct GrandSceneryCullInfo
{
    SceneryCullInfo SceneryCullInfos[12];
    int NumCullInfos;
    SceneryDrawInfo* pFirstDrawInfo;
    SceneryDrawInfo* pCurrentDrawInfo;
    SceneryDrawInfo* pTopDrawInfo;
    static SceneryDrawInfo SceneryDrawInfoTable[];
    int WhatSectionsShouldWeDraw(short* sections, int maximum, SceneryCullInfo* scenery_cull_info);
    void CullView(SceneryCullInfo* scenery_cull_info);
    void DoCulling();
    void StuffScenery(eView* view, int stuff_flags);
    void CallbackScenery(eView* view,void (*callback)(SceneryDrawInfo*));
};

struct VisibleSectionBoundary;
bMatrix4* PcAllocateSceneryMatrices(int pcCount);
int PcSceneryProjectedSize(const SceneryCullInfo* pcCull, const bVector3* pcPosition,
                             float pcRadius, float* pcDistance);
void RenderVisibleSectionBoundary(VisibleSectionBoundary* boundary, eView* view);
void RenderVisibleZones(eView* view);
