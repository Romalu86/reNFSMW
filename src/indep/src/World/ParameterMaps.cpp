#include "ParameterMaps.hpp"
#include "../../bware/inc/bware.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../camera/Camera.hpp"
#include <cstring>
#include <cmath>
#include <new>

ParameterMapLayer::ParameterMapLayer()
    : Header(0), FieldTypes(0), FieldOffsets(0), ParameterData(0),
      QuadData8(0), QuadData16(0)
{}
ParameterMapLayer::~ParameterMapLayer() { Unload(); }

void ParameterMapLayer::Load(bChunk** chunk)
{
    bChunk* last_chunk=(*chunk)->GetLastChunk();
    *chunk=(*chunk)->GetFirstChunk();
    while (*chunk<last_chunk)
    {
        switch ((*chunk)->GetID())
        {
        case 0x0003B602:
            Header=reinterpret_cast<ParameterMapLayerHeader*>((*chunk)->GetData());
            FieldTypes=0; FieldOffsets=0; ParameterData=0;
            QuadData8=0; QuadData16=0;
            break;
        case 0x0003B603:
            if (Header && (*chunk)->Size==Header->NumberOfFields*4)
                FieldTypes=reinterpret_cast<int*>((*chunk)->GetData());
            break;
        case 0x0003B604:
            if (Header && (*chunk)->Size==Header->NumberOfFields*4)
                FieldOffsets=reinterpret_cast<int*>((*chunk)->GetData());
            break;
        case 0x0003B605:
            if (Header && FieldTypes && FieldOffsets &&
                (*chunk)->Size==Header->NumberOfParameterSets*Header->SizeOfParameterSet)
                ParameterData=(*chunk)->GetData();
            break;
        case 0x0003B607:
            if (Header && (*chunk)->Size==Header->NumberOfQuadNodes*4)
                QuadData8=reinterpret_cast<ParameterMapQuad8*>((*chunk)->GetData());
            break;
        case 0x0003B608:
            if (Header && (*chunk)->Size==Header->NumberOfQuadNodes*8)
                QuadData16=reinterpret_cast<ParameterMapQuad16*>((*chunk)->GetData());
            break;
        }
        *chunk=(*chunk)->GetNext();
    }
}
void ParameterMapLayer::Unload()
{
    Header=0; FieldTypes=0; FieldOffsets=0; ParameterData=0;
    while (!ParameterAccessors.IsEmpty())
        static_cast<ParameterAccessor*>(ParameterAccessors.HeadNode.Next)->ClearLayer();
}
void ParameterMapLayer::AddParameterAccessor(ParameterAccessor* accessor)
{
    ParameterAccessors.AddTail(accessor);
}
void ParameterMapLayer::RemoveParameterAccessor(ParameterAccessor* accessor)
{
    ParameterAccessors.Remove(accessor);
}
void* ParameterMapLayer::GetParameterData(float x,float y)
{
    int parameter_set_index=0;
    if (QuadData8) parameter_set_index=GetParameterSetIndexFromQuadData8(x,y);
    else if (QuadData16) parameter_set_index=GetParameterSetIndexFromQuadData16(x,y);
    return static_cast<char*>(ParameterData)+Header->SizeOfParameterSet*parameter_set_index;
}
float ParameterMapLayer::GetDataFloat(int field_index,void* parameter_data)
{
    float* data=reinterpret_cast<float*>(static_cast<char*>(parameter_data)+FieldOffsets[field_index]);
    if (!data) return 0.0f;
    return *data;
}
int ParameterMapLayer::GetDataInt(int field_index,void* parameter_data)
{
    int* data=reinterpret_cast<int*>(static_cast<char*>(parameter_data)+FieldOffsets[field_index]);
    if (!data) return 0;
    return *data;
}
// The PC release's complete original body is a constant result, 0073D550.
int ParameterMapLayer::GetParameterSetIndexFromMapData(float,float) { return 0; }

