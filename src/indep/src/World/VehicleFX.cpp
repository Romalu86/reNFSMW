#include "../../../tools/attribsys/runtime/attribsys.h"
#include "../../../libs/support/utility/UCrc.h"
#include <cstddef>

namespace VehicleFX {
enum ID;
struct Maps { ID id; Attrib::StringKey name; unsigned int marker; };
static_assert(sizeof(Maps)==32 && offsetof(Maps,name)==8 && offsetof(Maps,marker)==24,"PC vehicle FX map record");
static Maps vehicle_fx_maps[22]={
    {static_cast<ID>(0x1u),Attrib::StringKey("LIGHT_LHEAD"),0x9DB90133u},
    {static_cast<ID>(0x2u),Attrib::StringKey("LIGHT_RHEAD"),0xD09091C6u},
    {static_cast<ID>(0x4u),Attrib::StringKey("LIGHT_CHEAD"),0x7A5BCF69u},
    {static_cast<ID>(0x8u),Attrib::StringKey("LIGHT_LBRAKE"),0x31A66786u},
    {static_cast<ID>(0x10u),Attrib::StringKey("LIGHT_RBRAKE"),0xBF700A79u},
    {static_cast<ID>(0x20u),Attrib::StringKey("LIGHT_CBRAKE"),0xA2A2FC7Cu},
    {static_cast<ID>(0x40u),Attrib::StringKey("LIGHT_LREVERSE"),0x7A5B2F25u},
    {static_cast<ID>(0x80u),Attrib::StringKey("LIGHT_RREVERSE"),0x7ADF7EF8u},
    {static_cast<ID>(0x100u),Attrib::StringKey("LIGHT_LRSIGNAL"),0x00000000u},
    {static_cast<ID>(0x200u),Attrib::StringKey("LIGHT_RRSIGNAL"),0x00000000u},
    {static_cast<ID>(0x400u),Attrib::StringKey("LIGHT_LFSIGNAL"),0x00000000u},
    {static_cast<ID>(0x800u),Attrib::StringKey("LIGHT_RFSIGNAL"),0x00000000u},
    {static_cast<ID>(0x1000u),Attrib::StringKey("LIGHT_COPRED"),0x1E4150B4u},
    {static_cast<ID>(0x2000u),Attrib::StringKey("LIGHT_COPBLUE"),0xE662C161u},
    {static_cast<ID>(0x4000u),Attrib::StringKey("LIGHT_COPWHITE"),0xB4348DBAu},
    {static_cast<ID>(0x7000u),Attrib::StringKey("LIGHT_COPS"),0x00000000u},
    {static_cast<ID>(0x500u),Attrib::StringKey("LIGHT_LSIGNAL"),0x00000000u},
    {static_cast<ID>(0xA00u),Attrib::StringKey("LIGHT_RSIGNAL"),0x00000000u},
    {static_cast<ID>(0x7u),Attrib::StringKey("LIGHT_HEADLIGHTS"),0x00000000u},
    {static_cast<ID>(0xC0u),Attrib::StringKey("LIGHT_REVERSE"),0x00000000u},
    {static_cast<ID>(0x38u),Attrib::StringKey("LIGHT_BRAKELIGHTS"),0x00000000u},
    {static_cast<ID>(0x0u),Attrib::StringKey(""),0x00000000u},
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
