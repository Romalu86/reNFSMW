#pragma once
#include "actiondata.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/UQueue.h"
#include "../misc/Timer.hpp"
#include "../../libs/support/utility/FastMem.h"

class InputMapping;
class InputDevice;
class IOModule;

class ActionQueue : public UTL::Collections::Listable<ActionQueue, 20>
{
    friend class IOModule;
    friend class cFEngJoyInput;
    enum eState { AQS_DISABLED, AQS_ENABLED };
    UCircularQueue<ActionData, 50> fQueue;
    int mPort;
    eState mState;
    InputMapping* mMappings;
    unsigned int mConfig;
    const char* mQueueName;
    int mUniqueID;
    bool mConnected;
    bool mRequired;
    static bool sInJoylogFrame;
    Timer mActionTime;
    Timer mActivationTime;
    static Timer mLastAnyActionTime;
public:
    ActionQueue(bool required);
    ActionQueue(int port, unsigned int config, const char* name, bool required);
    ~ActionQueue();
    const char* GetName() { return mQueueName; }
    bool IsRequired() const;
    void SetRequired(bool required);
    bool IsEmpty();
    ActionRef GetAction();
    void PopAction();
    void Flush();
    void SetConfig(unsigned int config, const char* name);
    bool IsValid() const;
    void SetPort(int port);
    int GetPort() const { return mPort; }
    bool IsActive() const
    {
        return IsEnabled() && IsConnected() && mMappings != 0;
    }
    bool IsEnabled() const;
    void Enable(bool enabled);
    ActionRef operator[](int index);
    int Size();
    Timer LastActionTime() const { return mActionTime; }
    Timer ActivationTime() const;
    static Timer LastAnyActionTime();
    unsigned int GetConfig() const;
    bool IsConnected() const;
    bool ReceiveAction(ActionData& action);
    static void BeginJoylogFrame();
    static void EndJoylogFrame();
    static void* operator new(unsigned int size) { return gFastMem.Alloc(size, 0); }
    static void operator delete(void* memory, unsigned int size)
    {
        if (memory) gFastMem.Free(memory, size, 0);
    }
private:
    ActionQueue(const ActionQueue& actionQueue);
    ActionQueue& operator=(const ActionQueue& other);
    void IO_SetConnected(bool plugged);
    void IO_Flush();
    void IO_UpdateFromDevice();
    void Init(int port, unsigned int config);
    void PrintHeader();
    void FetchCurrentValues(InputDevice* device);
    static ActionQueue* FindActionQueue(int id);
    static ActionQueue* FindActionQueue(unsigned int config, int port);
    static int AssignUniqueID();
    static unsigned int ConvertFromChar(char* string, int size);
    void OnActivationChange();
};
