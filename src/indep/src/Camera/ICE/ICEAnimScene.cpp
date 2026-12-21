#include "../../../bware/inc/bware.hpp"
#include "../../animation/AnimDirectory.hpp"
#include "../../animation/AnimScene.hpp"
#include "../../interfaces/simactivities/INIS.h"
namespace ICE {
unsigned int GetSceneCount()
{
    return TheAnimDirectory?TheAnimDirectory->GetSceneCount():0;
}
unsigned int GetSceneHash(unsigned int slot)
{
    if (!TheAnimDirectory || slot>=TheAnimDirectory->GetSceneCount()) return 0;
    AnimSceneLoadInfo anim_scene_load_info;
    TheAnimDirectory->GetSceneLoadInfo(slot,anim_scene_load_info);
    return anim_scene_load_info.mAnimSceneHash;
}
void GetNameOfSceneHash(unsigned int hash,char* buffer)
{
    buffer[0]=0;
    if (TheAnimDirectory) TheAnimDirectory->GetNameOfSceneHash(hash,buffer);
}
}


namespace ICE {
ICEScene* FindAnimScene()
{
    INIS* activity=INIS::Get();
    return activity?activity->GetScene():0;
}
}

namespace ICE {
void FireEventTag(int key)
{
    if(INIS* activity=INIS::Get()) {
        char tagName[64];
        bSPrintf(tagName,"ICECut%d",key);
        activity->FireEventTag(tagName);
    }
}
}
