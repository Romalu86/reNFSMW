#include "../Identifiers/Attributes.hpp"
#include "../Identifiers/Sound.hpp"
#include "EAXCharacter.h"
#include "SoundAI.h"
#include "../eaxsound/Stream/SpeechManager.hpp"
#include "../interfaces/simables/IAI.h"
#include "../../bware/inc/bMath.hpp"

void MiscSpeech::SMSCellCall(int SMS_ID)
{
    Csis::CellCallStruct data;
    if (MapSMSToSPCHEnums(SMS_ID, data)) {
        Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::CellCallId, Csis::gCellCallHandle, static_cast<EAXCharacter *>(0));
    }
}

int MiscSpeech::LostSuspect(int spkrID)
{
    SoundAI *ai = SoundAI::Get();
    if (ai != 0) {
        Csis::AnytimeEvents_LostSuspectStruct data;
        if (spkrID > 0) {
            data.speaker_id = spkrID;
        } else {
            data.speaker_id = static_cast<int>(bRandom(6.0f) + 3.0f);
        }
        data.intensity = ai->IsHighIntensity() ? Csis::Type_intensity_High : Csis::Type_intensity_Normal;
        Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::AnytimeEvents_LostSuspectId, Csis::gAnytimeEvents_LostSuspectHandle, 0);
        return data.speaker_id;
    }
    return 0;
}

int MiscSpeech::Unit911Reply(int spkrID)
{
    Csis::AnytimeEvents_Unit911ReplyStruct data;
    if (spkrID > 0) {
        data.speaker_id = spkrID;
    } else {
        data.speaker_id = static_cast<int>(bRandom(6.0f) + 3.0f);
    }
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::AnytimeEvents_Unit911ReplyId, Csis::gAnytimeEvents_Unit911ReplyHandle, 0);
    return data.speaker_id;
}

int MiscSpeech::MoreDetails(int spkrID)
{
    Csis::Setup_MoreDetailsStruct data;
    if (spkrID > 0) {
        data.speaker_id = spkrID;
    } else {
        data.speaker_id = static_cast<int>(bRandom(4.0f) + 3.0f);
    }
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::Setup_MoreDetailsId, Csis::gSetup_MoreDetailsHandle, 0);
    return data.speaker_id;
}

void MiscSpeech::RBWarning()
{
    Csis::ExtraCops_RBWarningStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_RBWarningId, Csis::gExtraCops_RBWarningHandle, 0);
}

void MiscSpeech::RBPosition(int pos)
{
    Csis::ExtraCops_RBPositionStruct data;
    data.spikebelt_position = pos <= -4 ? Csis::Type_spikebelt_position_left
                              : pos > 4 ? Csis::Type_spikebelt_position_right
                                        : Csis::Type_spikebelt_position_center;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_RBPositionId, Csis::gExtraCops_RBPositionHandle, 0);
}

void MiscSpeech::RBEngaged(bool spikes_hit)
{
    SoundAI *ai = SoundAI::Get();
    if (ai == 0) {
        return;
    }

    IRoadBlock *block = ai->GetRoadblock();
    if (block == 0) {
        return;
    }

    Csis::ExtraCops_ExtraRBEngageStruct data;
    data.roadblock_engage_type = spikes_hit ? Csis::Type_roadblock_engage_type_spikes : Csis::Type_roadblock_engage_type_roadblock;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_ExtraRBEngageId, Csis::gExtraCops_ExtraRBEngageHandle, 0);
}

void MiscSpeech::RBAverted()
{
    SoundAI *ai = SoundAI::Get();
    if (ai == 0) {
        return;
    }

    IRoadBlock *block = ai->GetRoadblock();
    if (block == 0) {
        return;
    }

    Csis::ExtraCops_ExtraRBAvertedStruct data;
    data.roadblock_engage_type =
        block->GetNumSpikeStrips() > 0 ? Csis::Type_roadblock_engage_type_spikes : Csis::Type_roadblock_engage_type_roadblock;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_ExtraRBAvertedId, Csis::gExtraCops_ExtraRBAvertedHandle, 0);
}

