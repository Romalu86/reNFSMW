#pragma once
#include "../camera/Camera.hpp"

class eView;
// Original eEnvMap declaration, raw FDR11 00C721F4. Native getter6BD610
// returns the object at982D60; CRT888AF0 constructs Cameras at+32 with
// six704-byte elements. The eight intervening bytes are natural alignment.
class eEnvMap
{
public:
    eView* Views[6];
    Camera Cameras[6];
    void UpdateCameras(bVector3* viewer_world_position,bVector3* envmap_world_position);
};
extern eEnvMap TheOnlyEnvMap;
eEnvMap* eGetEnvMap();
static_assert(sizeof(Camera)==704,"Native environment camera stride");
static_assert(sizeof(eEnvMap)==4256,"Native environment-map object geometry");
