#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"

class bChunk;

// Original header scopes and raw types01894D9C/01894DB4/01894DE4.
// PC HeliPoly18, HeliSection24 and HeliSheetManager8 are fully observed.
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

// Original Vertex+10 and native coordinate bases7F0/830/870 require16-byte
// member alignment and a64-byte stride. The shared bVector3 type is unchanged.
class HeliSheetCoordinate {
public:
    // Complete initialization observed in all three coordinate subobjects of
    // the native helicopter ctor. Cached vertices remain untouched.
    HeliSheetCoordinate() : PreviousElevation(1000.0f),VertexValid(false) {}
    float GetElevation(const bVector2& point, bVector3* NormalOut, bool* ppoint_valid);
    void SetPreviousElevation(float elevation);
    const bVector3& GetVertex(unsigned int n);
private:
    float PreviousElevation;
    bool VertexValid;
    __declspec(align(16)) bVector3 Vertex[3];
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(HeliSheetCoordinate)==0x40,"Native helicopter coordinate stride");
static_assert(__alignof(HeliSheetCoordinate)==16,"Native helicopter coordinate alignment");
#endif