#pragma optimize("s", on)
#pragma auto_inline(off)
int ParameterMapLayer::GetParameterSetIndexFromQuadData8(float x,float y)
{
    float left=Header->QuadLeft, top=Header->QuadTop;
    float right=Header->QuadRight, bottom=Header->QuadBottom;
    int current_index=0;
    if (x<left && x>right && y<top && y>bottom) return 0;
    while (!QuadData8[current_index].IsLeave())
    {
        const double center_x=(static_cast<double>(right)+left)*0.5;
        const float center_y=(bottom+top)*0.5f;
        const bool on_left=x<center_x;
        const bool above=y<center_y;
        if (on_left)
        {
            right=static_cast<float>(center_x);
            if (above) { bottom=center_y; current_index=QuadData8[current_index].GetChild0(); }
            else { top=center_y; current_index=QuadData8[current_index].GetChild1(); }
        }
        else
        {
            left=static_cast<float>(center_x);
            if (above) { bottom=center_y; current_index=QuadData8[current_index].GetChild2(); }
            else { top=center_y; current_index=QuadData8[current_index].GetChild3(); }
        }
    }
    return QuadData8[current_index].GetData();
}
#pragma auto_inline(on)
#pragma optimize("", on)
#pragma optimize("s", on)
#pragma auto_inline(off)
int ParameterMapLayer::GetParameterSetIndexFromQuadData16(float x,float y)
{
    float left=Header->QuadLeft, top=Header->QuadTop;
    float right=Header->QuadRight, bottom=Header->QuadBottom;
    int current_index=0;
    if (x<left && x>right && y<top && y>bottom) return 0;
    while (!QuadData16[current_index].IsLeave())
    {
        const double center_x=(static_cast<double>(right)+left)*0.5;
        const float center_y=(bottom+top)*0.5f;
        const bool on_left=x<center_x;
        const bool above=y<center_y;
        if (on_left)
        {
            right=static_cast<float>(center_x);
            if (above) { bottom=center_y; current_index=QuadData16[current_index].GetChild0(); }
            else { top=center_y; current_index=QuadData16[current_index].GetChild1(); }
        }
        else
        {
            left=static_cast<float>(center_x);
            if (above) { bottom=center_y; current_index=QuadData16[current_index].GetChild2(); }
            else { top=center_y; current_index=QuadData16[current_index].GetChild3(); }
        }
    }
    return QuadData16[current_index].GetData();
}
#pragma auto_inline(on)
#pragma optimize("", on)
void* ParameterMapLayer::GetFieldPointer(int set_index,int field_index)
{
    if (!Header->NumberOfParameterSets || !Header->SizeOfParameterSet || !Header->NumberOfFields ||
        !FieldTypes || !FieldOffsets || !ParameterData) return 0;
    if (set_index>=Header->NumberOfParameterSets) return 0;
    if (field_index>=Header->NumberOfFields) return 0;
    return static_cast<char*>(ParameterData)+Header->SizeOfParameterSet*set_index+FieldOffsets[field_index];
}
ParameterMapsManager& GetParameterMapsManager()
{
    static ParameterMapsManager TheParameterMapsManager;
    return TheParameterMapsManager;
}
bTList<ParameterAccessor>& GetAutoParameterAccessors()
{
    static bTList<ParameterAccessor> AutoParameterAccessors;
    return AutoParameterAccessors;
}
ParameterAccessor::ParameterAccessor()
    : Layer(0), AutoAttachLayerNamehash(0), DebugName(0), CurrentParameterData(0)
{}
// PC0075E850..0075E8A7; original constructor own source record0189AE38.
ParameterAccessor::ParameterAccessor(const char* layer_name)
    : Layer(0), AutoAttachLayerNamehash(0), DebugName(layer_name), CurrentParameterData(0)
{
    AutoAttachLayerNamehash = bStringHash(layer_name);
    if (!GetParameterMapsManager().GetDataForLayer(AutoAttachLayerNamehash, this, 0))
        GetAutoParameterAccessors().AddTail(this);
}