void MiscSpeech::SwarmingReply()
{
    Csis::ExtraCops_SwarmingReplyStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_SwarmingReplyId, Csis::gExtraCops_SwarmingReplyHandle, 0);
}

void MiscSpeech::SwarmingReplyFollow()
{
    Csis::ExtraCops_SwarmingReplyFollowStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_SwarmingReplyFollowId, Csis::gExtraCops_SwarmingReplyFollowHandle, 0);
}

void MiscSpeech::QuadrantForming()
{
    Csis::ExtraCops_QuadrentFormingStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_QuadrentFormingId, Csis::gExtraCops_QuadrentFormingHandle, 0);
}

void MiscSpeech::SuspectPossiblyGone()
{
    Csis::ExtraCops_SuspectPossiblyGoneStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_SuspectPossiblyGoneId, Csis::gExtraCops_SuspectPossiblyGoneHandle, 0);
}

void MiscSpeech::QuadrantMoving()
{
    Csis::ExtraCops_QuadrentMovingStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_QuadrentMovingId, Csis::gExtraCops_QuadrentMovingHandle, 0);
}

void MiscSpeech::OtherLead()
{
    Csis::ExtraCops_OtherLeadStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_OtherLeadId, Csis::gExtraCops_OtherLeadHandle, 0);
}

void MiscSpeech::PossibleSuspect()
{
    Csis::ExtraCops_PossibleSuspectStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_PossibleSuspectId, Csis::gExtraCops_PossibleSuspectHandle, 0);
}

void MiscSpeech::WrongSuspect()
{
    Csis::ExtraCops_WrongSuspectStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_WrongSuspectId, Csis::gExtraCops_WrongSuspectHandle, 0);
}

void MiscSpeech::D_Day()
{
    Csis::D_DayStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::D_DayId, Csis::gD_DayHandle, 0);
}

void MiscSpeech::DispIntroRace()
{
    Csis::DispIntroRaceStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::DispIntroRaceId, Csis::gDispIntroRaceHandle, 0);
}

void MiscSpeech::SuperPursuitReply()
{
    Csis::ExtraCops_SuperPursuitReplyStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_SuperPursuitReplyId, Csis::gExtraCops_SuperPursuitReplyHandle, 0);
}

void MiscSpeech::SuspectGone()
{
    Csis::ExtraCops_SuspectGoneStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::ExtraCops_SuspectGoneId, Csis::gExtraCops_SuspectGoneHandle, 0);
}

void MiscSpeech::PlayE3Specific()
{
    Csis::E3_Events_E3_SetupStruct data;
    Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data, Csis::E3_Events_E3_SetupId, Csis::gE3_Events_E3_SetupHandle, 0);
}

bool MiscSpeech::MapSMSToSPCHEnums(int SMS_ID, Csis::CellCallStruct& data)
{
    int bucket;
    int base;
    if (SMS_ID >= 10 && SMS_ID <= 16) { bucket = 16; base = 10; }
    else if (SMS_ID >= 17 && SMS_ID <= 22) { bucket = 15; base = 17; }
    else if (SMS_ID >= 23 && SMS_ID <= 29) { bucket = 14; base = 23; }
    else if (SMS_ID >= 30 && SMS_ID <= 36) { bucket = 13; base = 30; }
    else if (SMS_ID >= 37 && SMS_ID <= 41) { bucket = 12; base = 37; }
    else if (SMS_ID >= 42 && SMS_ID <= 46) { bucket = 11; base = 42; }
    else if (SMS_ID >= 47 && SMS_ID <= 52) { bucket = 10; base = 47; }
    else if (SMS_ID >= 53 && SMS_ID <= 57) { bucket = 9; base = 53; }
    else if (SMS_ID >= 58 && SMS_ID <= 63) { bucket = 8; base = 58; }
    else if (SMS_ID >= 64 && SMS_ID <= 69) { bucket = 7; base = 64; }
    else if (SMS_ID >= 70 && SMS_ID <= 72) { bucket = 6; base = 70; }
    else if (SMS_ID >= 73 && SMS_ID <= 76) { bucket = 5; base = 73; }
    else if (SMS_ID >= 77 && SMS_ID <= 79) { bucket = 4; base = 77; }
    else if (SMS_ID >= 80 && SMS_ID <= 84) { bucket = 3; base = 80; }
    else if (SMS_ID >= 85 && SMS_ID <= 88) { bucket = 2; base = 85; }
    else if (SMS_ID >= 89 && SMS_ID <= 96) { bucket = 1; base = 89; }
    else if (SMS_ID >= 97 && SMS_ID <= 105) { bucket = 0; base = 97; }
    else return false;
    data.cell_call_bucket = static_cast<Csis::Type_cell_call_bucket>(1 << bucket);
    data.cell_call_number = static_cast<Csis::Type_cell_call_number>(1 << (SMS_ID - base));
    return true;
}

