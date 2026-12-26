#include "../Identifiers/Vehicles.hpp"
#include "../../../tools/attribsys/runtime/attribsys.h"
#include "../../../libs/support/utility/UCrc.h"
#include <cstddef>

namespace VehicleFX {
enum ID;
struct Maps { ID id; Attrib::StringKey name; unsigned int marker; };

static Maps vehicle_fx_maps[22]={
    {static_cast<ID>(MW_LIGHT_LHEAD),Attrib::StringKey("LIGHT_LHEAD"),VEHICLE_MARKER_LEFT_HEADLIGHT},
    {static_cast<ID>(MW_LIGHT_RHEAD),Attrib::StringKey("LIGHT_RHEAD"),VEHICLE_MARKER_RIGHT_HEADLIGHT},
    {static_cast<ID>(MW_LIGHT_CHEAD),Attrib::StringKey("LIGHT_CHEAD"),VEHICLE_MARKER_CENTRE_HEADLIGHT},
    {static_cast<ID>(MW_LIGHT_LBRAKE),Attrib::StringKey("LIGHT_LBRAKE"),VEHICLE_MARKER_LEFT_BRAKE_LIGHT},
    {static_cast<ID>(MW_LIGHT_RBRAKE_UINT),Attrib::StringKey("LIGHT_RBRAKE"),VEHICLE_MARKER_RIGHT_BRAKE_LIGHT},
    {static_cast<ID>(MW_LIGHT_CBRAKE_UINT),Attrib::StringKey("LIGHT_CBRAKE"),VEHICLE_MARKER_CENTRE_BRAKE_LIGHT},
    {static_cast<ID>(MW_LIGHT_LREVERSE_UINT),Attrib::StringKey("LIGHT_LREVERSE"),VEHICLE_MARKER_LEFT_REVERSE},
    {static_cast<ID>(MW_LIGHT_RREVERSE_UINT),Attrib::StringKey("LIGHT_RREVERSE"),VEHICLE_MARKER_RIGHT_REVERSE},
    {static_cast<ID>(MW_LIGHT_LRSIGNAL),Attrib::StringKey("LIGHT_LRSIGNAL"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_RRSIGNAL),Attrib::StringKey("LIGHT_RRSIGNAL"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_LFSIGNAL),Attrib::StringKey("LIGHT_LFSIGNAL"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_RFSIGNAL),Attrib::StringKey("LIGHT_RFSIGNAL"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_COPRED_UINT),Attrib::StringKey("LIGHT_COPRED"),VEHICLE_MARKER_POLICE_RED_MARKER},
    {static_cast<ID>(MW_LIGHT_COPBLUE_UINT),Attrib::StringKey("LIGHT_COPBLUE"),VEHICLE_MARKER_POLICE_BLUE_MARKER},
    {static_cast<ID>(MW_LIGHT_COPWHITE_UINT),Attrib::StringKey("LIGHT_COPWHITE"),VEHICLE_MARKER_POLICE_WHITE_MARKER},
    {static_cast<ID>(MW_LIGHT_COPS_UINT),Attrib::StringKey("LIGHT_COPS"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_LSIGNAL),Attrib::StringKey("LIGHT_LSIGNAL"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_RSIGNAL),Attrib::StringKey("LIGHT_RSIGNAL"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_HEADLIGHTS),Attrib::StringKey("LIGHT_HEADLIGHTS"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_REVERSE_UINT),Attrib::StringKey("LIGHT_REVERSE"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(MW_LIGHT_BRAKELIGHTS_UINT),Attrib::StringKey("LIGHT_BRAKELIGHTS"),VEHICLE_MARKER_NO_MARKER},
    {static_cast<ID>(LIGHT_NONE),Attrib::StringKey(""),VEHICLE_MARKER_NO_MARKER},
};
Maps* GetMaps() { return vehicle_fx_maps; }
Attrib::StringKey LookupName(ID id)
{
    for(Maps* map=GetMaps();map->id!=0;++map) if(map->id==id) return map->name;
    return Attrib::StringKey("");
}
ID LookupID(UCrc32 name)
{
    for(Maps* map=GetMaps();map->id!=0;++map)
        if(map->name.GetHash32()==name.GetValue()) return map->id;
    return static_cast<ID>(0);
}
}
