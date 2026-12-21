#pragma once
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/UCrc.h"
#include "../../tools/attribsys/runtime/attribsys.h"
class bHash32;
struct ModelHeirarchy;
class SceneryModel;
class SmokeableSpawner
{
    friend class SceneryModel;
public:
    static void Init();
    static const Attrib::Collection* FindAttributes(UCrc32 name);
    UCrc32 GetModelName() const;
    UCrc32 GetCollisionName() const;
    void OnMoved();
    void OnLoad(unsigned int exclude_flags,bool ignore);
    void OnUnload();
    void EndianSwap();
    const UMath::Quaternion& GetOrientation() const { return mOrientation; }
    const UMath::Vector4& GetPosition() const { return mPosition; }
    void HideInstance() const;
    void ShowInstance() const;
    bool IsInstanceVisible() const;
    bHash32 GetRenderMesh() const;
    const ModelHeirarchy* GetRenderHeirarchy() const;
    unsigned int GetUniqueID() const;
    unsigned int GetExcludeFlags() const;
private:
    UMath::Quaternion mOrientation;
    UMath::Vector4 mPosition;
    UCrc32 mModel,mCollisionName,mAttributes;
    unsigned int mSceneryOverrideInfoNumber,mUniqueID,mExcludeFlags;
    SceneryModel* mSimModel;
    unsigned int pad; // Literal original named field, not invented padding.
};
void ResetPropTimers();


inline unsigned int SmokeableSpawner::GetUniqueID() const { return mUniqueID; }

// Native inline0068156F..00681577 copies the original four-byte member.
inline UCrc32 SmokeableSpawner::GetCollisionName() const { return mCollisionName; }


inline unsigned int SmokeableSpawner::GetExcludeFlags() const { return mExcludeFlags; }