bool MiscSpeech::GetSPAMLocation(int SPAMID, Csis::Type_offroad_moment_id &id)
{
    switch (SPAMID) {
        case 0:
            id = Csis::Type_offroad_moment_id_gas_station;
            break;
        case 1:
            id = Csis::Type_offroad_moment_id_campus;
            break;
        case 2:
            id = Csis::Type_offroad_moment_id_golf_course;
            break;
        case 3:
            id = Csis::Type_offroad_moment_id_hospital;
            break;
        case 4:
            id = Csis::Type_offroad_moment_id_strip_mall;
            break;
        case 5:
            id = Csis::Type_offroad_moment_id_stadium;
            break;
        case 6:
            id = Csis::Type_offroad_moment_id_park;
            break;
        case 7:
            id = Csis::Type_offroad_moment_id_trailer_park;
            break;
        case 8:
            id = Csis::Type_offroad_moment_id_junkyard;
            break;
        case 9:
            id = Csis::Type_offroad_moment_id_boatyard;
            break;
        case 10:
            id = Csis::Type_offroad_moment_id_refinery;
            break;
        case OFFROAD_LOCATION_KEY_TRAINYARD:
            id = Csis::Type_offroad_moment_id_trainyard;
            break;
        case OFFROAD_LOCATION_KEY_BOARDWALK:
            id = Csis::Type_offroad_moment_id_boardwalk;
            break;
        case OFFROAD_LOCATION_KEY_BEACH:
            id = Csis::Type_offroad_moment_id_beach;
            break;
        case OFFROAD_LOCATION_KEY_SUBWAY:
            id = Csis::Type_offroad_moment_id_subway;
            break;
        case OFFROAD_LOCATION_KEY_HOTEL:
            id = Csis::Type_offroad_moment_id_hotel;
            break;
        case OFFROAD_LOCATION_KEY_MUSEUM:
            id = Csis::Type_offroad_moment_id_museum;
            break;
        case OFFROAD_LOCATION_KEY_POLICE_STATION:
            id = Csis::Type_offroad_moment_id_police_station;
            break;
        case OFFROAD_LOCATION_KEY_HYDRO_PLANT:
            id = Csis::Type_offroad_moment_id_hydro_plant;
            break;
        case OFFROAD_LOCATION_KEY_CONSTRUCTION_YARD:
            id = Csis::Type_offroad_moment_id_construction_yard;
            break;
        case OFFROAD_LOCATION_KEY_BUS_STATION:
            id = Csis::Type_offroad_moment_id_bus_station;
            break;
        case OFFROAD_LOCATION_KEY_DRIVE_IN_THEATRE:
            id = Csis::Type_offroad_moment_id_drive_in_theatre;
            break;
        case OFFROAD_LOCATION_KEY_PENITENTIARY:
            id = Csis::Type_offroad_moment_id_penitentiary;
            break;
        case OFFROAD_LOCATION_KEY_FISHERY:
            id = Csis::Type_offroad_moment_id_fishery;
            break;
        default:
            return false;
    }
    return true;
}