ParameterAccessor::~ParameterAccessor()
{
    ClearLayer();
    if (GetAutoParameterAccessors().TraversebList(this))
    {
        GetAutoParameterAccessors();
        Remove();
    }
}
void ParameterAccessor::SetLayer(ParameterMapLayer* layer)
{
    ClearData();
    if (Layer) Layer->RemoveParameterAccessor(this);
    Layer=layer;
    if (Layer)
    {
        SetUpForNewLayer();
        Layer->AddParameterAccessor(this);
    }
    else if (AutoAttachLayerNamehash) GetAutoParameterAccessors().AddTail(this);
}
void ParameterAccessor::ClearLayer() { SetLayer(0); }
void ParameterAccessor::ClearData() { CurrentParameterData=0; }
float ParameterAccessor::GetDataFloat(int field_index)
{
    if (Layer && CurrentParameterData)
        return Layer->GetDataFloat(field_index,CurrentParameterData);
    return 0.0f;
}
int ParameterAccessor::GetDataInt(int field_index)
{
    return Layer && CurrentParameterData ? Layer->GetDataInt(field_index,CurrentParameterData) : 0;
}
void ParameterAccessor::SetUpForNewLayer() {}
ParameterAccessorBlend::ParameterAccessorBlend()
    : ParameterAccessor(), LastData(0), HaveLastData(0)
{}
ParameterAccessorBlend::ParameterAccessorBlend(const char* layer_name)
    : ParameterAccessor(layer_name), LastData(0), HaveLastData(0)
{}
ParameterAccessorBlend::~ParameterAccessorBlend() {}
void ParameterAccessorBlend::CaptureData(float x,float y,float ratio)
{
    if (!Layer || !LastData) { CurrentParameterData=0; return; }
    void* current_data=Layer->GetParameterData(x,y);
    if (!HaveLastData)
    {
        std::memcpy(LastData,current_data,Layer->GetSizeOfParameterSet());
        HaveLastData=1;
    }
    else
    {
        for (int field_index=0;field_index<Layer->GetNumberOfFields();++field_index)
        {
            int field_type=Layer->GetFieldType(field_index);
            int field_offset=Layer->GetFieldOffset(field_index);
            if (field_offset<0) continue;
            void* from=static_cast<char*>(current_data)+field_offset;
            void* to=static_cast<char*>(LastData)+field_offset;
            switch (field_type)
            {
            case 0:
                *static_cast<float*>(to)=(1.0f-ratio)* *static_cast<float*>(to)+ratio* *static_cast<float*>(from);
                break;
            case 1:
                *static_cast<int*>(to)=static_cast<int>((1.0f-ratio)* *static_cast<int*>(to)+ratio* *static_cast<int*>(from));
                break;
            }
        }
    }
    CurrentParameterData=LastData;
}
void ParameterAccessorBlend::ClearData()
{
    if (LastData)
    {
        delete[] static_cast<char*>(LastData);
        LastData=0;
    }
    HaveLastData=0;
    ParameterAccessor::ClearData();
}
// PC0073D880; a missing/empty layer leaves LastData untouched.
void ParameterAccessorBlend::SetUpForNewLayer()
{
    if (Layer)
    {
        int data_size=Layer->GetSizeOfParameterSet();
        if (data_size>0) LastData=new char[data_size];
    }
}
void ParameterAccessorBlend::CaptureData(float,float) {}
ParameterAccessorBlendByDistance::ParameterAccessorBlendByDistance()
    : ParameterAccessorBlend(), last_x(0.0f), last_y(0.0f), HaveLastPosition(0)
{}
ParameterAccessorBlendByDistance::ParameterAccessorBlendByDistance(const char* layer_name)
    : ParameterAccessorBlend(layer_name), last_x(0.0f), last_y(0.0f), HaveLastPosition(0)
{}
ParameterAccessorBlendByDistance::~ParameterAccessorBlendByDistance() {}
void ParameterAccessorBlendByDistance::CaptureData(float x,float y,float full_blend_distance)
{
    float ratio=1.0f;
    if (HaveLastPosition && full_blend_distance!=0.0f)
    {
        float dx=x-last_x,dy=y-last_y;
        float distance=std::sqrt(dy*dy+dx*dx);
        if (distance<full_blend_distance) ratio=distance/full_blend_distance;
    }
    ParameterAccessorBlend::CaptureData(x,y,ratio);
    HaveLastPosition=1; last_x=x; last_y=y;
}
void ParameterAccessorBlendByDistance::CaptureData(float,float) {}
ParameterMapsManager::ParameterMapsManager() {}
ParameterMapsManager::~ParameterMapsManager()
{
    while (ParameterMapLayers.HeadNode.Next!=&ParameterMapLayers.HeadNode)
    {
        ParameterMapLayer* layer=static_cast<ParameterMapLayer*>(ParameterMapLayers.HeadNode.Next);
        layer->Remove();
        delete layer;
    }
}
void ParameterMapsManager::AddLayer(ParameterMapLayer* new_layer)
{
    ParameterMapLayers.AddTail(new_layer);
}
void ParameterMapsManager::UnloadAllLayers()
{
    for (bNode* node=ParameterMapLayers.HeadNode.Next;node!=&ParameterMapLayers.HeadNode;node=node->Next)
        static_cast<ParameterMapLayer*>(node)->Unload();
    while (ParameterMapLayers.HeadNode.Next!=&ParameterMapLayers.HeadNode)
    {
        ParameterMapLayer* layer=static_cast<ParameterMapLayer*>(ParameterMapLayers.HeadNode.Next);
        layer->Remove();
        delete layer;
    }
}
int ParameterMapsManager::GetDataForLayer(unsigned int layer_name_hash,ParameterAccessor* accessor,int)
{
    for (bNode* node=ParameterMapLayers.HeadNode.Next;node!=&ParameterMapLayers.HeadNode;node=node->Next)
    {
        ParameterMapLayer* layer=static_cast<ParameterMapLayer*>(node);
        if (layer->GetNameHash()==layer_name_hash) { accessor->SetLayer(layer); return 1; }
    }
    return 0;
}
int ParameterMapsManager::GetDataForLayer(const char* layer_name,ParameterAccessor* accessor,int warning_if_not_found)
{
    const unsigned int layer_name_hash=bStringHash(layer_name);
    for (bNode* node=ParameterMapLayers.HeadNode.Next;node!=&ParameterMapLayers.HeadNode;node=node->Next)
    {
        ParameterMapLayer* layer=static_cast<ParameterMapLayer*>(node);
        if (layer->GetNameHash()==layer_name_hash) { accessor->SetLayer(layer); return 1; }
    }
    return 0;
}

