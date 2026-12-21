#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/input.h"
#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/system.h"
#include "../../../indep/libs/allocator/1.5.0/include/allocator/iallocator.h"
#include "PcInputForceBackend.hpp"
#include <cstring>
#include <new>
#include <cstdint>

// Original RealCore/RealInput SDK behavior. PC implementation class/file names
// are descriptive where only the common API spelling is present in PS2 debug.
// These SDK definitions have no recovered game-author credit.
namespace
{
EA::Allocator::IAllocator* inputAllocator;
RealInput::Interface* inputSingleton;
unsigned int nextJoystickId;

void ReleaseInputAllocator()
{
    if(inputAllocator)
    {
        inputAllocator->Release();
        inputAllocator=0;
    }
}
void SetInputAllocator(EA::Allocator::IAllocator* allocator)
{
    ReleaseInputAllocator();
    inputAllocator=allocator;
    inputAllocator->AddRef();
}
void* AllocateInputMemory(unsigned int size,unsigned int arrayAlignment=0)
{
    EA::TagValuePair tags[4];
    for(unsigned int i=0;i<4;++i)
    {
        tags[i].mTag=i+1;
        tags[i].mValue.mInt=0;
        tags[i].mNext=i ? &tags[i-1]:0;
    }
    tags[2].mValue.mSize=arrayAlignment;
    return inputAllocator->Alloc(size,tags[3]);
}
void FreeInputMemory(void* memory,unsigned int size)
{
    inputAllocator->Free(memory,size);
}

struct InputEventNode
{
    RealInput::Event event;
    InputEventNode* next;
};
class InputEventQueue
{
public:
    explicit InputEventQueue(unsigned int count);
    virtual ~InputEventQueue();
    void ResetRead();
    RealInput::Event* Get();
    RealInput::RiResult Add(const RealInput::Event&);
    static void operator delete(void* memory,unsigned int size) { FreeInputMemory(memory,size); }
private:
    unsigned int capacity;
    InputEventNode* nodes;
    InputEventNode* writeCursor;
    InputEventNode* readCursor;
};

InputEventQueue::InputEventQueue(unsigned int count):capacity(count)
{
    unsigned int* allocation=static_cast<unsigned int*>(AllocateInputMemory(count*sizeof(InputEventNode)+4,4));
    InputEventNode* first=0;
    if(allocation)
    {
        *allocation=count;
        first=reinterpret_cast<InputEventNode*>(allocation+1);
        for(unsigned int i=0;i<count;++i) ::new(static_cast<void*>(first+i)) InputEventNode;
    }
    nodes=writeCursor=readCursor=first;
    for(int i=0;i<static_cast<int>(count)-1;++i) nodes[i].next=nodes+i+1;
    nodes[static_cast<int>(count)-1].next=nodes;
}
InputEventQueue::~InputEventQueue()
{
    if(nodes)
    {
        unsigned int* allocation=reinterpret_cast<unsigned int*>(nodes)-1;
        for(unsigned int i=*allocation;i!=0;--i) nodes[i-1].~InputEventNode();
        FreeInputMemory(allocation,0);
    }
    capacity=0;
}
void InputEventQueue::ResetRead() { readCursor=writeCursor; }
RealInput::Event* InputEventQueue::Get()
{
    if(readCursor==writeCursor) return 0;
    InputEventNode* current=readCursor;
    readCursor=current->next;
    return &current->event;
}
RealInput::RiResult InputEventQueue::Add(const RealInput::Event& event)
{
    writeCursor->event=event;
    InputEventNode* next=writeCursor->next;
    if(next==readCursor) return RealInput::RI_EVENT_QUEUE_FULL;
    writeCursor=next;
    return RealInput::RI_OK;
}

class InputInterfaceState:public RealInput::Interface
{
public:
    explicit InputInterfaceState(const RealInput::ConfigOptions&);
    virtual ~InputInterfaceState();
    int AddRef() ;
    int Release() ;
    void Update() ;
    RealInput::Device* GetPad()  { return pad; }
    RealInput::Device* GetMouse()  { return mouse; }
    RealInput::Device* GetKeyboard()  { return keyboard; }
    RealInput::Event* GetEvent()  { return eventQueue ? eventQueue->Get():0; }
    bool AddDevice(RealInput::Device*);
    bool RemoveDevice(RealInput::Device*);
    const RealInput::ConfigOptions& GetOptions() const { return options; }
    InputEventQueue* GetQueue() { return eventQueue; }
    static void* operator new(unsigned int size) { return AllocateInputMemory(size); }
    static void operator delete(void* memory,unsigned int size) { FreeInputMemory(memory,size); }
protected:
    RealInput::ConfigOptions options;
    int references;
    RealInput::Device* devices[32];
    int deviceCount;
    RealInput::Device* mouse;
    RealInput::Device* keyboard;
    RealInput::Device* pad;
    InputEventQueue* eventQueue;
};

class WindowsInputDevice;
class InputEffectState:public RealInput::Effect
{
public:
    InputEffectState();
    virtual ~InputEffectState() {}
    void Start()  {}
    void Stop()  {}
    Status GetStatus()  { return status; }
    RealInput::Device* GetDevice()  { return device; }
    void GetInfo(Info* output)  { if(output) std::memcpy(output,&info,sizeof(info)); }
    void SetInfo(Info*)  {}
    virtual void Assign(RealInput::Device*,const Info*);
    virtual void ReleaseSlot() { assigned=false; }
    bool IsAssigned() const { return assigned; }
protected:
    Info info;
    RealInput::Device* device;
    Status status;
    bool assigned;
};
class WindowsInputEffect:public InputEffectState
{
public:
    WindowsInputEffect():nativeEffect(0) {}
    ~WindowsInputEffect() ;
    void Start() ;
    void Stop() ;
    Status GetStatus() ;
    void SetInfo(Info*) ;
    void Assign(RealInput::Device*,const Info*) ;
private:
    IDirectInputEffect* nativeEffect;
};
class WindowsInputInterface:public InputInterfaceState
{
public:
    explicit WindowsInputInterface(const RealInput::ConfigOptions&);
    ~WindowsInputInterface() ;
    IDirectInput8A* GetNativeInput() { return nativeInput; }
    WindowsInputEffect* FindFreeEffect();
private:
    void EnumerateDevices();
    static BOOL CALLBACK Enumerate(const DIDEVICEINSTANCEA*,void*);
    IDirectInput8A* nativeInput;
    WindowsInputEffect* effects;
};
class WindowsInputDevice:public RealInput::Device
{
public:
    WindowsInputDevice(RealInput::Device::Type type,WindowsInputInterface* owner)
        :RealInput::Device(RealInput::PLATFORM_PC,type),owner(owner) {}
    ~WindowsInputDevice() ;
    RealInput::RiResult Acquire() ;
    RealInput::RiResult Release() ;
    RealInput::RiResult Update()  { return RealInput::RI_OK; }
    IDirectInputDevice8A* GetNativeDevice() { return nativeDevice; }
protected:
    IDirectInputDevice8A* Configure(const DIDEVICEINSTANCEA*,const DIDATAFORMAT*);
    WindowsInputInterface* owner;
    IDirectInputDevice8A* nativeDevice;
};
class WindowsMouseInput:public WindowsInputDevice
{
public:
    WindowsMouseInput(WindowsInputInterface*,const DIDEVICEINSTANCEA*);
    ~WindowsMouseInput() ;
    RealInput::RiResult Update() ;
};
class WindowsKeyboardInput:public WindowsInputDevice
{
public:
    WindowsKeyboardInput(WindowsInputInterface*,const DIDEVICEINSTANCEA*);
    ~WindowsKeyboardInput() ;
    RealInput::RiResult Update() ;
    unsigned int GetKeyState(unsigned int key)  { return mData.mKeyboard.mMap[key]; }
};
class WindowsJoystickInput:public WindowsInputDevice
{
public:
    WindowsJoystickInput(WindowsInputInterface*,const DIDEVICEINSTANCEA*);
    ~WindowsJoystickInput() ;
    RealInput::RiResult Update() ;
    RealInput::Effect* CreateEffect(RealInput::Effect::Info*) ;
    RealInput::Effect* GetEffect()  { return effect; }
private:
    static BOOL CALLBACK EnumerateEffects(const DIEFFECTINFOA*,void*);
    DIDEVCAPS capabilities;
    WindowsInputEffect* effect;
    unsigned int hasWindow;
    unsigned int connectedEventSent;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(InputEventNode)==40,"Native event ring node extent");
static_assert(sizeof(InputEventQueue)==20,"Native event ring owner extent");
static_assert(sizeof(InputInterfaceState)==0xB4,"Native interface state extent");
static_assert(sizeof(WindowsInputInterface)==0xBC,"Native Windows input interface extent");
static_assert(sizeof(WindowsInputDevice)==0x46C,"Native Windows device extent");
static_assert(sizeof(WindowsJoystickInput)==0x4A4,"Native Windows joystick extent");
static_assert(sizeof(InputEffectState)==0x78,"Native effect state extent");
static_assert(sizeof(WindowsInputEffect)==0x7C,"Native Windows effect extent");
#endif

InputInterfaceState::InputInterfaceState(const RealInput::ConfigOptions& config)
    :options(config),references(1),deviceCount(0),mouse(0),keyboard(0),pad(0),eventQueue(0)
{
    std::memset(devices,0,sizeof(devices));
    void* memory=AllocateInputMemory(sizeof(InputEventQueue));
    eventQueue=memory ? ::new(memory) InputEventQueue(options.mEventQueueSize):0;
}
InputInterfaceState::~InputInterfaceState()
{
    if(eventQueue) delete eventQueue;
    while(deviceCount>0) if(devices[0]) delete devices[0];
    deviceCount=0;
}
int InputInterfaceState::AddRef() { return ++references; }
int InputInterfaceState::Release()
{
    const int result=--references;
    if(result) return result;
    if(this==inputSingleton) inputSingleton=0;
    delete this;
    ReleaseInputAllocator();
    return 0;
}
void InputInterfaceState::Update()
{
    if(eventQueue) eventQueue->ResetRead();
    for(int i=0;i<deviceCount;++i) if(devices[i]) devices[i]->Update();
}
bool InputInterfaceState::AddDevice(RealInput::Device* device)
{
    if(deviceCount>=32) return false;
    devices[deviceCount++]=device;
    switch(device->GetInfo()->mType)
    {
        case RealInput::Device::TYPE_KEYBOARD:keyboard=device;break;
        case RealInput::Device::TYPE_MOUSE:mouse=device;break;
        case RealInput::Device::TYPE_PAD:pad=device;break;
        default:break;
    }
    return true;
}
bool InputInterfaceState::RemoveDevice(RealInput::Device* device)
{
    if(!device) return false;
    int i=0;
    while(i<deviceCount && devices[i]!=device) ++i;
    if(i==deviceCount) return false;
    devices[i]=devices[--deviceCount];
    if(pad==device) pad=0;
    if(keyboard==device) keyboard=0;
    if(mouse==device) mouse=0;
    return true;
}
WindowsInputInterface::WindowsInputInterface(const RealInput::ConfigOptions& options)
    :InputInterfaceState(options),nativeInput(0),effects(0)
{
    if(options.mMaxNumEffects)
    {
        unsigned int* allocation=static_cast<unsigned int*>(AllocateInputMemory(options.mMaxNumEffects*sizeof(WindowsInputEffect)+4,4));
        if(allocation)
        {
            *allocation=options.mMaxNumEffects;
            effects=reinterpret_cast<WindowsInputEffect*>(allocation+1);
            for(unsigned int i=0;i<options.mMaxNumEffects;++i) ::new(static_cast<void*>(effects+i)) WindowsInputEffect;
        }
    }
    if(DirectInput8Create(GetModuleHandleA(0),0x800,IID_IDirectInput8A,reinterpret_cast<void**>(&nativeInput),0)==0)
        EnumerateDevices();
    nextJoystickId=0;
}
WindowsInputInterface::~WindowsInputInterface()
{
    if(effects)
    {
        unsigned int* allocation=reinterpret_cast<unsigned int*>(effects)-1;
        if(*allocation)
        {
            for(unsigned int i=*allocation;i!=0;--i) effects[i-1].~WindowsInputEffect();
            FreeInputMemory(allocation,0);
        }
        else ::operator delete[](allocation);
    }
    if(nativeInput) { nativeInput->Release();nativeInput=0; }
}
WindowsInputEffect* WindowsInputInterface::FindFreeEffect()
{
    if(effects)
        for(unsigned int i=0;i<options.mMaxNumEffects;++i)
            if(!effects[i].IsAssigned()) return effects+i;
    return 0;
}
void WindowsInputInterface::EnumerateDevices()
{
    nativeInput->EnumDevices(0,Enumerate,this,1);
}
BOOL CALLBACK WindowsInputInterface::Enumerate(const DIDEVICEINSTANCEA* description,void* context)
{
    WindowsInputInterface* manager=static_cast<WindowsInputInterface*>(context);
    RealInput::Device* device=0;
    const unsigned int type=description->dwDevType&255u;
    if(type==0x12)
    {
        void* memory=AllocateInputMemory(sizeof(WindowsMouseInput));
        device=memory ? ::new(memory) WindowsMouseInput(manager,description):0;
    }
    else if(type==0x13)
    {
        void* memory=AllocateInputMemory(sizeof(WindowsKeyboardInput));
        device=memory ? ::new(memory) WindowsKeyboardInput(manager,description):0;
    }
    else if(type>0x13 && type<=0x18)
    {
        void* memory=AllocateInputMemory(sizeof(WindowsJoystickInput));
        device=memory ? ::new(memory) WindowsJoystickInput(manager,description):0;
        device->GetInfo()->mJoypadID=nextJoystickId++;
    }
    if(device && manager->options.mpEnumDevicesCallback)
        if(!manager->options.mpEnumDevicesCallback(device,manager->options.mEnumDevicesCallbackUserData,manager))
            delete device;
    return DIENUM_CONTINUE;
}

void ClearInputEventPayload(RealInput::Event& event)
{
    // The native copy excludes the event vptr; only these eight words escape.
    event.mpDevice=0;
    event.mType=RealInput::Event::TYPE_CONNECTED;
    event.mObject=RealInput::Event::OBJECT_UNKNOWN;
    event.mObjectIndex=event.mTimestamp=event.mVirtKey=event.mASCIIKey=event.mKeyState=0;
}
RealInput::RiResult WindowsMouseInput::Update()
{
    WindowsInputDevice::Update();
    if(!nativeDevice) return RealInput::RI_NO_DIRECTINPUT_DEVICE;
    DIMOUSESTATE2 current={};
    if(nativeDevice->GetDeviceState(sizeof(current),&current)!=0)
    {
        Acquire();
        return RealInput::RI_OK;
    }
    InputEventQueue* queue=owner->GetQueue();
    if(!queue) return RealInput::RI_OK;
    RealInput::Event event;
    ClearInputEventPayload(event);
    event.mpDevice=this;
    event.mTimestamp=static_cast<unsigned int>(TIMER_gettick());
    if(current.lX || current.lY || current.lZ)
    {
        mData.mMouse.mX=current.lX;
        mData.mMouse.mY=current.lY;
        mData.mMouse.mZ=current.lZ;
        event.mType=RealInput::Event::TYPE_CHANGE;
        event.mObject=RealInput::Event::OBJECT_MDIRECTION;
        queue->Add(event);
    }
    for(unsigned int i=0;i<8;++i)
        if(current.rgbButtons[i]!=mData.mMouse.mButtons[i])
        {
            mData.mMouse.mButtons[i]=current.rgbButtons[i];
            event.mType=current.rgbButtons[i] ? RealInput::Event::TYPE_PRESSED:RealInput::Event::TYPE_RELEASED;
            event.mObject=RealInput::Event::OBJECT_BUTTON;
            event.mObjectIndex=i;
            queue->Add(event);
        }
    return RealInput::RI_OK;
}

unsigned int enumeratedInputEffects;
BOOL CALLBACK WindowsJoystickInput::EnumerateEffects(const DIEFFECTINFOA* description,void*)
{
    const GUID* guids[]={&GUID_ConstantForce,&GUID_RampForce,&GUID_Square,&GUID_Sine,&GUID_Triangle,
        &GUID_SawtoothUp,&GUID_SawtoothDown,&GUID_Spring,&GUID_Damper,&GUID_Inertia,&GUID_Friction,&GUID_CustomForce};
    const unsigned int masks[]={1,2,4,8,16,32,64,256,512,1024,2048,4096};
    for(unsigned int i=0;i<12;++i)
        if(std::memcmp(&description->guid,guids[i],sizeof(GUID))==0) enumeratedInputEffects|=masks[i];
    return DIENUM_CONTINUE;
}
WindowsJoystickInput::WindowsJoystickInput(WindowsInputInterface* manager,const DIDEVICEINSTANCEA* description)
    :WindowsInputDevice(TYPE_PAD,manager)
{
    connectedEventSent=0;
    hasWindow=owner->GetOptions().window ? 1:0;
    Configure(description,&c_dfDIJoystick2);
    capabilities.dwSize=sizeof(capabilities);
    if(nativeDevice->GetCapabilities(&capabilities)>=0)
    {
        unsigned int* words=mCapabilities.objectRepresentation;
        words[0]=capabilities.dwAxes;
        words[1]=capabilities.dwPOVs;
        words[2]=capabilities.dwButtons;
        words[3]=(words[3]&~3u)|((capabilities.dwFlags>>7)&2u)|(capabilities.dwFlags&1u);
    }
    DIPROPDWORD property={{sizeof(DIPROPDWORD),sizeof(DIPROPHEADER),0,0},0};
    nativeDevice->SetProperty(DIPROP_AUTOCENTER,&property.diph);
    Acquire();
    std::memset(&mData,0,sizeof(mData));
    effect=0;
    mCapabilities.objectRepresentation[4]=0;
    if(mCapabilities.objectRepresentation[3]&2u)
    {
        enumeratedInputEffects=0;
        nativeDevice->EnumEffects(EnumerateEffects,0,0);
        mCapabilities.objectRepresentation[4]=enumeratedInputEffects;
    }
    owner->AddDevice(this);
}
WindowsJoystickInput::~WindowsJoystickInput()
{
    if(effect) effect->ReleaseSlot();
    Release();
    owner->RemoveDevice(this);
}
RealInput::Effect* WindowsJoystickInput::CreateEffect(RealInput::Effect::Info* info)
{
    if(!(mCapabilities.objectRepresentation[3]&2u)) return 0;
    effect=static_cast<WindowsInputInterface*>(inputSingleton)->FindFreeEffect();
    effect->Assign(this,info);
    return effect;
}
RealInput::RiResult WindowsJoystickInput::Update()
{
    WindowsInputDevice::Update();
    if(!nativeDevice) return RealInput::RI_NO_DIRECTINPUT_DEVICE;
    if(nativeDevice->Poll()<0)
    {
        WindowsInputDevice::Acquire();
        return RealInput::RI_OK;
    }
    DIJOYSTATE2 current;
    if(nativeDevice->GetDeviceState(sizeof(current),&current)!=0)
        return RealInput::RI_FAILED_GETTING_DEVICE_STATE;
    InputEventQueue* queue=owner->GetQueue();
    if(!queue) return RealInput::RI_OK;
    RealInput::Event event;
    ClearInputEventPayload(event);
    event.mpDevice=this;
    event.mTimestamp=static_cast<unsigned int>(TIMER_gettick());
    if(!connectedEventSent)
    {
        event.mType=RealInput::Event::TYPE_CONNECTED;
        queue->Add(event);
        connectedEventSent=1;
    }
    const int position[3]={current.lX,current.lY,current.lZ};
    if(std::memcmp(position,mData.mJoystick.position,sizeof(position))!=0)
    {
        std::memcpy(mData.mJoystick.position,position,sizeof(position));
        event.mType=RealInput::Event::TYPE_CHANGE;
        event.mObject=RealInput::Event::OBJECT_DIRECTIONLEFT;
        event.mObjectIndex=0;
        queue->Add(event);
    }
    const int rotation[3]={current.lRx,current.lRy,current.lRz};
    if(std::memcmp(rotation,mData.mJoystick.rotation,sizeof(rotation))!=0)
    {
        std::memcpy(mData.mJoystick.rotation,rotation,sizeof(rotation));
        event.mType=RealInput::Event::TYPE_CHANGE;
        event.mObject=RealInput::Event::OBJECT_DIRECTIONRIGHT;
        queue->Add(event);
    }
    for(unsigned int i=0;i<2;++i)
        if(current.rglSlider[i]!=mData.mJoystick.slider[i])
        {
            mData.mJoystick.slider[i]=current.rglSlider[i];
            event.mType=RealInput::Event::TYPE_CHANGE;
            event.mObject=RealInput::Event::PcSlider;
            event.mObjectIndex=i;
            queue->Add(event);
        }
    for(unsigned int i=0;i<mCapabilities.objectRepresentation[1];++i)
        if(current.rgdwPOV[i]!=mData.mJoystick.pov[i])
        {
            mData.mJoystick.pov[i]=current.rgdwPOV[i];
            event.mType=RealInput::Event::TYPE_CHANGE;
            event.mObject=RealInput::Event::PcPov;
            event.mObjectIndex=i;
            queue->Add(event);
        }
    for(unsigned int i=0;i<mCapabilities.objectRepresentation[2];++i)
        if(current.rgbButtons[i]!=mData.mJoystick.buttons[i])
        {
            mData.mJoystick.buttons[i]=current.rgbButtons[i];
            event.mType=current.rgbButtons[i] ? RealInput::Event::TYPE_PRESSED:RealInput::Event::TYPE_RELEASED;
            event.mObject=RealInput::Event::OBJECT_BUTTON;
            event.mObjectIndex=i;
            queue->Add(event);
        }
    return RealInput::RI_OK;
}

void TranslatePressedKey(unsigned int scan,unsigned int virtualKey,unsigned int& ascii)
{
    ascii=0;
    if(scan==0x9C) ascii=13;
    if(scan==0xB5 || (scan>=0xC7 && scan<=0xC9) || scan==0xCB || scan==0xCD || (scan>=0xCF && scan<=0xD3))
        virtualKey=scan;
    switch(virtualKey)
    {
        case 8:case 9:case 13:case 27:case 32:ascii=virtualKey;break;
        case 0x6A:ascii='*';break;
        case 0x6B:ascii='+';break;
        case 0x6D:ascii='-';break;
        case 0xB5:ascii='/';break;
        default:break;
    }
    if((virtualKey>='A' && virtualKey<='Z') || (virtualKey>='0' && virtualKey<='9')) ascii=virtualKey;
    if(!(::GetKeyState(0x14)&1) && ascii>='A' && ascii<='Z') ascii+=32;
    // Native tests the low byte's sign, not an invented replacement mask.
    if(static_cast<signed char>(::GetKeyState(0x10))<0)
    {
        if(virtualKey>='0' && virtualKey<='9')
        {
            static const unsigned char shiftedDigits[]={')','!','@','#','$','%','^','&','*','('};
            ascii=shiftedDigits[virtualKey-'0'];
        }
        else switch(virtualKey)
        {
            case 0xBA:ascii=':';break;case 0xBB:ascii='+';break;case 0xBC:ascii='<';break;
            case 0xBD:ascii='_';break;case 0xBE:ascii='>';break;case 0xBF:ascii='?';break;
            case 0xC0:ascii='~';break;case 0xDB:ascii='{';break;case 0xDC:ascii='|';break;
            case 0xDD:ascii='}';break;case 0xDE:ascii='"';break;
            default:
                if(ascii>='A' && ascii<='Z') ascii+=32;
                else if(ascii>='a' && ascii<='z') ascii-=32;
                break;
        }
    }
    else switch(virtualKey)
    {
        case 0xBA:ascii=';';break;case 0xBB:ascii='=';break;case 0xBC:ascii=',';break;
        case 0xBD:ascii='-';break;case 0xBE:ascii='.';break;case 0xBF:ascii='/';break;
        case 0xC0:ascii='`';break;case 0xDB:ascii='[';break;case 0xDC:ascii='\\';break;
        case 0xDD:ascii=']';break;case 0xDE:ascii='\'';break;default:break;
    }
    if(::GetKeyState(0x90)&1) switch(virtualKey)
    {
        case 0xC:ascii='5';break;case 0x21:ascii='9';break;case 0x22:ascii='3';break;
        case 0x23:ascii='1';break;case 0x24:ascii='7';break;case 0x25:ascii='4';break;
        case 0x26:ascii='8';break;case 0x27:ascii='6';break;case 0x28:ascii='2';break;
        case 0x2D:ascii='0';break;case 0x2E:ascii='.';break;default:break;
    }
}
RealInput::RiResult WindowsKeyboardInput::Update()
{
    WindowsInputDevice::Update();
    if(!nativeDevice) return RealInput::RI_NO_DIRECTINPUT_DEVICE;
    unsigned char current[256]={};
    if(nativeDevice->GetDeviceState(sizeof(current),current)!=0)
    {
        Acquire();
        return RealInput::RI_OK;
    }
    // Reserve the two Enter keys for a mode change until the key is released.
    static bool suppressEnter[2];
    const bool altHeld = ((current[DIK_LMENU] | current[DIK_RMENU]) & 0x80u)!=0;
    const unsigned int enterKeys[] = {DIK_RETURN, DIK_NUMPADENTER};
    for (unsigned int index=0; index<2; ++index)
    {
        const unsigned int scan=enterKeys[index];
        if (!(current[scan]&0x80u))
            suppressEnter[index]=false;
        else if (altHeld)
            suppressEnter[index]=true;
        if (suppressEnter[index])
            current[scan]=0;
    }
    InputEventQueue* queue=owner->GetQueue();
    if(!queue) return RealInput::RI_OK;
    RealInput::Event event;
    ClearInputEventPayload(event);
    event.mpDevice=this;
    event.mTimestamp=static_cast<unsigned int>(TIMER_gettick());
    for(unsigned int key=0;key<256;++key)
        if(current[key]!=mData.mKeyboard.mMap[key])
        {
            mData.mKeyboard.mMap[key]=current[key];
            event.mObject=RealInput::Event::OBJECT_BUTTON;
            event.mObjectIndex=key;
            event.mType=(current[key]&0x80u) ? RealInput::Event::TYPE_PRESSED:RealInput::Event::TYPE_RELEASED;
            event.mASCIIKey=0;
            unsigned int keyState=0;
            event.mVirtKey=MapVirtualKeyExA(key,1,GetKeyboardLayout(0))&255u;
            if(mData.mKeyboard.mMap[0x2A] || mData.mKeyboard.mMap[0x36]) keyState|=1;
            if(mData.mKeyboard.mMap[0x1D] || mData.mKeyboard.mMap[0x9D]) keyState|=2;
            if(mData.mKeyboard.mMap[0x38] || mData.mKeyboard.mMap[0xB8]) keyState|=4;
            if(current[key]&0x80u) TranslatePressedKey(key,event.mVirtKey,event.mASCIIKey);
            event.mKeyState=keyState;
            queue->Add(event);
        }
    return RealInput::RI_OK;
}
IDirectInputDevice8A* WindowsInputDevice::Configure(const DIDEVICEINSTANCEA* description,const DIDATAFORMAT* format)
{
    if(owner->GetNativeInput()->CreateDevice(description->guidInstance,&nativeDevice,0)!=0) return 0;
    mInfo.directInputDevice=nativeDevice;
    DIDEVICEINSTANCEA information={};
    information.dwSize=sizeof(information);
    if(nativeDevice->GetDeviceInfo(&information)==0)
    {
        std::memcpy(mInfo.instanceName,information.tszInstanceName,259);
        std::memcpy(mInfo.productName,information.tszProductName,259);
    }
    if(nativeDevice->SetDataFormat(format)!=0) return 0;
    if(owner->GetOptions().window)
        if(nativeDevice->SetCooperativeLevel(static_cast<HWND>(owner->GetOptions().window),5)!=0) return 0;
    return nativeDevice;
}
RealInput::RiResult WindowsInputDevice::Acquire()
{
    HRESULT result=nativeDevice->Acquire();
    if(result==0) return RealInput::RI_OK;
    if(result==static_cast<HRESULT>(0x8007001Eu))
    {
        do { result=nativeDevice->Acquire();THREAD_yield(0); }
        while(result==static_cast<HRESULT>(0x8007001Eu));
    }
    return RealInput::RI_ACQUIRE_FAILED;
}
RealInput::RiResult WindowsInputDevice::Release()
{
    if(nativeDevice)
    {
        nativeDevice->Unacquire();
        if(nativeDevice) { nativeDevice->Release();nativeDevice=0; }
    }
    return RealInput::RI_OK;
}
WindowsInputDevice::~WindowsInputDevice()
{
    Release();
    if(nativeDevice) { ::operator delete[](nativeDevice);nativeDevice=0; }
}
WindowsMouseInput::WindowsMouseInput(WindowsInputInterface* manager,const DIDEVICEINSTANCEA* description)
    :WindowsInputDevice(TYPE_MOUSE,manager)
{
    Configure(description,&c_dfDIMouse2);
    Acquire();
    std::memset(&mData.mMouse,0,sizeof(mData.mMouse));
    owner->AddDevice(this);
}
WindowsMouseInput::~WindowsMouseInput() { Release();owner->RemoveDevice(this); }
WindowsKeyboardInput::WindowsKeyboardInput(WindowsInputInterface* manager,const DIDEVICEINSTANCEA* description)
    :WindowsInputDevice(TYPE_KEYBOARD,manager)
{
    Configure(description,&c_dfDIKeyboard);
    std::memset(&mData.mKeyboard,0,sizeof(mData.mKeyboard));
    Acquire();
    std::memset(&mData.mKeyboard,0,sizeof(mData.mKeyboard));
    owner->AddDevice(this);
}
WindowsKeyboardInput::~WindowsKeyboardInput() { Release();owner->RemoveDevice(this); }
}

