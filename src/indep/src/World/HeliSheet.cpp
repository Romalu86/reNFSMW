#include "HeliSheet.hpp"
#include "VisibleSection.hpp"
#include "../../bware/inc/bChunk.hpp"

HeliSheetManager gHeliSheetManager;
// PC0088CEE0: literal registration ID and original callback order.
// The original macro spelling is not needed to preserve the native identifier.
bChunkLoader bChunkLoaderHeliSheet(0x00034159u,LoaderHeliSheet,UnloaderHeliSheet);

// PC0073D1B0: original inlined GetVertex component calculations. Each three
// component snapshot precedes output writes; no fourth storage word is written.
void HeliPoly::GetVertices(bVector3* vertices)
{
    for (int n=0;n<3;++n)
    {
        float x=static_cast<float>(VertexX[n])*0.25f;
        float y=static_cast<float>(VertexY[n])*0.25f;
        float z=static_cast<float>(VertexZ[n])*0.0625f;
        if (n==0)
        {
            vertices[n].x=x;
            vertices[n].y=y;
            vertices[n].z=z;
        }
        else
        {
            vertices[n].z=z;
            vertices[n].x=x;
            vertices[n].y=y;
        }
    }
}

// PC0073D2A0: the PC performs no byte swaps.
void HeliSection::EndianSwap() { EndianSwapped=1; }

// PC0075A5A0/0075A5B0: original bTList member construction/destruction.
HeliSheetManager::HeliSheetManager() {}
HeliSheetManager::~HeliSheetManager() {}

int HeliSheetManager::Loader(bChunk* chunk)
{
    if (chunk->GetID()!=0x00034159u) return 0;
    HeliSection* heli_section=reinterpret_cast<HeliSection*>(chunk->GetAlignedData(16));
    heli_section->PolyTable=reinterpret_cast<HeliPoly*>(heli_section+1);
    if (!heli_section->EndianSwapped) heli_section->EndianSwap();
    HeliSectionList.AddTail(heli_section);
    return 1;
}

int HeliSheetManager::Unloader(bChunk* chunk)
{
    if (chunk->GetID()!=0x00034159u) return 0;
    reinterpret_cast<HeliSection*>(chunk->GetAlignedData(16))->Remove();
    return 1;
}

HeliPoly* HeliSheetManager::FindHeliPoly(const bVector2& point)
{
    int section_number=TheVisibleSectionManager.GetDrivableSectionNumber(&point);
    if (!section_number) return 0;
    HeliSection* heli_section=0;
    for (HeliSection* h=HeliSectionList.GetHead();h!=HeliSectionList.EndOfList();h=h->GetNext())
    {
        if (h->SectionNumber==section_number)
        {
            heli_section=h;
            break;
        }
    }
    if (!heli_section) return 0;

    int x=static_cast<int>(static_cast<float>(point.x)*4.0f);
    int y=static_cast<int>(static_cast<float>(point.y)*4.0f);
    for (int n=0;n<heli_section->GetNumPolys();++n)
    {
        HeliPoly* heli_poly=heli_section->GetPoly(n);
        int pc_max_x=heli_poly->VertexX[0]>heli_poly->VertexX[1]?heli_poly->VertexX[0]:heli_poly->VertexX[1];
        pc_max_x=pc_max_x>heli_poly->VertexX[2]?pc_max_x:heli_poly->VertexX[2];
        int pc_min_x=heli_poly->VertexX[0]<heli_poly->VertexX[1]?heli_poly->VertexX[0]:heli_poly->VertexX[1];
        pc_min_x=pc_min_x<heli_poly->VertexX[2]?pc_min_x:heli_poly->VertexX[2];
        if (x>pc_max_x || x<pc_min_x) continue;

        int pc_max_y=heli_poly->VertexY[0]>heli_poly->VertexY[1]?heli_poly->VertexY[0]:heli_poly->VertexY[1];
        pc_max_y=pc_max_y>heli_poly->VertexY[2]?pc_max_y:heli_poly->VertexY[2];
        int pc_min_y=heli_poly->VertexY[0]<heli_poly->VertexY[1]?heli_poly->VertexY[0]:heli_poly->VertexY[1];
        pc_min_y=pc_min_y<heli_poly->VertexY[2]?pc_min_y:heli_poly->VertexY[2];
        if (y>pc_max_y || y<pc_min_y) continue;

        bVector3 vertices[3];
        // The native GetVertex calls are completely inlined. The three unused
        // vector storage words remain uninitialized, as in the PC body.
        for (int i=0;i<3;++i)
        {
            vertices[i].x=static_cast<float>(heli_poly->VertexX[i])*0.25f;
            vertices[i].y=static_cast<float>(heli_poly->VertexY[i])*0.25f;
            vertices[i].z=static_cast<float>(heli_poly->VertexZ[i])*0.0625f;
        }
        if (bIsPointInPoly(&point,vertices,3)) return heli_poly;
    }
    return 0;
}

int LoaderHeliSheet(bChunk* chunk) { return gHeliSheetManager.Loader(chunk); }
int UnloaderHeliSheet(bChunk* chunk) { return gHeliSheetManager.Unloader(chunk); }


bVector3 HeliPoly::GetVertex(int n)
{
    bVector3 result;
    result.y=static_cast<float>(VertexY[n])*0.25f;
    result.z=static_cast<float>(VertexZ[n])*0.0625f;
    result.x=static_cast<float>(VertexX[n])*0.25f;
    return result;
}

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../AI/VehicleBehaviorBindings.hpp"

float HeliSheetCoordinate::GetElevation(const bVector2& point,bVector3* NormalOut,bool* ppoint_valid)
{
    if (!VertexValid || !bIsPointInPoly(&point,Vertex,3))
    {
        HeliPoly* poly=gHeliSheetManager.FindHeliPoly(point);
        if (!poly)
        {
            VertexValid=false;
            if (ppoint_valid) *ppoint_valid=false;
            return PreviousElevation;
        }
        VertexValid=true;
        poly->GetVertices(Vertex);
    }
    bVector3 edge2,edge1;
    edge2.x=Vertex[2].x-Vertex[0].x;edge2.y=Vertex[2].y-Vertex[0].y;edge2.z=Vertex[2].z-Vertex[0].z;
    edge1.x=Vertex[1].x-Vertex[0].x;edge1.y=Vertex[1].y-Vertex[0].y;edge1.z=Vertex[1].z-Vertex[0].z;
    bVector3 normal;
    PcCrossVector3(&normal,&edge1,&edge2);
    PcNormalizeVector3(&normal,&normal);
    const long double projectedPoint=static_cast<long double>(normal.y)*point.y+static_cast<long double>(normal.x)*point.x;
    const long double projectedVertex=(static_cast<long double>(normal.z)*Vertex[0].z+static_cast<long double>(normal.y)*Vertex[0].y)+static_cast<long double>(normal.x)*Vertex[0].x;
    const long double elevation=(projectedPoint-projectedVertex)*(-1.0L/normal.z);
    if (ppoint_valid) *ppoint_valid=true;
    PreviousElevation=static_cast<float>(elevation);
    if (NormalOut)
    {
        NormalOut->x=normal.x;
        NormalOut->y=normal.y;
        NormalOut->z=normal.z;
    }
    return static_cast<float>(elevation);
}