bool MiscSpeech::GetLocation(RoadNames id, Csis::Type_location_region& region, Csis::Type_location& location)
{
    switch (id) {
    case on_Highway99:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_1;
        return true;
    case thru_Campus_Interchange:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_2;
        return true;
    case on_Kilgore_Bridge:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_3;
        return true;
    case thru_Camden_Interchange:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_4;
        return true;
    case thru_Petersburg_Interchange:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_5;
        return true;
    case thru_Stadium_Interchange:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_6;
        return true;
    case past_Ironwood_Estates:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_7;
        return true;
    case past_Hillcrest:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_8;
        return true;
    case on_Hillcrest_Drive:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_9;
        return true;
    case on_Union_Row:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_10;
        return true;
    case past_Rosewood_Park:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_11;
        return true;
    case on_Clubhouse_Road:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_12;
        return true;
    case on_Campus_Circle:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_13;
        return true;
    case on_Campus_Way:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_14;
        return true;
    case on_Chancellor_Way:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_15;
        return true;
    case past_Rosewood_College_Hospital:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_16;
        return true;
    case past_Rosewood_College_Research_Center:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_17;
        return true;
    case past_Diamond_Park:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_18;
        return true;
    case on_State_Street:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_19;
        return true;
    case on_Hollis_Blvd:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_20;
        return true;
    case on_Rockridge_Drive:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_21;
        return true;
    case past_Heritage_Heights:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_22;
        return true;
    case past_Highlander_Stadium:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_23;
        return true;
    case past_Hickley_Field:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_24;
        return true;
    case on_Stadium_Blvd:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_25;
        return true;
    case past_Forest_Green_Country_Club:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_26;
        return true;
    case past_Rosewood_Bus_Station:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_27;
        return true;
    case on_Boundary_Road:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_28;
        return true;
    case past_Boundary_Mall:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_29;
        return true;
    case on_Riverside_Drive:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_30;
        return true;
    case on_Bristol_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_1;
        return true;
    case on_North_Bay_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_2;
        return true;
    case on_Cannery_Way:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_3;
        return true;
    case through_Dunwich_Village:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_4;
        return true;
    case on_Fisher_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_5;
        return true;
    case through_North_Bay:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_6;
        return true;
    case past_North_Bay_Cannery:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_7;
        return true;
    case over_Seagate_Bridge:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_8;
        return true;
    case on_Route_55:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_9;
        return true;
    case on_Chase_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_10;
        return true;
    case past_Asylum:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_11;
        return true;
    case past_Horn:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_12;
        return true;
    case past_Camden_Beach:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_13;
        return true;
    case on_Coast_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_14;
        return true;
    case past_Ocean_Hills:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_15;
        return true;
    case on_Ocean_Hills_Drive:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_16;
        return true;
    case thru_Boardwalk:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_17;
        return true;
    case over_Seaside_bridge:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_18;
        return true;
    case on_Seaside_Highway:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_19;
        return true;
    case past_Beacon_Point:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_20;
        return true;
    case past_Beacon_Point_Marina:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_21;
        return true;
    case on_Harbour_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_22;
        return true;
    case past_Shipyard:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_23;
        return true;
    case thru_Camden_Tunnel:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_24;
        return true;
    case over_Bay_Bridge:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_25;
        return true;
    case on_Camden_Tunnel_Road:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_26;
        return true;
    case on_Bayshore_Blvd:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_27;
        return true;
    case over_Terminal_Bridge:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_28;
        return true;
    case past_Omega_Power_Station:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_29;
        return true;
    case past_Penitentiary:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_30;
        return true;
    case by_Smugglers_Wharf:
        region = Csis::Type_location_region_coastal;
        location = Csis::Type_location_Location_31;
        return true;
    case past_Omega_Industries:
        region = Csis::Type_location_region_coastal_extra;
        location = Csis::Type_location_Location_3;
        return true;
    case past_Point_Camden_trainyard:
        region = Csis::Type_location_region_coastal_extra;
        location = Csis::Type_location_Location_1;
        return true;
    case on_Highway_201:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_1;
        return true;
    case thru_Valley_Interchange:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_3;
        return true;
    case thru_Lyons_Tunnel:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_4;
        return true;
    case over_Ironhorse_Bridge:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_5;
        return true;
    case on_Hastings_Road:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_6;
        return true;
    case on_Warrant_Road:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_7;
        return true;
    case on_Lennox_Road:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_8;
        return true;
    case near_Grand_Terrace:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_9;
        return true;
    case past_Projects:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_10;
        return true;
    case on_Bond_Blvd:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_11;
        return true;
    case past_City_Park:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_12;
        return true;
    case past_Fairmount_Bowl:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_13;
        return true;
    case past_Riverfront_Stadium:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_14;
        return true;
    case through_Little_Italy:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_15;
        return true;
    case thru_Financial_District:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_16;
        return true;
    case through_Downtown:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_17;
        return true;
    case through_Century_Square:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_18;
        return true;
    case Seaside_Interchange:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_19;
        return true;
    case on_I17:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_20;
        return true;
    case thru_Student_Housing:
        region = Csis::Type_location_region_college_town;
        location = Csis::Type_location_Location_31;
        return true;
    case over_Beacon_Bridge:
        region = Csis::Type_location_region_coastal_extra;
        location = Csis::Type_location_Location_4;
        return true;
    case past_Cascade_Park:
        region = Csis::Type_location_region_city;
        location = Csis::Type_location_Location_21;
        return true;
    default:
        return false;
    }
}

