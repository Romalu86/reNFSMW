#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bChunk.hpp"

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
    void SetChild0(unsigned char child0); void SetChild1(unsigned char child1);
    void SetChild2(unsigned char child2); void SetChild3(unsigned char child3); void SetData(unsigned char data);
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
    void SetChild0(unsigned short child0); void SetChild1(unsigned short child1);
    void SetChild2(unsigned short child2); void SetChild3(unsigned short child3); void SetData(unsigned short data);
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
    void Load(bChunk** chunk); void Unload();
    void AddParameterAccessor(ParameterAccessor* accessor); void RemoveParameterAccessor(ParameterAccessor* accessor);
    unsigned int GetNameHash() { return Header ? Header->NameHash : 0; }
    int GetSizeOfParameterSet() { return Header ? Header->SizeOfParameterSet : 0; }
    int GetNumberOfFields() { return Header ? Header->NumberOfFields : 0; }
    int GetFieldType(int field_index) { return FieldTypes ? FieldTypes[field_index] : -1; }
    int GetFieldOffset(int field_index) { return FieldOffsets ? FieldOffsets[field_index] : -1; }
    void* GetParameterData(float x, float y);
    float GetDataFloat(int field_index, void* parameter_data); int GetDataInt(int field_index, void* parameter_data);
private:
    int GetParameterSetIndexFromMapData(float x, float y);
    int GetParameterSetIndexFromQuadData8(float x, float y);
    int GetParameterSetIndexFromQuadData16(float x, float y);
    void* GetFieldPointer(int set_index, int field_index);
    ParameterMapLayerHeader* Header;
    int* FieldTypes; int* FieldOffsets; void* ParameterData;
    ParameterMapQuad8* QuadData8; ParameterMapQuad16* QuadData16;
    bTList<ParameterAccessor> ParameterAccessors;
};
class ParameterAccessor : public bTNode<ParameterAccessor>
{
public:
    ParameterAccessor(const char* layer_name);
    virtual ~ParameterAccessor();
    int IsValid() { return Layer != 0; }
    void SetLayer(ParameterMapLayer* layer); void ClearLayer();
    virtual void CaptureData(float x, float y);
    virtual void ClearData();
    virtual float GetDataFloat(int field_index); virtual int GetDataInt(int field_index);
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
    ParameterAccessorBlend(const char* layer_name);
    ~ParameterAccessorBlend() ;
    virtual void CaptureData(float x, float y, float ratio);
    void ClearData() ;
protected:
    void SetUpForNewLayer() ;
    void* LastData; int HaveLastData;
    ParameterAccessorBlend();
private:
    void CaptureData(float x, float y) ;
};
class ParameterAccessorBlendByDistance : public ParameterAccessorBlend
{
public:
    ParameterAccessorBlendByDistance(const char* layer_name);
    ~ParameterAccessorBlendByDistance() ;
    void CaptureData(float x, float y, float full_blend_distance) ;
protected:
    void SetUpForNewLayer() ;
    float last_x, last_y; int HaveLastPosition;
    ParameterAccessorBlendByDistance();
private:
    void CaptureData(float x, float y) ;
};
class ParameterMapsManager
{
public:
    ParameterMapsManager(); ~ParameterMapsManager();
    void AddLayer(ParameterMapLayer* new_layer); void UnloadAllLayers();
private:

    friend ParameterAccessor::ParameterAccessor(const char*);

    friend int LoaderParameterMaps(bChunk* chunk);
    int GetDataForLayer(unsigned int layer_name_hash, ParameterAccessor* accessor, int warning_if_not_found);
    int GetDataForLayer(const char* layer_name, ParameterAccessor* accessor, int warning_if_not_found);
    bTList<ParameterMapLayer> ParameterMapLayers;
};
ParameterMapsManager& GetParameterMapsManager();
bTList<ParameterAccessor>& GetAutoParameterAccessors();
void DumpAutoParameterAccessorsList();
int LoaderParameterMaps(bChunk* chunk); int UnloaderParameterMaps(bChunk* chunk);
class eView;
int GetXYviewCar(eView* view, float* x, float* y);

inline void ParameterAccessor::CaptureData(float x,float y)
{
    if (Layer)
        CurrentParameterData=Layer->GetParameterData(x,y);
    else
        CurrentParameterData=0;
}
