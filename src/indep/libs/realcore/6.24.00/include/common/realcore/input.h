#pragma once

namespace EA { namespace Allocator { class IAllocator; } }

// Original RealInput API identities are retained from the PS2 debug header.
// PC-only data names are descriptive where that header has platform variants.
namespace RealInput
{
enum Platform { PLATFORM_PC,PLATFORM_PS2,PLATFORM_XBOX,PLATFORM_GC };
enum RiResult
{
    RI_OK,RI_EVENT_QUEUE_FULL,RI_EVENT_NOT_FOUND,RI_FUNCTION_NOT_IMPLEMENTED,
    RI_ACQUIRE_FAILED,RI_NO_DIRECTINPUT_DEVICE,RI_FAILED_GETTING_DEVICE_STATE,RI_NO_EFFECT
};
class Device;
class Interface;
class Effect
{
public:
    // PC SetInfo/GetInfo copy this complete104-byte SDK value. The PS2
    // variant differs; unobserved PC field spellings are not fabricated.
    struct Info { unsigned int objectRepresentation[26]; };
    enum Status { STATUS_STOPPED,STATUS_PLAYING };
    virtual ~Effect();
    virtual void Start();
    virtual void Stop();
    virtual Status GetStatus();
    virtual Device* GetDevice();
    virtual void GetInfo(Info*);
    virtual void SetInfo(Info*);
    static void* operator new(unsigned int);
    static void operator delete(void*,unsigned int);
    static void* operator new[](unsigned int);
    static void operator delete[](void*);
protected:
    Effect();
};

class Device
{
public:
    enum Type { TYPE_UNKNOWN,TYPE_KEYBOARD,TYPE_MOUSE,TYPE_PAD };
    struct Info
    {
        Platform mPlatform;
        Type mType;
        unsigned int mJoypadID;
        char instanceName[260];
        char productName[260];
        void* directInputDevice;
    };
    // A real named SDK subobject: native InitData zeros24bytes and
    // GetCapabilities returns its start. Keep its whole representation;
    // do not invent a meaning for its last unconsumedword.
    struct Capabilities { unsigned int objectRepresentation[6]; };
    union Data
    {
        struct Keyboard { unsigned char mMap[256]; } mKeyboard;
        struct Mouse
        {
            int mX,mY,mZ;
            unsigned char mButtons[8];
        } mMouse;
        // PC expanded joystick producer7F2981..7F2B02 and consumer628940.
        // The PS2 variant uses its own Pad data; these PC names are provisional.
        struct Joystick
        {
            int position[3];
            unsigned int buttons[128];
            int rotation[3];
            int slider[2];
            unsigned int pov[4];
        } mJoystick;
    };

    Device();
    Device(Platform,Type);
    virtual ~Device();
    virtual Data* GetData();
    virtual RiResult Acquire();
    virtual RiResult Release();
    virtual RiResult Update();
    virtual Effect* CreateEffect(Effect::Info*);
    virtual Effect* GetEffect();
    virtual unsigned int GetKeyState(unsigned int);
    int IsKeyboard();
    int IsMouse();
    int IsPad();
    Info* GetInfo();
    Capabilities* GetCapabilities();
    static void* operator new(unsigned int);
    static void operator delete(void*,unsigned int);
protected:
    void InitData();
    Info mInfo;
    Capabilities mCapabilities;
    Data mData;
};

class Event
{
public:
    enum Type { TYPE_CONNECTED,TYPE_DISCONNECTED,TYPE_PRESSED,TYPE_RELEASED,TYPE_CHANGE };
    enum Object
    {
        OBJECT_UNKNOWN,OBJECT_BUTTON,OBJECT_MDIRECTION,
        OBJECT_DIRECTIONLEFT,OBJECT_DIRECTIONRIGHT,
        // These two PC category names are descriptive, not claimed PS2 names.
        PcSlider,PcPov
    };
    Device* mpDevice;
    Type mType;
    Object mObject;
    unsigned int mObjectIndex;
    unsigned int mTimestamp;
    unsigned int mVirtKey;
    unsigned int mASCIIKey;
    unsigned int mKeyState;
    Event();
    virtual ~Event();
};

typedef int (*EnumDeviceCallback)(Device*,unsigned int,Interface*);
struct ConfigOptions
{
    EA::Allocator::IAllocator* mAllocator;
    // PC SetCooperativeLevel proves a window handle in the PS2 path slot.
    // Its original PC field spelling is not available in the PS2 declaration.
    void* window;
    EnumDeviceCallback mpEnumDevicesCallback;
    unsigned int mEnumDevicesCallbackUserData;
    unsigned int mEventQueueSize;
    unsigned int mMaxNumEffects;
};

class Interface
{
public:
    static Interface* CreateInstance(const ConfigOptions&);
    virtual int AddRef();
    virtual int Release();
    virtual void Update();
    virtual Device* GetPad();
    virtual Device* GetMouse();
    virtual Device* GetKeyboard();
    virtual Event* GetEvent();
protected:
    virtual ~Interface();
};

static_assert(sizeof(Device::Data::Mouse)==20,"Original mouse state extent");
static_assert(sizeof(Device::Data)==0x230,"Original expanded PC data union");
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(Event)==36,"Original PC event record extent");
static_assert(sizeof(ConfigOptions)==24,"Original PC input configuration extent");
static_assert(sizeof(Effect::Info)==104,"Original PC effect description extent");
static_assert(sizeof(Device::Info)==0x218,"Original PC device information extent");
static_assert(sizeof(Device::Capabilities)==24,"Original PC capabilities extent");
static_assert(sizeof(Device)==0x464,"Original PC base device extent");
#endif
}