bool MiscSpeech::IsVehicleTypeOK()
{
    SoundAI *ai = SoundAI::Get();
    if (ai == 0) {
        return false;
    }

    Attrib::Gen::pvehicle pcar(ai->GetPlayerSpecs());
    bool is_commentable = true;

    if (pcar.VerbalType() == 0 || pcar.VerbalType() == Csis::Type_car_type_Pagani) {
        is_commentable = false;
    }

    while ((pcar.GetCollection() != ATTR_COLLECTION_DEFAULT_COLLECTION) && is_commentable) {
        if ((pcar.GetCollection() == ATTR_COLLECTION_TRAFFIC) || (pcar.GetCollection() == ATTR_COLLECTION_COPS) ||
            (pcar.GetCollection() == ATTR_COLLECTION_NON_COMMENTABLE_VEHICLE)) {
            is_commentable = false;
        }

        if (!is_commentable) {
            break;
        }

        pcar.Change(Attrib::GetCollectionParent(pcar.GetConstCollection()));
    }

    return is_commentable;
}

int ScheduleForcedPursuitBailout(int speakerId)
{
    if (SoundAI::Get()) {
        Csis::AnytimeEvents_BailoutStruct data;
        data.speaker_id = speakerId > 0 ? speakerId
            : static_cast<int>(static_cast<float>(bRandom(6.0f)) + 3.0f);
        data.bailout_type = Csis::Type_bailout_type_Generic_high_intensity;
        Speech::Manager::ScheduleSpeechPartII(sizeof(data), &data,
            Csis::AnytimeEvents_BailoutId, Csis::gAnytimeEvents_BailoutHandle, 0);
        return data.speaker_id;
    }
    return 0;
}

