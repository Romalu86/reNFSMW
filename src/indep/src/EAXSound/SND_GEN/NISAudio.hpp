#pragma once
#include "../../eaxsound/SND_GEN/FE_AEMS.h"
namespace Csis {
enum Type_SoundFX_Type { Type_SoundFX_Type_Pursbreaker=1, Type_SoundFX_Type_Crash=2, Type_SoundFX_Type_Thunder=4, Type_SoundFX_Type_engine=8, Type_SoundFX_Type_Car=16, Type_SoundFX_Type_GamePlayMoment=32, Type_SoundFX_Type_jump=64, Type_SoundFX_Type_game=128 };
enum Type_SoundFX_Param { Type_SoundFX_Param_distant=1, Type_SoundFX_Param_sweetener=2, Type_SoundFX_Param_blow=4, Type_SoundFX_Param_total=8, Type_SoundFX_Param_expl_gas_station=16, Type_SoundFX_Param_truck_jackknife=32, Type_SoundFX_Param_boatfall=64, Type_SoundFX_Param_trck_log_dump=128, Type_SoundFX_Param_stripmall=256, Type_SoundFX_Param_scaffolding_big=512, Type_SoundFX_Param_drive_in=1024, Type_SoundFX_Param_water_tower=2048, Type_SoundFX_Param_porch_collapse=4096, Type_SoundFX_Param_comm_tower=8192, Type_SoundFX_Param_fish_market_sign=16384, Type_SoundFX_Param_patio_collapse=32768, Type_SoundFX_Param_start_music=65536, Type_SoundFX_Param_end_music=131072, Type_SoundFX_Param_start_effects=262144, Type_SoundFX_Param_end_effects=524288, Type_SoundFX_Param_cam=1048576, Type_SoundFX_Param_break=2097152, Type_SoundFX_Param_amphitheatre=4194304, Type_SoundFX_Param_gate_signage=8388608, Type_SoundFX_Param_trailer_park=16777216, Type_SoundFX_Param_torus_shop=33554432, Type_SoundFX_Param_gazebo=67108864, Type_SoundFX_Param_uves=134217728, Type_SoundFX_Param_zoom=268435456, Type_SoundFX_Param_camera=536870912, Type_SoundFX_Param_police_tower=1073741824 };
}

namespace Csis {
struct SoundFX_SelectStruct { Type_SoundFX_Type SoundFX_Type; Type_SoundFX_Param SoundFX_Param; };
extern InterfaceId SoundFX_SelectId;
extern FunctionHandle gSoundFX_SelectHandle;

// The scene masks come from the native NIS table. Their original type names
// are known; PS2 scene-enumerator values are not substituted for the PC data.
enum Type_NIS_Scene_Start;
enum Type_NIS_Scene_End;
enum Type_NIS_Blacklist;
enum Type_NIS_Track {
    Type_NIS_Track_Track01=1, Type_NIS_Track_Track02=2,
    Type_NIS_Track_Track03=4, Type_NIS_Track_Track04=8,
    Type_NIS_Track_Track05=16, Type_NIS_Track_Track06=32,
    Type_NIS_Track_Track07=64, Type_NIS_Track_Track08=128,
    Type_NIS_Track_Track09=256, Type_NIS_Track_Track10=512,
    Type_NIS_Track_Track11=1024, Type_NIS_Track_Track12=2048,
    Type_NIS_Track_Track13=4096, Type_NIS_Track_Track00=8192
};
enum Type_NIS_Section {
    Type_NIS_Section_Complete=1, Type_NIS_Section_Start=2,
    Type_NIS_Section_End=4
};
struct NIS_Select_StartStruct {
    Type_NIS_Scene_Start NIS_Scene_Start;
    Type_NIS_Track NIS_Track;
    Type_NIS_Section NIS_Section;
};
struct NIS_Select_EndStruct {
    Type_NIS_Scene_End NIS_Scene_End;
    Type_NIS_Track NIS_Track;
    Type_NIS_Section NIS_Section;
};
struct NIS_Select_BlacklistStruct {
    Type_NIS_Track NIS_Track;
    Type_NIS_Section NIS_Section;
    Type_NIS_Blacklist NIS_Blacklist;
};
extern InterfaceId NIS_Select_StartId, NIS_Select_EndId, NIS_Select_BlacklistId;
extern FunctionHandle gNIS_Select_StartHandle, gNIS_Select_EndHandle, gNIS_Select_BlacklistHandle;

// Complete native generated selector boundaries. Descriptive function names
// and register-to-C++ parameter normalization are recorded separately.
// PC 004D2070..004D20B7.
inline Result SelectNisStartSpeech(Type_NIS_Scene_Start scene, Type_NIS_Track track,
                                   Type_NIS_Section section)
{
    NIS_Select_StartStruct data={scene,track,section};
    Result result=Function::Call(&gNIS_Select_StartHandle,&data);
    if (result<RESULT_OK) {
        gNIS_Select_StartHandle.Set(&NIS_Select_StartId);
        result=Function::Call(&gNIS_Select_StartHandle,&data);
    }
    return result;
}

// PC 004D2110..004D2157.
inline Result SelectNisBlacklistSpeech(Type_NIS_Track track, Type_NIS_Section section,
                                       Type_NIS_Blacklist blacklist)
{
    NIS_Select_BlacklistStruct data={track,section,blacklist};
    Result result=Function::Call(&gNIS_Select_BlacklistHandle,&data);
    if (result<RESULT_OK) {
        gNIS_Select_BlacklistHandle.Set(&NIS_Select_BlacklistId);
        result=Function::Call(&gNIS_Select_BlacklistHandle,&data);
    }
    return result;
}

// PC 004D2160..004D21A7.
inline Result SelectNisEndSpeech(Type_NIS_Scene_End scene, Type_NIS_Track track,
                                 Type_NIS_Section section)
{
    NIS_Select_EndStruct data={scene,track,section};
    Result result=Function::Call(&gNIS_Select_EndHandle,&data);
    if (result<RESULT_OK) {
        gNIS_Select_EndHandle.Set(&NIS_Select_EndId);
        result=Function::Call(&gNIS_Select_EndHandle,&data);
    }
    return result;
}

static_assert(sizeof(NIS_Select_StartStruct)==12, "PC NIS start parameter block");
static_assert(sizeof(NIS_Select_EndStruct)==12, "PC NIS end parameter block");
static_assert(sizeof(NIS_Select_BlacklistStruct)==12, "PC NIS blacklist parameter block");
}
