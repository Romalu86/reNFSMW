#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"

class bChunk;

struct HeliPoly
{
    short VertexX[3];
    short VertexY[3];
    short VertexZ[3];
    bVector3 GetVertex(int n);
    void GetVertices(bVector3* vertices);
    void EndianSwap();
};

struct HeliSection : public bTNode<HeliSection>
{
    int SectionNumber;
    int NumPolys;
    int EndianSwapped;
    HeliPoly* PolyTable;
    int GetNumPolys() { return NumPolys; }
    HeliPoly* GetPoly(int n) { return &PolyTable[n]; }
    void EndianSwap();
};

class HeliSheetManager
{
public:
    HeliSheetManager();
    ~HeliSheetManager();
    HeliPoly* FindHeliPoly(const bVector2& point);
    int Loader(bChunk* chunk);
    int Unloader(bChunk* chunk);
private:
    bTList<HeliSection> HeliSectionList;
};
extern HeliSheetManager gHeliSheetManager;
int LoaderHeliSheet(bChunk* chunk);
int UnloaderHeliSheet(bChunk* chunk);

class HeliSheetCoordinate {
public:

    HeliSheetCoordinate() : PreviousElevation(1000.0f),VertexValid(false) {}
    float GetElevation(const bVector2& point, bVector3* NormalOut, bool* ppoint_valid);
    void SetPreviousElevation(float elevation);
    const bVector3& GetVertex(unsigned int n);
private:
    float PreviousElevation;
    bool VertexValid;
    __declspec(align(16)) bVector3 Vertex[3];
};
