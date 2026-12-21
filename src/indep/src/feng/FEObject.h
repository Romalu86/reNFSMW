#include "FETypes.h"
#pragma once
#include "FEList.h"
#include "FEMath.h"
#include "FEScript.h"
#include "FEMessageResponse.h"

class FEObject;
class FEObjectDestructorCallback
{
public:
    virtual void OnDestroy(FEObject* object) = 0;
};

class FEObjData
{
public:
    FEColor Col;
    FEVector3 Pivot;
    FEVector3 Pos;
    FEQuaternion Rot;
    FEVector3 Size;
};
class FEScript;
class FEMessageResponse;
class FERenderObject;

enum FEObjType
{
    FE_None = 0, FE_Image = 1, FE_String = 2, FE_Model = 3, FE_List = 4,
    FE_Group = 5, FE_CodeList = 6, FE_Movie = 7, FE_Effect = 8,
    FE_ColoredImage = 9, FE_AnimImage = 10, FE_SimpleImage = 11,
    FE_MultiImage = 12, FE_UserMin = 256
};

class FEObject : public FEMinNode
{
    friend class Minimap;
public:
    static FEObjectDestructorCallback* pDestructorCallback;
    unsigned int GUID;
    unsigned int NameHash;
    char* pName;
    FEObjType Type;
    unsigned int Flags;
    unsigned short RenderContext;
    unsigned short ResourceIndex;
    unsigned int Handle;
    unsigned int UserParam;
    unsigned char* pData;
    unsigned int DataSize;
    FEMinList Responses;
    FEMinList Scripts;
    FEScript* pCurrentScript;
    FERenderObject* Cached;

    FEObject();
    FEObject(const FEObject& object, bool copyData);
    virtual ~FEObject();
    virtual FEObject* Clone(bool copyData);
    void SetCurrentScript(FEScript* script);
    void SetScript(FEScript* script, bool force);
    void SetScript(unsigned int id, bool force);
    void SetupMoveToTracks();
    void SetPivot(const FEVector3&, bool);
    void SetPosition(const FEVector3&, bool);
    void SetRotation(const FEQuaternion&, bool);
    void SetSize(const FEVector3&, bool);
    void SetColor(const FEColor&, bool);
    unsigned int GetDataOffset(FEKeyTrack_Indices track);
    FEObjData* GetObjData() const { return reinterpret_cast<FEObjData*>(pData); }
    FEScript* GetFirstScript() const { return static_cast<FEScript*>(Scripts.GetHead()); }
    unsigned int GetNumScripts() const;
    FEScript* GetScript(unsigned int index) const;
    FEScript* FindScript(unsigned int hash) const;
    FEMessageResponse* GetFirstResponse() const { return static_cast<FEMessageResponse*>(Responses.GetHead()); }
    unsigned int GetNumResponses() const;
    FEMessageResponse* GetResponse(unsigned int index) const;
    FEMessageResponse* FindResponse(unsigned int hash) const;
    void SetDataSize(unsigned int size);
    void SetName(const char* name);
    void SetNameHash(unsigned int hash) { NameHash = hash; }
    FEObject* GetNext() const { return static_cast<FEObject*>(FEMinNode::GetNext()); }
    FEObject* GetPrev() const;
protected:
    void SetTrackValue(FEKeyTrack_Indices, const FEVector3&, bool);
    void SetTrackValue(FEKeyTrack_Indices, const FEVector2&, bool);
    void SetTrackValue(FEKeyTrack_Indices, const FEColor&, bool);
};

inline void FEObject::SetCurrentScript(FEScript* script)
{
    pCurrentScript = script;
    if (script)
        SetupMoveToTracks();
}
