#pragma once
#include "../camera/Camera.hpp"

class eView;

class eEnvMap
{
public:
    eView* Views[6];
    Camera Cameras[6];
    void UpdateCameras(bVector3* viewer_world_position,bVector3* envmap_world_position);
};
extern eEnvMap TheOnlyEnvMap;
eEnvMap* eGetEnvMap();
