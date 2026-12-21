#include "SpeechFlow.h"




void Speech::SpeechFlow::ChangeStateTo(int new_state)
{
    int state = mState;
    mState = new_state;
    if (new_state != state) mLastState = state;
}


void Speech::SpeechFlow::OnCopAdded(EAXCop* cop )
{

}


void Speech::SpeechFlow::OnCopRemoved(EAXCop* cop )
{

}
