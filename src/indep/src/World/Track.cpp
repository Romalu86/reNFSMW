#include "Track.hpp"
#include "../World/WWorldPos.h"

// PC00726F60. Native leaves type and normal outputs untouched.
float QueryTopologyElevation(const bVector3* position,TerrainType* type ,bVector3* normal ,bool* point_valid)
{
    UMath::Vector3 bond_pos;
    bond_pos.x=-position->y;
    bond_pos.y=position->z;
    bond_pos.z=position->x;
    WWorldPos world_pos(0.025f);
    UMath::Vector4 dummy_normal;
    world_pos.Update(bond_pos,dummy_normal,true,0,true);
    if (point_valid) *point_valid=world_pos.OnValidFace();
    if (world_pos.OnValidFace()) return world_pos.HeightAtPoint(bond_pos);
    return position->z;
}


void EstablishRemoteCaffeineConnection() {}


int TopologyCoordinate::GetNumElevationLayers(float* elevations,int max_elevations,
                                             const bVector2* position,float seperation_elevation)
{
    bVector3 test_pos;
    test_pos.x = position->x;
    test_pos.y = position->y;
    test_pos.z = 99999.0f;
    int num_found = 0;
    while (num_found < max_elevations)
    {
        long double elevation = GetElevation(&test_pos,0,0,0);
        // Native C0 test accepts unordered, as well as a lower elevation.
        if (elevation >= test_pos.z) break;
        elevations[num_found++] = static_cast<float>(elevation);
        test_pos.z = static_cast<float>(elevation - 1.0f - seperation_elevation);
    }
    return num_found;
}
int TopologyCoordinate::HasTopology(const bVector2* position)
{
    bVector3 test_position;
    test_position.x = position->x;
    test_position.y = position->y;
    test_position.z = 99999.1015625f;
    bool point_valid;
    GetElevation(&test_position,0,0,&point_valid);
    return point_valid;
}

float TopologyCoordinate::GetElevation(const bVector3* position,TerrainType* type,bVector3* normal,bool* point_valid)
{
    return QueryTopologyElevation(position,type,normal,point_valid);
}
