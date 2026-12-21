#include "DebugWorld.h"
#include "../../bware/inc/SpeedScript.hpp"
#include "../../bware/inc/bware.hpp"
#include "../misc/bFile.hpp"
#include <cstring>
#include "TrackInfo.hpp"
#include "../interfaces/simables/IVehicle.h"
#include "../interfaces/simables/ICollisionBody.h"
#include "../Sim/Simulation.h"

DebugWorld* DebugWorld::mThis=0;
bool DebugWorld::mOnOff=false;
int SaveHotPosition;
int JumpToHotPosition;
void bRefreshTweaker();

// Original type017EBBA8: Position0, Angle10, Speed14. The native stack
// alignment and array stride32 retain natural trailing alignment, no fields.
struct __declspec(align(16)) SavedHotPosition
{
    bVector3 Position;
    unsigned short Angle;
    float Speed;
};

// PC 00741ED0 | PS2 Init__10DebugWorld
void DebugWorld::Init()
{
    if(!mThis)mThis=new(__FILE__,__LINE__) DebugWorld;
}

// PC 0074D670 | PS2 DeInit__10DebugWorld
void DebugWorld::DeInit()
{
    if(mThis)
    {
        delete mThis;
        mThis=0;
    }
}

// PC 00736390 | PS2 __10DebugWorld
DebugWorld::DebugWorld()
{
    mOnOff=true;
}

// PC 007363A0 | PS2 _$_10DebugWorld
DebugWorld::~DebugWorld()
{
    mOnOff=false;
}

// PC 00759070 | PS2 Service__10DebugWorld
void DebugWorld::Service()
{
    HandleSaveHotPosition();
    HandleJumpToHotPosition();
}

// PC 007363C0 | PS2 ReadHotPositionScript__FPCcP16SavedHotPositioni
#pragma optimize("y", off)
int ReadHotPositionScript(const char* filename,SavedHotPosition* hot_positions,int max_hot_positions)
{
    std::memset(hot_positions,0,static_cast<unsigned int>(max_hot_positions)*sizeof(SavedHotPosition));
    int num_hot_positions=0;
    if(bFileExists(filename))
    {
        SpeedScript script(filename,1);
        while(num_hot_positions<max_hot_positions && script.GetNextCommand("HOTPOSITION:"))
        {
            bVector3 position=script.GetNextArgumentVector3();
            hot_positions[num_hot_positions].Position.x=position.x;
            hot_positions[num_hot_positions].Position.y=position.y;
            hot_positions[num_hot_positions].Position.z=position.z;
            script.GetNextArgumentString();
            hot_positions[num_hot_positions].Angle=static_cast<unsigned short>(script.GetNextArgumentShort());
            hot_positions[num_hot_positions].Speed=0.0f;
            if(script.IsAnotherArgument())
            {
                script.GetNextArgumentString();
                hot_positions[num_hot_positions].Speed=script.GetNextArgumentFloat();
            }
            ++num_hot_positions;
        }
    }
    return num_hot_positions;
}
#pragma optimize("", on)

// PC 00736500 | PS2 SaveHotPositionScript__FPCcP16SavedHotPositioni
void SaveHotPositionScript(const char* filename,SavedHotPosition* hot_positions,int num_hot_positions)
{
    bFile* file=bOpen(filename,6,1);
    if(file)
    {
        bFPrintf(file,"//\r\n// HotPosition - %s\r\n//\r\n\r\n",filename);
        for(int n=0;n<num_hot_positions;++n)
        {
            SavedHotPosition* hot_position=&hot_positions[n];
            bFPrintf(file,"HOTPOSITION: %8.2f,%8.2f,%8.2f  Angle = 0x%04x  Speed = %.2f\r\n",
                hot_position->Position.x,hot_position->Position.y,hot_position->Position.z,
                static_cast<unsigned int>(hot_position->Angle),hot_position->Speed);
        }
        bClose(file);
    }
}

void DebugWorld::HandleSaveHotPosition()
{
    if (!SaveHotPosition) return;
    IVehicle* vehicle=IVehicle::First(VEHICLE_PLAYERS);
    if (!vehicle) return;
    ICollisionBody* body=vehicle->PcQueryInterface<ICollisionBody>();
    if (!body) return;
    char filename[64];
    bSPrintf(filename,"TRACKS\\HotPosition%s.HOT",TrackInfo::LoadedTrackInfo->RegionName);
    SavedHotPosition positions[5];
    int count=ReadHotPositionScript(filename,positions,5);
    if (SaveHotPosition>5) SaveHotPosition=5;
    if (SaveHotPosition>count) count=SaveHotPosition;
    SavedHotPosition& saved=positions[SaveHotPosition-1];
    const UMath::Vector3& direction=body->GetForwardVector();
    saved.Angle=bATan(direction.z,-direction.x);
    const UMath::Vector3& point=vehicle->GetPosition();
    saved.Position.x=point.z;
    saved.Position.y=-point.x;
    saved.Position.z=point.y;
    saved.Speed=vehicle->GetSpeed();
    SaveHotPositionScript(filename,positions,count);
    SaveHotPosition=0;
    bRefreshTweaker();
}

void DebugWorld::HandleJumpToHotPosition()
{
    if (!JumpToHotPosition) return;
    IVehicle* vehicle=IVehicle::First(VEHICLE_PLAYERS);
    if (!vehicle) return;
    char filename[64];
    bSPrintf(filename,"TRACKS\\HotPosition%s.HOT",TrackInfo::LoadedTrackInfo->RegionName);
    SavedHotPosition positions[5];
    const int count=ReadHotPositionScript(filename,positions,5);
    if (JumpToHotPosition<=count) {
        const SavedHotPosition& saved=positions[JumpToHotPosition-1];
        const UMath::Vector3 position={-saved.Position.y,saved.Position.z,saved.Position.x};
        const float sine=bSin(saved.Angle);
        const float cosine=bCos(saved.Angle);
        const UMath::Vector3 direction={-sine,0.0f,cosine};
        vehicle->SetVehicleOnGround(position,direction);
        Sim::SetStream(position,true);
        vehicle->SetSpeed(saved.Speed);
    }
    JumpToHotPosition=0;
    bRefreshTweaker();
}
