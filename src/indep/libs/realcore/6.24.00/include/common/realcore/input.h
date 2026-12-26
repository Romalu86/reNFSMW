#pragma once

namespace EA { namespace Allocator { class IAllocator; } }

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

    struct Info { unsigned int objectRepresentation[26]; };
    enum Status { STATUS_STOPPED,STATUS_PLAYING };
    virtual ~Effect();
    virtual void Start();
    virtual void Stop();
    virtual Status GetStatus();
    virtual Device* GetDevice();
    virtual void GetInfo(Info* pInfo);
    virtual void SetInfo(Info* pInfo);
    static void* operator new(unsigned int size);
    static void operator delete(void* memory,unsigned int size);
    static void* operator new[](unsigned int size);
    static void operator delete[](void* memory);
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

    struct Capabilities { unsigned int objectRepresentation[6]; };
    union Data
    {
        struct Keyboard { unsigned char mMap[256]; } mKeyboard;
        struct Mouse
        {
            int mX,mY,mZ;
            unsigned char mButtons[8];
        } mMouse;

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
    Device(Platform platform,Type type);
    virtual ~Device();
    virtual Data* GetData();
    virtual RiResult Acquire();
    virtual RiResult Release();
    virtual RiResult Update();
    virtual Effect* CreateEffect(Effect::Info* pInfo);
    virtual Effect* GetEffect();
    virtual unsigned int GetKeyState(unsigned int keyCode);
    int IsKeyboard();
    int IsMouse();
    int IsPad();
    Info* GetInfo();
    Capabilities* GetCapabilities();
    static void* operator new(unsigned int size);
    static void operator delete(void* memory,unsigned int size);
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

    void* window;
    EnumDeviceCallback mpEnumDevicesCallback;
    unsigned int mEnumDevicesCallbackUserData;
    unsigned int mEventQueueSize;
    unsigned int mMaxNumEffects;
};

class Interface
{
public:
    static Interface* CreateInstance(const ConfigOptions& options);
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

}