// PC 0075E910..0075EBA4. Unknown child IDs deliberately do not advance chunk.
int LoaderParameterMaps(bChunk* chunk)
{
    if (chunk->GetID()!=0x8003B600u) return 0;
    bChunk* last_chunk=chunk->GetLastChunk();
    chunk=chunk->GetFirstChunk();
    while (chunk<last_chunk)
    {
        if (chunk->GetID()==0x8003B601u)
        {
            void* memory=::operator new[](sizeof(ParameterMapLayer));
            ParameterMapLayer* new_layer=memory?::new (memory) ParameterMapLayer:0;
            new_layer->Load(&chunk);
            GetParameterMapsManager().AddLayer(new_layer);
        }
    }
    ParameterAccessor* current_accessor=GetAutoParameterAccessors().GetHead();
    while (current_accessor!=GetAutoParameterAccessors().EndOfList())
    {
        ParameterAccessor* next_accessor=current_accessor->GetNext();
        unsigned int layer_name_hash=current_accessor->GetAutoAttachLayerNamehash();
        if (layer_name_hash)
        {
            current_accessor->Remove();
            if (!GetParameterMapsManager().GetDataForLayer(layer_name_hash,current_accessor,0))
                GetAutoParameterAccessors().AddHead(current_accessor);
        }
        current_accessor=next_accessor;
    }
    return 1;
}

int UnloaderParameterMaps(bChunk* chunk)
{
    if (chunk->GetID() == 0x8003B600) {
        GetParameterMapsManager().UnloadAllLayers();
        return 1;
    }
    return 0;
}
int GetXYviewCar(eView* view,float* x,float* y)
{
    *x=view->GetCamera()->GetPosition()->x;
    *y=view->GetCamera()->GetPosition()->y;
    return 1;
}

// PC0073D8C0; the base setup is an original named dependency boundary.
void ParameterAccessorBlendByDistance::SetUpForNewLayer()
{
    last_x=0.0f;
    last_y=0.0f;
    HaveLastPosition=0;
    ParameterAccessorBlend::SetUpForNewLayer();
}
