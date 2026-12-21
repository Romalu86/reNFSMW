#include "../RenderConn.h"
#include "../../world/VehicleRenderConn.h"
#include "../../ecstasy/EmitterSystem.h"

void SmackableRender_Init();
void SmackableRender_Shutdown();
void SmackableRender_Service(float dT);
void CarRender_Service(float dT);

// Original declaration used by this consumer. Full class ABI/header placement
// remains pending; this file does not create or inspect animation objects.
class CAnimPlayer
{
public:
    void UpdateTime(float timeStep);
};
extern CAnimPlayer TheAnimPlayer;

void RenderConn::InitServices()
{
    SmackableRender_Init();
}

void RenderConn::RestoreServices()
{
    SmackableRender_Shutdown();
}

void RenderConn::UpdateLoading()
{
    VehicleRenderConn::UpdateLoading();
}

void RenderConn::UpdateServices(float dT)
{
    SmackableRender_Service(dT);
    CarRender_Service(dT);
    gEmitterSystem.Update(dT);
    TheAnimPlayer.UpdateTime(dT);
}
