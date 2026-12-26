#include "../../indep/src/Camera/CameraAI.hpp"

void CameraAI::StartCinematicSlowdown(EVIEW_ID viewID,float seconds)
{
    for (Director** director=Director::GetList().begin();director!=Director::GetList().end();++director) {
        if ((*director)->GetViewID()!=viewID) continue;
        Action* action=(*director)->GetAction();
        if (!action) continue;
        Attrib::StringKey drive("CDActionDrive");
        if (action->GetName().mHash64==drive.mHash64) (*director)->SetCinematicSlowdown(seconds);
    }
}
