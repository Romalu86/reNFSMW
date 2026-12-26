#include "../Identifiers/FrontEnd.hpp"
#include "../Identifiers/MenuObjects.hpp"
#include "FEJoyInput.hpp"
#include "../Input/ActionQueue.h"
#include "database/FEDatabase.hpp"
#include "FEManager.hpp"
#include "fenginterfaces/FEngInterface.hpp"
#include "menuscreens/common/feKeyboardInput.hpp"
#include "../misc/GameFlow.hpp"
#include "../Sim/Simulation.h"
struct cMapJoyEventToFEPad { ActionID Event;unsigned int FEPadValue;char* Name;int State[4];void ResetState(); };
static cMapJoyEventToFEPad MapJoyEventToFEPad[16]={
    {static_cast<ActionID>(25),FE_PAD_UP,const_cast<char*>("FEPad_Up"),{0,0,0,0}},
    {static_cast<ActionID>(26),FE_PAD_DOWN,const_cast<char*>("FEPad_Down"),{0,0,0,0}},
    {static_cast<ActionID>(27),FE_PAD_LEFT,const_cast<char*>("FEPad_Left"),{0,0,0,0}},
    {static_cast<ActionID>(28),FE_PAD_RIGHT,const_cast<char*>("FEPad_Right"),{0,0,0,0}},
    {static_cast<ActionID>(33),FE_PAD_ACCEPT,const_cast<char*>("FEPad_Accept"),{0,0,0,0}},
    {static_cast<ActionID>(34),FE_PAD_BACK,const_cast<char*>("FEPad_Back"),{0,0,0,0}},
    {static_cast<ActionID>(35),FE_PAD_BACK,const_cast<char*>("FEPad_Back"),{0,0,0,0}},
    {static_cast<ActionID>(36),FE_PAD_START,const_cast<char*>("FEPad_Start"),{0,0,0,0}},
    {static_cast<ActionID>(37),FE_PAD_BUTTON0,const_cast<char*>("FEPad_Button0"),{0,0,0,0}},
    {static_cast<ActionID>(38),FE_PAD_BUTTON1,const_cast<char*>("FEPad_Button1"),{0,0,0,0}},
    {static_cast<ActionID>(39),FE_PAD_BUTTON2,const_cast<char*>("FEPad_Button2"),{0,0,0,0}},
    {static_cast<ActionID>(40),FE_PAD_BUTTON3,const_cast<char*>("FEPad_Button3"),{0,0,0,0}},
    {static_cast<ActionID>(41),FE_PAD_BUTTON4,const_cast<char*>("FEPad_Button4"),{0,0,0,0}},
    {static_cast<ActionID>(42),FE_PAD_BUTTON5,const_cast<char*>("FEPad_Button5"),{0,0,0,0}},
    {static_cast<ActionID>(43),FE_PAD_LEFT_TRIGGER,const_cast<char*>("FEPad_LeftTrigger"),{0,0,0,0}},
    {static_cast<ActionID>(44),FE_PAD_RIGHT_TRIGGER,const_cast<char*>("FEPad_RightTrigger"),{0,0,0,0}},
};
#pragma bss_seg(".bss$209")
cFEngJoyInput* cFEngJoyInput::mInstance;
#pragma bss_seg(MW_ZERO_SECTION)

cFEngJoyInput::cFEngJoyInput()
{
    mActionQ[0]=new ActionQueue(0,FE_KEY_FRONT_END_ACTION_QUEUE,"FEng",false);
    mActionQ[0]->Enable(true);
    mActionQ[0]->IsConnected();
}

void cFEngJoyInput::ClearInputQueue()
{
    if(mActionQ[0]) while(!mActionQ[0]->IsEmpty()) mActionQ[0]->PopAction();
}

void cFEngJoyInput::JoyDisable(JoystickPort port,bool do_flush)
{
    if(port==JOYSTICK_PORT_ALL)
    {
        mActionQ[0]->Enable(false);
        if(do_flush) mActionQ[0]->Flush();
    }
    else
    {
        mActionQ[port]->Enable(false);
        if(do_flush) mActionQ[port]->Flush();
    }
}

bool cFEngJoyInput::IsJoyPluggedIn(JoystickPort port)
{
    return mActionQ[port]->IsConnected();
}

void cFEngJoyInput::JoyEnable(JoystickPort port,bool do_flush)
{
    if(port==JOYSTICK_PORT_ALL)
    {
        if(!mActionQ[0]->IsEnabled())
        {
            mActionQ[0]->Enable(true);
            if(do_flush) mActionQ[0]->Flush();
        }
    }
    else if(port!=JOYSTICK_PORT_NONE && !mActionQ[port]->IsEnabled())
    {
        mActionQ[port]->Enable(true);
        if(do_flush) mActionQ[port]->Flush();
    }
}

bool cFEngJoyInput::IsJoyEnabled(JoystickPort port)
{
    if(port==JOYSTICK_PORT_ALL)
    {
        for(int i=0;i<1;++i) if(!mActionQ[i]->IsEnabled()) return false;
    }
    else if(!mActionQ[port]->IsEnabled()) return false;
    return true;
}

