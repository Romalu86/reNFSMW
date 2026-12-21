#pragma once
#include "../Sim/SimServer.h"
#include "../World/WorldConn.h"
#include "CarInfo.hpp"
#include "../generated/attribsys/classes/ecar.h"
#include "../ecstasy/EmitterSystem.h"

class CarRenderInfo;
class WCollider;
class FECustomizationRecord;
enum CAR_PART_ID;

// Original complete named members. The native Win32 layout probe verifies
// mAttributes+14/mState+28/mWorldRef+30/modelOffset+50 without filler.
class VehicleRenderConn : public Sim::Connection,
    public UTL::Collections::Listable<VehicleRenderConn, 20>
{
public:
    enum eState { S_None=0, S_Loading=1, S_Loaded=2, S_Updated=3 };
    enum EventID
    {
        E_MISS_SHIFT=0, E_PERFECT_SHIFT=1, E_PERFECT_LAUNCH=2,
        E_UPSHIFT=3, E_DOWNSHIFT=4
    };
    class Effect : public bTNode<Effect>
    {
    public:
        explicit Effect(const bMatrix4* matrix);
        ~Effect();
        void Stop();
        void Fire(const bMatrix4* worldmatrix, unsigned int emitterkey,
            float intensity, const bVector3* velocity) const;
        void Update(const bMatrix4* worldmatrix, unsigned int emitterkey,
            float dT, float intensity, const bVector3* velocity);
        bool Exists();
        EmitterGroup* GetEmitterGroup();
        void ResetEmitterGroup() { mEmitterGroup=0; mKey=0; }
        bMatrix4* GetLocalWorld();
        static void* operator new(std::size_t size);
        static void operator delete(void* memory, std::size_t size)
        {
            if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
        }
        static void* operator new(std::size_t size, void* memory);
        static void operator delete(void* memory, void* placement);
        static void* operator new(std::size_t size, const char* name);
        static void operator delete(void* memory, const char* name);
        static void operator delete(void* memory, std::size_t size, const char* name);
    private:
        __declspec(align(16)) bMatrix4 mLocalMatrix;
        EmitterGroup* mEmitterGroup;
        unsigned int mKey;
    };

    VehicleRenderConn(const Sim::ConnectionData& data, CarType type);
    virtual ~VehicleRenderConn();
    void HandleEvent(EventID id);
    static void FetchData(float dT);
    static void RenderAll(eView* view, int reflection);
    static void RenderFlares(eView* view, int reflection, int flags);
    static void UpdateLoading();
    void Render(eView* view, int reflection) { OnRender(view, reflection); }
    unsigned int FindPart(CAR_PART_ID slot);
    unsigned int HidePart(CAR_PART_ID slot);
    void ShowPart(CAR_PART_ID slot);
    static VehicleRenderConn* Find(unsigned int worldid);
    bool CheckForRain() const;
    bool CheckForRain(eView* view) const;
    bool IsViewAnchor() const;
    bool IsViewAnchor(eView* view) const;
    CarRenderInfo* GetRenderInfo() { return mRenderInfo; }
    bool Load(unsigned int worldid, CarRenderUsage usage, bool commit,
        const FECustomizationRecord* customizations);
    void Unload();
    void RefreshRenderInfo();
    const bVector3* GetPosition() const
    { return reinterpret_cast<const bVector3*>(&mWorldRef.GetMatrix()->v3); }
    const bMatrix4* GetBodyMatrix() const { return mWorldRef.GetMatrix(); }
    const bVector3* GetVelocity() const { return mWorldRef.GetVelocity(); }
    const bVector3* GetAcceleration() const { return mWorldRef.GetAcceleration(); }
    void Hide() { mHide=true; }
    bool IsLoaded() { return mState >= S_Loaded; }
    eState GetState() const { return mState; }
    unsigned int GetWorldID() const { return mWorldRef.GetWorldID(); }
    CarType GetCarType() const { return mCarType; }
    WCollider* GetWCollider() const { return mWCollider; }
protected:
    bool CanUpdate() const;
    bool CanRender() const;
    virtual void OnClose();
    virtual Sim::ConnStatus OnStatusCheck()
    { return mState >= S_Loaded ? Sim::CONNSTATUS_READY : Sim::CONNSTATUS_CONNECTING; }
    void Update(float dT);
    const bVector4& GetModelOffset() const { return mModelOffset; }
    virtual void OnRender(eView* view, int reflection) = 0;
    virtual void OnFetch(float dT) = 0;
    virtual void OnLoaded(CarRenderInfo* info);
    virtual void GetRenderMatrix(bMatrix4* matrix);
    virtual void OnEvent(EventID) {}
    const Attrib::Gen::ecar& GetAttributes() const { return mAttributes; }
private:
    void SetupLoading(bool commit);
    Attrib::Gen::ecar mAttributes;
    eState mState;
    const CarType mCarType;
    WorldConn::Reference mWorldRef;
    RideInfo* mRideInfo;
    CarRenderInfo* mRenderInfo;
    __declspec(align(16)) bVector4 mModelOffset;
    static UTL::Std::vector<VehicleRenderConn*> sLoaderList;
    bool mHide;
    WCollider* mWCollider;
    int mSkinSlot;
    static int mOpenSkinSlots;
};

int SkinSlotToMask(int slot);
void RefreshAllRenderInfo(CarType type);

inline bool VehicleRenderConn::CanUpdate() const { return mState>=S_Loaded; }

inline bool VehicleRenderConn::CanRender() const { return !mHide && mState==S_Updated; }

inline void VehicleRenderConn::Update(float)
{
    if (mState>=S_Loaded)
    {
        mState=S_Updated;
        mHide=false;
    }
}
