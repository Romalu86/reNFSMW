#pragma once
class EAXCop;
namespace Speech {
class SpeechFlow {
public:
    SpeechFlow();
    virtual ~SpeechFlow();
    virtual void Update() = 0;
    virtual bool IsTransitionable() = 0;
    virtual void ChangeStateTo(int new_state);
    virtual int GetState();
    virtual void Reset();
    virtual bool IsBusy();
    virtual void OnCopAdded(EAXCop* cop);
    virtual void OnCopRemoved(EAXCop* cop);
    int mState, mLastState, mBusy;
private:
    SpeechFlow(const SpeechFlow& speechFlow);
    SpeechFlow& operator=(const SpeechFlow& other);
};
}

inline int Speech::SpeechFlow::GetState()
{
    return mState;
}

inline void Speech::SpeechFlow::Reset()
{
    ChangeStateTo(-1);
    mBusy = 0;
}

inline bool Speech::SpeechFlow::IsBusy()
{
    return static_cast<bool>(mBusy);
}

inline Speech::SpeechFlow::SpeechFlow() : mState(0), mLastState(-1), mBusy(0)
{

}

inline Speech::SpeechFlow::~SpeechFlow()
{

}
