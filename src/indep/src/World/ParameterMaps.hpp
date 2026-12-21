#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bChunk.hpp"

// Original ParameterMaps.hpp declarations. PC record/layout sizes are retained.
struct ParameterMapLayerHeader
{
    unsigned int NameHash;
    float QuadLeft, QuadTop, QuadRight, QuadBottom;
    int NumberOfQuadNodes, NumberOfParameterSets, SizeOfParameterSet, NumberOfFields;
};
class ParameterMapQuad8
{
public:
    unsigned char IsParent();
    unsigned char IsLeave() { return Children.Child0 == 0; }
    unsigned char GetChild0() { return Children.Child0; } unsigned char GetChild1() { return Children.Child1; }
    unsigned char GetChild2() { return Children.Child2; } unsigned char GetChild3() { return Children.Child3; }
    unsigned char GetData() { return Children.Child1; }
    void SetChild0(unsigned char); void SetChild1(unsigned char);
    void SetChild2(unsigned char); void SetChild3(unsigned char); void SetData(unsigned char);
private:
    union {
        struct { unsigned char Child0, Child1, Child2, Child3; } Children;
        struct { unsigned char IsParent, Data; } Others;
    };
};
class ParameterMapQuad16
{
public:
    unsigned short IsParent();
    unsigned short IsLeave() { return Children.Child0 == 0; }
    unsigned short GetChild0() { return Children.Child0; } unsigned short GetChild1() { return Children.Child1; }
    unsigned short GetChild2() { return Children.Child2; } unsigned short GetChild3() { return Children.Child3; }
    unsigned short GetData() { return Children.Child1; }
    void SetChild0(unsigned short); void SetChild1(unsigned short);
    void SetChild2(unsigned short); void SetChild3(unsigned short); void SetData(unsigned short);
    void DoEndianSwap();
private:
    union {
        struct { unsigned short Child0, Child1, Child2, Child3; } Children;
        struct { unsigned short IsParent, Data; } Others;
    };
};
class ParameterAccessor;
class ParameterMapLayer : public bTNode<ParameterMapLayer>
{
public:
    ParameterMapLayer(); ~ParameterMapLayer();
    void Load(bChunk**); void Unload();
    void AddParameterAccessor(ParameterAccessor*); void RemoveParameterAccessor(ParameterAccessor*);
    unsigned int GetNameHash() { return Header ? Header->NameHash : 0; }
    int GetSizeOfParameterSet() { return Header ? Header->SizeOfParameterSet : 0; }
    int GetNumberOfFields() { return Header ? Header->NumberOfFields : 0; }
    int GetFieldType(int field_index) { return FieldTypes ? FieldTypes[field_index] : -1; }
    int GetFieldOffset(int field_index) { return FieldOffsets ? FieldOffsets[field_index] : -1; }
    void* GetParameterData(float, float);
    float GetDataFloat(int, void*); int GetDataInt(int, void*);
private:
    int GetParameterSetIndexFromMapData(float, float);
    int GetParameterSetIndexFromQuadData8(float, float);
    int GetParameterSetIndexFromQuadData16(float, float);
    void* GetFieldPointer(int, int);
    ParameterMapLayerHeader* Header;
    int* FieldTypes; int* FieldOffsets; void* ParameterData;
    ParameterMapQuad8* QuadData8; ParameterMapQuad16* QuadData16;
    bTList<ParameterAccessor> ParameterAccessors;
};
class ParameterAccessor : public bTNode<ParameterAccessor>
{
public:
    ParameterAccessor(const char*);
    virtual ~ParameterAccessor();
    int IsValid() { return Layer != 0; }
    void SetLayer(ParameterMapLayer*); void ClearLayer();
    virtual void CaptureData(float, float);
    virtual void ClearData();
    virtual float GetDataFloat(int); virtual int GetDataInt(int);
    unsigned int GetAutoAttachLayerNamehash() { return AutoAttachLayerNamehash; }
    const char* GetDebugName();
protected:
    virtual void SetUpForNewLayer();
    ParameterMapLayer* Layer;
    unsigned int AutoAttachLayerNamehash;
    const char* DebugName;
    void* CurrentParameterData;
    ParameterAccessor();
};
class ParameterAccessorBlend : public ParameterAccessor
{
public:
    ParameterAccessorBlend(const char*);
    ~ParameterAccessorBlend() ;
    virtual void CaptureData(float, float, float);
    void ClearData() ;
protected:
    void SetUpForNewLayer() ;
    void* LastData; int HaveLastData;
    ParameterAccessorBlend();
private:
    void CaptureData(float, float) ;
};
class ParameterAccessorBlendByDistance : public ParameterAccessorBlend
{
public:
    ParameterAccessorBlendByDistance(const char*);
    ~ParameterAccessorBlendByDistance() ;
    void CaptureData(float, float, float) ;
protected:
    void SetUpForNewLayer() ;
    float last_x, last_y; int HaveLastPosition;
    ParameterAccessorBlendByDistance();
private:
    void CaptureData(float, float) ;
};
class ParameterMapsManager
{
public:
    ParameterMapsManager(); ~ParameterMapsManager();
    void AddLayer(ParameterMapLayer*); void UnloadAllLayers();
private:
    // Native named constructor calls this private API directly. This narrow
    // C++ access declaration restores that relationship; original friend syntax
    // is unavailable. No visibility or layout change is introduced.
    friend ParameterAccessor::ParameterAccessor(const char*);
    // The native chunk loader inlines the same private lookup. Its narrow
    // caller relation is retained; the original friend spelling is unavailable.
    friend int LoaderParameterMaps(bChunk*);
    int GetDataForLayer(unsigned int, ParameterAccessor*, int);
    int GetDataForLayer(const char*, ParameterAccessor*, int);
    bTList<ParameterMapLayer> ParameterMapLayers;
};
ParameterMapsManager& GetParameterMapsManager();
bTList<ParameterAccessor>& GetAutoParameterAccessors();
void DumpAutoParameterAccessorsList();
int LoaderParameterMaps(bChunk*); int UnloaderParameterMaps(bChunk*);
class eView;
int GetXYviewCar(eView*, float*, float*);
static_assert(sizeof(ParameterMapLayerHeader)==36, "PC ParameterMapLayerHeader");
static_assert(sizeof(ParameterMapQuad8)==4 && sizeof(ParameterMapQuad16)==8, "PC quad records");
static_assert(sizeof(ParameterMapLayer)==40 && sizeof(ParameterMapsManager)==8, "PC parameter map layouts");
static_assert(sizeof(ParameterAccessor)==28 && sizeof(ParameterAccessorBlend)==36 && sizeof(ParameterAccessorBlendByDistance)==48, "PC parameter accessor layouts");

inline void ParameterAccessor::CaptureData(float x,float y)
{
    if (Layer)
        CurrentParameterData=Layer->GetParameterData(x,y);
    else
        CurrentParameterData=0;
}