namespace RealInput
{
Interface* Interface::CreateInstance(const ConfigOptions& options)
{
    if(!inputSingleton)
    {
        SetInputAllocator(options.mAllocator);
        void* memory=AllocateInputMemory(sizeof(WindowsInputInterface));
        inputSingleton=memory ? ::new(memory) WindowsInputInterface(options):0;
    }
    return inputSingleton;
}
Interface::~Interface() {}
int Interface::AddRef() { return 0; }
int Interface::Release() { return 0; }
void Interface::Update() {}
Device* Interface::GetPad() { return 0; }
Device* Interface::GetMouse() { return 0; }
Device* Interface::GetKeyboard() { return 0; }
Event* Interface::GetEvent() { return 0; }
Event::Event():mpDevice(0),mType(TYPE_RELEASED),mObject(OBJECT_UNKNOWN),mObjectIndex(0),mTimestamp(0) {}
Event::~Event() {}
Device::Device() { InitData(); }
Device::Device(Platform platform,Type type)
{
    InitData();
    mInfo.mPlatform=platform;
    mInfo.mType=type;
}
void Device::InitData()
{
    std::memset(&mInfo,0,sizeof(mInfo));
    std::memset(&mCapabilities,0,sizeof(mCapabilities));
}
Device::~Device() {}
Device::Data* Device::GetData() { return &mData; }
RiResult Device::Acquire() { return RI_OK; }
RiResult Device::Release() { return RI_OK; }
RiResult Device::Update() { return RI_OK; }
Effect* Device::CreateEffect(Effect::Info*) { return 0; }
Effect* Device::GetEffect() { return 0; }
unsigned int Device::GetKeyState(unsigned int) { return 0; }
int Device::IsKeyboard() { return mInfo.mType==TYPE_KEYBOARD; }
int Device::IsMouse() { return mInfo.mType==TYPE_MOUSE; }
int Device::IsPad() { return mInfo.mType==TYPE_PAD; }
Device::Info* Device::GetInfo() { return &mInfo; }
Device::Capabilities* Device::GetCapabilities() { return &mCapabilities; }
void* Device::operator new(unsigned int size) { return AllocateInputMemory(size); }
void Device::operator delete(void* memory,unsigned int size) { FreeInputMemory(memory,size); }
Effect::Effect() {}
Effect::~Effect() {}
void Effect::Start() {}
void Effect::Stop() {}
Effect::Status Effect::GetStatus() { return STATUS_STOPPED; }
Device* Effect::GetDevice() { return 0; }
void Effect::GetInfo(Info*) {}
void Effect::SetInfo(Info*) {}
void* Effect::operator new(unsigned int size) { return AllocateInputMemory(size); }
void Effect::operator delete(void* memory,unsigned int size) { FreeInputMemory(memory,size); }
void* Effect::operator new[](unsigned int size) { return AllocateInputMemory(size,4); }
void Effect::operator delete[](void* memory) { FreeInputMemory(memory,0); }
}