#include "../EAXSound/CsisRuntime.hpp"
namespace Csis {
#pragma bss_seg(push, ".bss$961")
FunctionHandle gAcknowledgeHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$960")
FunctionHandle gSetup_SpotterHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$959")
FunctionHandle gSetup_SpotterWantedHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$958")
FunctionHandle gSetup_SpotterReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$957")
FunctionHandle gSetup_AttmptVehStpHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$956")
FunctionHandle gSetup_DispGoAheadHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$955")
FunctionHandle gSetup_PrimaryEngageHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$954")
FunctionHandle gSetup_InitPursuitHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$953")
FunctionHandle gSetup_SuspectConfirmedHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$952")
FunctionHandle gSetup_ReInitPursuitHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$951")
FunctionHandle gSetup_VehicleReportHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$950")
FunctionHandle gSetup_VehicleReportTagHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$949")
FunctionHandle gSetup_DispVehDescripHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$948")
FunctionHandle gSetup_DispVehDescripVinylsHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$947")
FunctionHandle gSetup_DispNoVehDescripHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$946")
FunctionHandle gSetup_DispCustPaintHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$945")
FunctionHandle gSetup_MoreDetailsHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$944")
FunctionHandle gSetup_LocationReportHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$943")
FunctionHandle gSetup_BullhornPrefixHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$942")
FunctionHandle gSetup_BullhornHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$941")
FunctionHandle gSetup_SelfStrategyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$940")
FunctionHandle gSetup_InitialCallForBUHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$939")
FunctionHandle gSetup_InitialCallForBU_MSHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$938")
FunctionHandle gBackup_CallForBUHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$937")
FunctionHandle gBackup_UnitBUReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$936")
FunctionHandle gBackup_DispBackupReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$935")
FunctionHandle gBackup_CallForSwarmingHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$934")
FunctionHandle gBackup_DispBUETAHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$933")
FunctionHandle gBackup_DispHeliBUETAHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$932")
FunctionHandle gBackup_BUReminderHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$931")
FunctionHandle gBackup_NegativeBUReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$930")
FunctionHandle gBackup_DispBackupUpdateHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$929")
FunctionHandle gBackup_BUArrivesHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$928")
FunctionHandle gStaticRoadblock_CallForRBHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$927")
FunctionHandle gStaticRoadblock_RBReminderHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$926")
FunctionHandle gStaticRoadblock_NegativeRBReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$925")
FunctionHandle gStaticRoadblock_DispRBReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$924")
FunctionHandle gStaticRoadblock_DispRBUpdateHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$923")
FunctionHandle gStaticRoadblock_PursuitApproachingHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$922")
FunctionHandle gStaticRoadblock_RBApproachHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$921")
FunctionHandle gStaticRoadblock_RBEngageHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$920")
FunctionHandle gStaticRoadblock_RBAvertedHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$919")
FunctionHandle gStaticRoadblock_CallForRB_subHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$918")
FunctionHandle gStaticRoadblock_DispSubRBHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$917")
FunctionHandle gProjectile_CallForSafetyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$916")
FunctionHandle gProjectile_ProjectileLaunchHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$915")
FunctionHandle gProjectile_ProjectileHitHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$914")
FunctionHandle gProjectile_ProjectileMissHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$913")
FunctionHandle gRollingStrategy_InitStrategyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$912")
FunctionHandle gRollingStrategy_CallToPositionHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$911")
FunctionHandle gRollingStrategy_CallToPositionRemHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$910")
FunctionHandle gRollingStrategy_StrategyExecuteHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$909")
FunctionHandle gOutcome_AnticipateFailHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$908")
FunctionHandle gOutcome_AnticipateSuccessHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$907")
FunctionHandle gOutcome_OutcomeFailHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$906")
FunctionHandle gOutcome_StrategyResetHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$905")
FunctionHandle gArrest_BullhornArrestHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$904")
FunctionHandle gArrest_ArrestHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$903")
FunctionHandle gArrest_DispArrestReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$902")
FunctionHandle gAnytimeEvents_CollisionWorldHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$901")
FunctionHandle gAnytimeEvents_CollWorld_CiviHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$900")
FunctionHandle gAnytimeEvents_CollWorld_SpinHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$899")
FunctionHandle gAnytimeEvents_CollWorld_AirHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$898")
FunctionHandle gAnytimeEvents_CollWorld_FlipHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$897")
FunctionHandle gAnytimeEvents_DispPursuitUpdateHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$896")
FunctionHandle gAnytimeEvents_PursuitUpdateRepHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$895")
FunctionHandle gAnytimeEvents_Disp911ReportHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$894")
FunctionHandle gAnytimeEvents_Disp911CsPntHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$893")
FunctionHandle gAnytimeEvents_Disp911NoDescripHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$892")
FunctionHandle gAnytimeEvents_Unit911ReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$891")
FunctionHandle gAnytimeEvents_SuspectUTurnHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$890")
FunctionHandle gAnytimeEvents_SuspectOutrunHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$889")
FunctionHandle gAnytimeEvents_LostVisualHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$888")
FunctionHandle gAnytimeEvents_RegainVisualHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$887")
FunctionHandle gAnytimeEvents_LostSuspectHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$886")
FunctionHandle gAnytimeEvents_DispBreakAwayHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$885")
FunctionHandle gAnytimeEvents_DispTimeExpiredHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$884")
FunctionHandle gAnytimeEvents_DispPursuitEscalationHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$883")
FunctionHandle gAnytimeEvents_DispPursEscGenHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$882")
FunctionHandle gAnytimeEvents_UnitDisabledHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$881")
FunctionHandle gAnytimeEvents_CallForEVHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$880")
FunctionHandle gAnytimeEvents_DispEVReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$879")
FunctionHandle gAnytimeEvents_IntentToRamHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$878")
FunctionHandle gAnytimeEvents_BailoutHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$877")
FunctionHandle gAnytimeEvents_BailoutDenyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$876")
FunctionHandle gAnytimeEvents_FocusChangeHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$875")
FunctionHandle gAnytimeEvents_SuspectBehaviourHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$874")
FunctionHandle gAnytimeEvents_DriverHistoryHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$873")
FunctionHandle gAnytimeEvents_OffroadMomentHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$872")
FunctionHandle gAnytimeEvents_SpottedHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$871")
FunctionHandle gAnytimeEvents_SuspectBrakeHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$870")
FunctionHandle gAnytimeEvents_WeatherReportHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$869")
FunctionHandle gAnytimeEvents_HeatJumpHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$868")
FunctionHandle gAnytimeEvents_DirectionHighHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$853")
FunctionHandle gAnytimeEvents_DispJurisShiftHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$852")
FunctionHandle gHeliSpecific_HeliSelfStrategyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$851")
FunctionHandle gHeliSpecific_HeliLostVisualHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$850")
FunctionHandle gHeliSpecific_HeliIntentToBailHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$849")
FunctionHandle gHeliSpecific_HeliBailoutHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$848")
FunctionHandle gHeliSpecific_HeliSwarmingHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$847")
FunctionHandle gHeliSpecific_HeliSpotterHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$846")
FunctionHandle gHeliSpecific_HeliHazardAlertHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$845")
FunctionHandle gHeliSpecific_HeliQuadrentHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$841")
FunctionHandle gHeliSpecific_HeliQuadrentMovingHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$834")
FunctionHandle gHeliSpecific_HeliBullhornArrestHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$820")
FunctionHandle gE3_Events_E3_SetupHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$804")
FunctionHandle gInterrupts_InterruptHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$803")
FunctionHandle gInterrupts_InterruptRamHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$795")
FunctionHandle gInterrupts_InterruptRam_REHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$787")
FunctionHandle gInterrupts_InterruptRam_HOHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$785")
FunctionHandle gInterrupts_InterruptRam_SSHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$784")
FunctionHandle gInterrupts_InterruptRam_TBHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$783")
FunctionHandle gInterrupts_InterruptRamHighHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$782")
FunctionHandle gInterrupts_StaticInterruptHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$778")
FunctionHandle gInterrupts_RegainVisualInterruptHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$749")
FunctionHandle gCellCallHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$748")
FunctionHandle gExtraCops_SwarmingReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$747")
FunctionHandle gExtraCops_SuperPursuitReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$746")
FunctionHandle gExtraCops_SwarmingReplyFollowHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$745")
FunctionHandle gExtraCops_QuadrentFormingHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$744")
FunctionHandle gExtraCops_SuspectPossiblyGoneHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$740")
FunctionHandle gExtraCops_QuadrentMovingHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$739")
FunctionHandle gExtraCops_OtherLeadHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$738")
FunctionHandle gExtraCops_PossibleSuspectHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$737")
FunctionHandle gExtraCops_WrongSuspectHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$722")
FunctionHandle gExtraCops_SuspectGoneHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$695")
FunctionHandle gExtraCops_RBWarningHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$694")
FunctionHandle gExtraCops_RBPositionHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$693")
FunctionHandle gExtraCops_ExtraRBEngageHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$692")
FunctionHandle gExtraCops_ExtraRBAvertedHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$691")
FunctionHandle gCross_CrossBUReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$690")
FunctionHandle gCross_CrossFailReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$688")
FunctionHandle gCross_CrossRBFailReplyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$687")
FunctionHandle gCross_CrossPursuitEscHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$676")
FunctionHandle gCross_CrossSelfStrategyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$652")
FunctionHandle gCross_CrossMultiStrategyHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$651")
FunctionHandle gCross_CrossBailoutDeny_subHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$650")
FunctionHandle gD_DayHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$649")
FunctionHandle gDispIntroRaceHandle;
#pragma bss_seg(pop)
}