void cFEngJoyInput::SetRequiredJoy(JoystickPort port,bool required)
{
    if(port==JOYSTICK_PORT_ALL) mActionQ[0]->mRequired = required;
    else mActionQ[port]->mRequired = required;
}

void cFEngJoyInput::FlushActions()
{
    if(mActionQ[0]) mActionQ[0]->Flush();
    cMapJoyEventToFEPad* entry=MapJoyEventToFEPad;
    for(int i=16;i>0;--i) (entry++)->State[0]=0;
}

unsigned int cFEngJoyInput::GetJoyPadMask(unsigned char pPadIndex)
{
    unsigned int buttons=0;
    for(int i=0;i<16;++i) if(MapJoyEventToFEPad[i].State[pPadIndex]!=0) buttons|=MapJoyEventToFEPad[i].FEPadValue;
    return buttons;
}

#pragma optimize("y", off)
bool cFEngJoyInput::CheckUnplugged()
{
    bool unplugged=false;
    if(!TheGameFlowManager.IsInGame() && !FEManager::Get()->IsAllowingControllerError())
        SetRequiredJoy(JOYSTICK_PORT_ALL,false);
    else
    {
        bool is_splitscreen=FEDatabase->IsSplitScreenMode();
        is_splitscreen=(Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN) | is_splitscreen;
        JoystickPort player_port1=static_cast<JoystickPort>(FEDatabase->GetPlayersJoystickPort(0));
        JoystickPort player_port2=JOYSTICK_PORT_NONE;
        if(player_port1==JOYSTICK_PORT_NONE) return false;
        if(is_splitscreen) player_port2=static_cast<JoystickPort>(FEDatabase->GetPlayersJoystickPort(1));
        SetRequiredJoy(player_port1,true);
        if(player_port2!=JOYSTICK_PORT_NONE) SetRequiredJoy(player_port2,true);
        FEManager* feManager=FEManager::Get();
        if(!mActionQ[player_port1]->IsConnected()) { feManager->WantControllerError(player_port1);unplugged=true; }
        else if(!is_splitscreen && !cFEng::Get()->IsPackagePushed("ControllerUnplugged.fng")) feManager->ClearControllerError(player_port1);
        if(player_port2!=JOYSTICK_PORT_NONE)
        {
            if(!mActionQ[player_port2]->IsConnected()) { feManager->WantControllerError(player_port2);unplugged=true; }
            else if(!is_splitscreen && !cFEng::Get()->IsPackagePushed("ControllerUnplugged.fng")) feManager->ClearControllerError(player_port2);
        }
    }
    return unplugged;
}
#pragma optimize("", on)

void cFEngJoyInput::HandleJoy()
{
    for(int port=0;port<1;++port)
    {
        if(!mActionQ[port]) continue;
        while(!mActionQ[port]->IsEmpty())
        {
            ActionRef aRef=mActionQ[port]->GetAction();
            if(aRef.ID()==ACTION_PLUGGED)
            {
                bool is_splitscreen=FEDatabase->IsSplitScreenMode();
                is_splitscreen=(Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN) | is_splitscreen;
                JoystickPort player_port1=static_cast<JoystickPort>(FEDatabase->GetPlayersJoystickPort(0));
                JoystickPort player_port2=JOYSTICK_PORT_NONE;
                if(is_splitscreen) player_port2=static_cast<JoystickPort>(FEDatabase->GetPlayersJoystickPort(1));
                if(port==player_port1)
                {
                    if(is_splitscreen && player_port2!=JOYSTICK_PORT_NONE) JoyEnable(player_port2,false);
                }
                else if(port==player_port2 && is_splitscreen && player_port1!=JOYSTICK_PORT_NONE) JoyEnable(player_port1,false);
                JoyEnable(static_cast<JoystickPort>(port),false);
                mActionQ[port]->PopAction();
            }
            else
            {
                mActionQ[port]->IsEnabled();
                for(int j=0;j<16;++j)
                {
                    if(mActionQ[port]->IsConnected())
                    {
                        if(MapJoyEventToFEPad[j].Event==aRef.ID())
                        {
                            MapJoyEventToFEPad[j].State[port]=static_cast<int>(static_cast<long long>(static_cast<double>(aRef.Data())+0.5));
                            if(!gKeyboardManager.IsCapturing())
                            {
                                if(aRef.ID()==FRONTENDACTION_BUTTON2)
                                {
                                    if(aRef.Data()==1.0f) FEManager::Get()->SetEATraxSecondButton();
                                }
                                else if(aRef.ID()==FRONTENDACTION_BUTTON3) FEManager::Get()->SetEATraxFirstButton(aRef.Data()==1.0f);
                            }
                            break;
                        }
                    }
                    else MapJoyEventToFEPad[j].State[port]=0;
                }
                mActionQ[port]->PopAction();
            }
        }
    }
    CheckUnplugged();
}