namespace
{
InputEffectState::InputEffectState():device(0),status(STATUS_STOPPED),assigned(false)
{
    // Native Info initialization writes the first80bytes only. The remaining
    // six words belong to the real104-byte copied value and stay uninitialized.
    const unsigned int defaults[20]={1,10000,10000,1000000,0,0,~0u,~0u,1,2,0,1,2,0,0,0,0,0,0,0};
    std::memcpy(info.objectRepresentation,defaults,sizeof(defaults));
}
void InputEffectState::Assign(RealInput::Device* assignedDevice,const Info* description)
{
    status=STATUS_STOPPED;
    device=assignedDevice;
    std::memcpy(&info,description,sizeof(info));
    assigned=true;
}
void WindowsInputEffect::Assign(RealInput::Device* assignedDevice,const Info* description)
{
    InputEffectState::Assign(assignedDevice,description);
    nativeEffect=0;
    SetInfo(const_cast<Info*>(description));
}
void WindowsInputEffect::SetInfo(Info* description)
{
    std::memcpy(&info,description,sizeof(info));
    const unsigned int* words=description->objectRepresentation;
    const GUID* guid=&GUID_ConstantForce;
    DIEFFECT parameters={};
    parameters.dwSize=sizeof(parameters);
    parameters.dwFlags=2;
    parameters.dwDuration=words[3];
    parameters.dwSamplePeriod=words[5];
    parameters.dwGain=words[1];
    parameters.dwTriggerButton=words[6]==~0u ? ~0u:words[6]+0x30u;
    parameters.dwTriggerRepeatInterval=words[7];
    DICONSTANTFORCE constant={};
    DIRAMPFORCE ramp={};
    DIPERIODIC periodic={};
    DICONDITION condition={};
    DICUSTOMFORCE custom={};
    switch(static_cast<int>(words[0]))
    {
        case 1:
            constant.lMagnitude=static_cast<int>(words[2]);
            parameters.cbTypeSpecificParams=sizeof(constant);
            parameters.lpvTypeSpecificParams=&constant;
            break;
        case 2:
            guid=&GUID_RampForce;
            ramp.lStart=static_cast<int>(words[20]);
            ramp.lEnd=static_cast<int>(words[21]);
            parameters.cbTypeSpecificParams=sizeof(ramp);
            parameters.lpvTypeSpecificParams=&ramp;
            break;
        case 4:case 8:case 16:case 32:case 64:
            if(words[0]==4) guid=&GUID_Square;
            else if(words[0]==8) guid=&GUID_Sine;
            else if(words[0]==16) guid=&GUID_Triangle;
            else if(words[0]==32) guid=&GUID_SawtoothUp;
            else guid=&GUID_SawtoothDown;
            periodic.dwMagnitude=words[20];
            periodic.lOffset=static_cast<int>(words[21]);
            periodic.dwPhase=words[22];
            periodic.dwPeriod=words[23];
            parameters.cbTypeSpecificParams=sizeof(periodic);
            parameters.lpvTypeSpecificParams=&periodic;
            break;
        case 256:case 512:case 1024:case 2048:
            if(words[0]==256) guid=&GUID_Spring;
            else if(words[0]==512) guid=&GUID_Damper;
            else if(words[0]==1024) guid=&GUID_Inertia;
            else guid=&GUID_Friction;
            condition.lOffset=static_cast<int>(words[20]);
            condition.lPositiveCoefficient=static_cast<int>(words[21]);
            condition.lNegativeCoefficient=static_cast<int>(words[22]);
            condition.dwPositiveSaturation=words[23];
            condition.dwNegativeSaturation=words[24];
            condition.lDeadBand=static_cast<int>(words[25]);
            parameters.cbTypeSpecificParams=sizeof(condition);
            parameters.lpvTypeSpecificParams=&condition;
            break;
        case 4096:
            guid=&GUID_CustomForce;
            custom.cChannels=words[9];
            custom.dwSamplePeriod=words[21];
            custom.cSamples=words[20];
            custom.rglForceData=reinterpret_cast<LONG*>(static_cast<std::uintptr_t>(words[22]));
            parameters.cbTypeSpecificParams=sizeof(custom);
            parameters.lpvTypeSpecificParams=&custom;
            break;
        default:break;
    }
    if(words[8]==1) parameters.dwFlags=0x12;
    else if(words[8]==2) parameters.dwFlags=0x22;
    else if(words[8]==3) parameters.dwFlags=0x42;
    DWORD axisOffsets[3]={0,4,8};
    DWORD axes[3];
    LONG directions[3];
    for(unsigned int i=0;i<3;++i)
    {
        axes[i]=axisOffsets[words[10+i]];
        directions[i]=static_cast<int>(words[13+i]);
    }
    parameters.cAxes=words[9];
    parameters.rgdwAxes=axes;
    parameters.rglDirection=directions;
    DIENVELOPE envelope;
    if(words[17] || words[19])
    {
        envelope.dwSize=sizeof(envelope);
        envelope.dwAttackLevel=words[16];
        envelope.dwAttackTime=words[17];
        envelope.dwFadeLevel=words[18];
        envelope.dwFadeTime=words[19];
        parameters.lpEnvelope=&envelope;
    }
    bool restart=false;
    if(nativeEffect)
    {
        DWORD effectStatus;
        nativeEffect->GetEffectStatus(&effectStatus);
        if(effectStatus&1)
        {
            nativeEffect->Stop();
            status=STATUS_STOPPED;
            restart=true;
        }
        nativeEffect->Release();
    }
    static_cast<WindowsInputDevice*>(device)->GetNativeDevice()->CreateEffect(*guid,&parameters,&nativeEffect,0);
    if(restart) Start();
}
WindowsInputEffect::~WindowsInputEffect()
{
    if(nativeEffect)
    {
        DWORD effectStatus;
        nativeEffect->GetEffectStatus(&effectStatus);
        if(effectStatus&1)
        {
            nativeEffect->Stop();
            status=STATUS_STOPPED;
        }
        nativeEffect->Release();
    }
    // Both releases occur in the original destructor; retain their exact order.
    if(nativeEffect) { nativeEffect->Release();nativeEffect=0; }
}
RealInput::Effect::Status WindowsInputEffect::GetStatus()
{
    if(nativeEffect)
    {
        DWORD effectStatus;
        nativeEffect->GetEffectStatus(&effectStatus);
        status=static_cast<Status>(effectStatus&1);
    }
    return status;
}
void WindowsInputEffect::Start()
{
    if(!nativeEffect) return;
    HRESULT result=nativeEffect->Start(1,0);
    if(result==static_cast<HRESULT>(0x8007000Cu) || result==static_cast<HRESULT>(0x8007001Eu)
       || result==static_cast<HRESULT>(0x80040205u))
    {
        if(GetDevice()->Acquire()!=RealInput::RI_OK) return;
        result=nativeEffect->Start(1,0);
    }
    if(result==0) status=STATUS_PLAYING;
}
void WindowsInputEffect::Stop()
{
    if(nativeEffect)
    {
        DWORD effectStatus;
        nativeEffect->GetEffectStatus(&effectStatus);
        if((effectStatus&1) && nativeEffect->Stop()==0) status=STATUS_STOPPED;
    }
}
}
