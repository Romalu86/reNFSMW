#include "uiQRTrackOptions.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../RaceStarter.hpp"
extern cFrontendDatabase* FEDatabase;

// These widget classes are declared in the original CPP. They do not gain
// separate headers. Compiler-generated destructors are not restored bodies.

class MO_OL_PrivateRoom : public FEToggleWidget
{
public:
    MO_OL_PrivateRoom(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class OL_GameType : public FEToggleWidget
{
public:
    OL_GameType(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class OL_NumPlayers : public FEToggleWidget
{
public:
    OL_NumPlayers(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
private:
    int nMax, nMin;
};

class OL_CollisionDetection : public FEToggleWidget
{
public:
    OL_CollisionDetection(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class OL_PerformanceMatching : public FEToggleWidget
{
public:
    OL_PerformanceMatching(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class OL_UseNOS : public FEToggleWidget
{
public:
    OL_UseNOS(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class OL_DisconnectPercentage : public FEToggleWidget
{
public:
    OL_DisconnectPercentage(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
    eOnlineDisconnectPerc m_eMinDiscThreshold;
};

class NumOpponents : public FEToggleWidget
{
public:
    NumOpponents(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class AISkill : public FEToggleWidget
{
public:
    AISkill(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class CatchUp : public FEToggleWidget
{
public:
    CatchUp(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class TrafficLevel : public FEToggleWidget
{
public:
    TrafficLevel(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class NumLaps : public FEToggleWidget
{
public:
    NumLaps();
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

class TrackDirection : public FEToggleWidget
{
public:
    TrackDirection(bool enabled);
    void Act(const char* parent_pkg, unsigned int data) ;
    void Draw() ;
};

void MO_OL_PrivateRoom::Act(const char* parent_pkg , unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
        FEDatabase->GetOnlineSettings()->IsPrivateRoom = !FEDatabase->GetOnlineSettings()->IsPrivateRoom;
    if (FEDatabase->GetOnlineSettings()->IsPrivateRoom) FEDatabase->GetOnlineSettings()->Passworded = false;
    Update(data);
    Draw();
}

void MO_OL_PrivateRoom::Draw()
{
    FEngSetLanguageHash(GetDataObject(), FEDatabase->GetOnlineSettings()->IsPrivateRoom ? 0x70E01038u : 0x417B25E4u);
    FEngSetLanguageHash(GetTitleObject(), 0x95684A90u);
}

void OL_GameType::Act(const char* parent_pkg , unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
        FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->GetOnlineSettings()->RankedGame;
    Update(data);
    Draw();
}

void OL_GameType::Draw()
{
    if (FEDatabase->GetOnlineSettings()->RaceMode == static_cast<GRace::Type>(-1))
    {
        FEngSetScript(GetTitleObject(), 0x7AB5521Au, true);
        FEngSetScript(GetDataObject(), 0x7AB5521Au, true);
        FEngSetScript("UI_QRModeOptions.fng", 0x7BCD6704u, 0x0016A259u, true);
        FEngSetScript("UI_QRModeOptions.fng", 0x7C51B6D7u, 0x0016A259u, true);
        FEDatabase->GetOnlineSettings()->RankedGame = false;
        Disable();
    }
    FEngSetLanguageHash(GetTitleObject(), 0xFD85BCB4u);
    if (FEDatabase->GetOnlineSettings()->RankedGame)
        FEngSetLanguageHash(GetDataObject(), 0x66CF56AEu);
    else
        FEngSetLanguageHash(GetDataObject(), 0x0E1F1271u);
}

void OL_NumPlayers::Act(const char* parent_pkg, unsigned int data)
{
    int value = FEDatabase->GetOnlineSettings()->MinOnlinePlayers;
    int delta = 0;
    if (data == 0x9120409Eu) delta = -1;
    else if (data == 0xB5971BF1u) delta = 1;
    value += delta;
    if (value > nMax) value = nMin;
    if (value < nMin) value = nMax;
    FEDatabase->GetOnlineSettings()->MinOnlinePlayers = static_cast<unsigned char>(value);
    cFEng::Get()->QueueGameMessage(0x92B703B5u, parent_pkg, 0xFF);
    Update(data);
    Draw();
}

void OL_NumPlayers::Draw()
{
    FEngSetLanguageHash(GetTitleObject(), 0xB755F08Bu);
    FEPrintf(GetDataObject(), "%d", FEDatabase->GetOnlineSettings()->MinOnlinePlayers);
}

void OL_CollisionDetection::Act(const char* parent_pkg, unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
        FEDatabase->GetOnlineSettings()->CollisionDetection = !FEDatabase->GetOnlineSettings()->CollisionDetection;
    cFEng::Get()->QueueGameMessage(0x92B703B5u, parent_pkg, 0xFF);
    Update(data);
    Draw();
}

void OL_CollisionDetection::Draw()
{
    FEngSetLanguageHash(GetDataObject(), FEDatabase->GetOnlineSettings()->CollisionDetection ? 0x417B2604u : 0x70DFE5C2u);
    FEngSetLanguageHash(GetTitleObject(), 0x7712E575u);
}

void OL_PerformanceMatching::Act(const char* parent_pkg, unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
        FEDatabase->GetOnlineSettings()->PerformanceMatching = !FEDatabase->GetOnlineSettings()->PerformanceMatching;
    cFEng::Get()->QueueGameMessage(0x92B703B5u, parent_pkg, 0xFF);
    Update(data);
    Draw();
}

void OL_PerformanceMatching::Draw()
{
    FEngSetLanguageHash(GetDataObject(), FEDatabase->GetOnlineSettings()->PerformanceMatching ? 0x417B2604u : 0x70DFE5C2u);
    FEngSetLanguageHash(GetTitleObject(), 0x711179F7u);
}

void OL_UseNOS::Act(const char* parent_pkg, unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
        FEDatabase->GetOnlineSettings()->UseNOS = !FEDatabase->GetOnlineSettings()->UseNOS;
    cFEng::Get()->QueueGameMessage(0x92B703B5u, parent_pkg, 0xFF);
    Update(data);
    Draw();
}

void OL_UseNOS::Draw()
{
    FEngSetLanguageHash(GetDataObject(), FEDatabase->GetOnlineSettings()->UseNOS ? 0x417B2604u : 0x70DFE5C2u);
    FEngSetLanguageHash(GetTitleObject(), 0x0000C62Eu);
}

void OL_DisconnectPercentage::Act(const char* parent_pkg, unsigned int data)
{
    int value = FEDatabase->GetOnlineSettings()->DisconnectPerc;
    if (data == 0x9120409Eu) { --value; if (value < m_eMinDiscThreshold) value = OLS_DISCONNECT_PERC_ANY; }
    else if (data == 0xB5971BF1u) { ++value; if (value > OLS_DISCONNECT_PERC_ANY) value = m_eMinDiscThreshold; }
    FEDatabase->GetOnlineSettings()->DisconnectPerc = static_cast<eOnlineDisconnectPerc>(value);
    cFEng::Get()->QueueGameMessage(0x92B703B5u, parent_pkg, 0xFF);
    Update(data);
    Draw();
}

void OL_DisconnectPercentage::Draw()
{
    unsigned int hash = 0;
    switch (FEDatabase->GetOnlineSettings()->DisconnectPerc)
    {
    case OLS_DISCONNECT_PERC_5: hash = 0xD1A127C5u; break;
    case OLS_DISCONNECT_PERC_10: hash = 0x05C62011u; break;
    case OLS_DISCONNECT_PERC_15: hash = 0x05C62016u; break;
    case OLS_DISCONNECT_PERC_20: hash = 0x05C62032u; break;
    case OLS_DISCONNECT_PERC_25: hash = 0x05C62037u; break;
    case OLS_DISCONNECT_PERC_50: hash = 0x05C62095u; break;
    case OLS_DISCONNECT_PERC_ANY: hash = 0x7105FB23u; break;
    }
    FEngSetLanguageHash(GetDataObject(), hash);
    FEngSetLanguageHash(GetTitleObject(), 0xA1E78997u);
}

void NumOpponents::Act(const char* parent_pkg, unsigned int data)
{
    int players = FEDatabase->iNumPlayers;
    int value = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumOpponents;
    if (data == 0x9120409Eu) { --value; if (value < 1) value = 4 - players; }
    else if (data == 0xB5971BF1u) { ++value; if (value > 4 - players) value = 1; }
    FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumOpponents = static_cast<unsigned char>(value);
    if (FEDatabase->RaceMode == static_cast<GRace::Type>(3))
    {
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumLaps = static_cast<unsigned char>(value);
        cFEng::Get()->QueueGameMessage(0x92B703B5u, parent_pkg, 0xFF);
    }
    Update(data);
    Draw();
}

void NumOpponents::Draw()
{
    FEngSetLanguageHash(GetTitleObject(), 0x3384A679u);
    FEPrintf(GetDataObject(), "%d", FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumOpponents);
}

void AISkill::Act(const char* parent_pkg , unsigned int data)
{
    int value = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->AISkill;
    if (data == 0x9120409Eu) { --value; if (value < 0) value = 2; }
    else if (data == 0xB5971BF1u) { ++value; if (value > 2) value = 0; }
    FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->AISkill = static_cast<unsigned char>(value);
    Update(data);
    Draw();
}

void AISkill::Draw()
{
    unsigned int hash = 0;
    switch (FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->AISkill)
    {
    case 0: hash = 0x61973E01u; break;
    case 1: hash = 0x3747F6D0u; break;
    case 2: hash = 0x6198E2EEu; break;
    }
    FEngSetLanguageHash(GetTitleObject(), 0x4D156786u);
    FEngSetLanguageHash(GetDataObject(), hash);
}

void TrafficLevel::Act(const char* parent_pkg , unsigned int data)
{
    int value = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->TrafficDensity;
    if (data == 0x9120409Eu) { --value; if (value < 0) value = 3; }
    else if (data == 0xB5971BF1u) { ++value; if (value > 3) value = 0; }
    FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->TrafficDensity = static_cast<unsigned char>(value);
    Update(data);
    Draw();
}

void TrafficLevel::Draw()
{
    unsigned int hash = 0;
    switch (FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->TrafficDensity)
    {
    case 0: hash = 0x8CDC3937u; break;
    case 1: hash = 0x73C615A3u; break;
    case 2: hash = 0xA2CCA838u; break;
    case 3: hash = 0x61D1C5A5u; break;
    }
    FEngSetLanguageHash(GetDataObject(), hash);
    FEngSetLanguageHash(GetTitleObject(), 0xEB9DFC09u);
}

void CatchUp::Act(const char* parent_pkg , unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->CatchUp = !FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->CatchUp;
    Update(data);
    Draw();
}

void CatchUp::Draw()
{
    if (FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->CatchUp)
        FEngSetLanguageHash(GetDataObject(), 0x417B2604u);
    else FEngSetLanguageHash(GetDataObject(), 0x70DFE5C2u);
    FEngSetLanguageHash(GetTitleObject(), 0x8B8E913Au);
}

void NumLaps::Act(const char* parent_pkg , unsigned int data)
{
    int value;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) value = FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps;
    else value = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumLaps;
    if (data == 0x9120409Eu) { --value; if (value < 1) value = 8; }
    else if (data == 0xB5971BF1u) { ++value; if (value > 8) value = 1; }
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = static_cast<unsigned char>(value);
    else FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumLaps = static_cast<unsigned char>(value);
    Update(data);
    Draw();
}

void NumLaps::Draw()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        FEPrintf(GetDataObject(), "%d", FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps);
    else FEPrintf(GetDataObject(), "%d", FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->NumLaps);
    FEngSetLanguageHash(GetTitleObject(), 0x48494E83u);
}

void TrackDirection::Act(const char* parent_pkg , unsigned int data)
{
    if (data == 0x9120409Eu || data == 0xB5971BF1u)
    {
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
            FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection = FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection == 0;
        else FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->TrackDirection = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->TrackDirection == 0;
    }
    Update(data);
    Draw();
}

void TrackDirection::Draw()
{
    unsigned char direction;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) direction = FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection;
    else direction = FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->TrackDirection;
    if (direction == 0) FEngSetLanguageHash(GetDataObject(), 0xDE6EFF34u);
    else FEngSetLanguageHash(GetDataObject(), 0xA1CD823Eu);
    FEngSetLanguageHash(GetTitleObject(), 0xA88FFEB4u);
}

void UIQRTrackOptions::LoadOnlineDefaults()
{
    FEDatabase->GetOnlineSettings()->RankedGame = !FEDatabase->IsLANMode();
    FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection = 0;
    FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = FEDatabase->GetOnlineSettings()->RaceMode == static_cast<GRace::Type>(1) ? 3 : 1;
    FEDatabase->GetOnlineSettings()->UseNOS = true;
    FEDatabase->GetOnlineSettings()->CollisionDetection = true;
    FEDatabase->GetOnlineSettings()->PerformanceMatching = true;
    FEDatabase->GetOnlineSettings()->DisconnectPerc = OLS_DISCONNECT_PERC_ANY;
    FEDatabase->GetOnlineSettings()->IsPrivateRoom = false;
    FEDatabase->GetOnlineSettings()->MinOnlinePlayers = 2;
}

void UIQRTrackOptions::SetOnlineTogglesProperties()
{
    bool online = FEDatabase->IsOnlineMode();
    if (!online && !FEDatabase->IsLANMode()) return;
    int last = FEDatabase->GetOnlineSettings()->RaceMode == static_cast<GRace::Type>(1) ? 6 : 5;
    if (FEDatabase->GetOnlineSettings()->RankedGame)
    {
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection = 0;
        FEDatabase->GetOnlineSettings()->UseNOS = true;
        FEDatabase->GetOnlineSettings()->CollisionDetection = true;
        FEDatabase->GetOnlineSettings()->PerformanceMatching = true;
        if (FEDatabase->GetOnlineSettings()->RaceMode == static_cast<GRace::Type>(1)) FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = 3;
        FEDatabase->GetOnlineSettings()->MinOnlinePlayers = 2;
        for (int id = 2; id <= last; ++id)
        {
            FEWidget* widget = GetWidget(id);
            if (widget) { widget->Draw(); widget->Disable(); }
        }
    }
    else
    {
        if (online) last += 2;
        for (int id = 2; id <= last; ++id)
        {
            FEWidget* widget = GetWidget(id);
            if (widget) widget->Enable();
        }
    }
}

MO_OL_PrivateRoom::MO_OL_PrivateRoom(bool enabled) : FEToggleWidget(enabled)
{}

OL_GameType::OL_GameType(bool enabled) : FEToggleWidget(enabled)
{}

OL_NumPlayers::OL_NumPlayers(bool enabled) : FEToggleWidget(enabled)
{
    nMax = cOnlineSettings::MaxOnlinePlayers;
    nMin = FEDatabase->GetOnlineSettings()->MinOnlinePlayers;
}

OL_CollisionDetection::OL_CollisionDetection(bool enabled) : FEToggleWidget(enabled)
{}

OL_PerformanceMatching::OL_PerformanceMatching(bool enabled) : FEToggleWidget(enabled)
{}

OL_UseNOS::OL_UseNOS(bool enabled) : FEToggleWidget(enabled)
{}

OL_DisconnectPercentage::OL_DisconnectPercentage(bool enabled) : FEToggleWidget(enabled)
{
    m_eMinDiscThreshold = FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc;
    FEDatabase->GetOnlineSettings()->DisconnectPerc = OLS_DISCONNECT_PERC_ANY;
}

NumOpponents::NumOpponents(bool enabled) : FEToggleWidget(enabled)
{}

AISkill::AISkill(bool enabled) : FEToggleWidget(enabled)
{}

CatchUp::CatchUp(bool enabled) : FEToggleWidget(enabled)
{}

TrafficLevel::TrafficLevel(bool enabled) : FEToggleWidget(enabled)
{}

NumLaps::NumLaps() : FEToggleWidget(true)
{}

TrackDirection::TrackDirection(bool enabled) : FEToggleWidget(enabled)
{}

#include "../../../../online/LobbyUsers.hpp"
#include <cstdarg>
#include <new>
#include <utility>
char* GetLocalizedString(unsigned int);
eOnlineDisconnectPerc GetDiconnectPercentageThreshold(const int&);

template<class T>
static T* CreateTrackOption()
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(); }
    catch (...) { ::operator delete[](memory); throw; }
}
template<class T, class A0>
static T* CreateTrackOption(A0 a0)
{
    void* memory = ::operator new[](sizeof(T));
    if (!memory) return 0;
    try { return ::new(memory) T(a0); }
    catch (...) { ::operator delete[](memory); throw; }
}
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};

void UIQRTrackOptions::BoilerPlateOnline(const bool& includeLaps)
{
    if (FEDatabase->IsLANMode()) AddToggleOption(::new ("OL_GameType",0) OL_GameType(false),true);
    else AddToggleOption(::new ("OL_GameType",0) OL_GameType(true),true);
    if (includeLaps) AddToggleOption(::new ("NumLaps",0) NumLaps(), true);
    AddToggleOption(::new ("OL_UseNOS",0) OL_UseNOS(true), true);
    AddToggleOption(::new ("OL_CollisionDetection",0) OL_CollisionDetection(true), true);
    AddToggleOption(::new ("OL_PerformanceMatching",0) OL_PerformanceMatching(true), true);
    AddToggleOption(::new ("OL_NumPlayers",0) OL_NumPlayers(true), true);
    if (!FEDatabase->IsLANMode())
    {
        AddToggleOption(::new ("OL_DisconnectPercentage",0) OL_DisconnectPercentage(true), true);
        AddToggleOption(::new ("MO_OL_PrivateRoom",0) MO_OL_PrivateRoom(true), true);
    }
}

void UIQRTrackOptions::SetupCircuit()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        BoilerPlateOnline(true);
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = 3;
        return;
    }
    if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
    AddToggleOption(::new ("NumLaps",0) NumLaps(), true);
    AddToggleOption(::new ("TrafficLevel",0) TrafficLevel(true), true);
    if (!FEDatabase->IsSplitScreenMode())
    {
        AddToggleOption(::new ("NumOpponents",0) NumOpponents(true), true);
        AddToggleOption(::new ("AISkill",0) AISkill(true), true);
        AddToggleOption(::new ("CatchUp",0) CatchUp(true), true);
    }
}

void UIQRTrackOptions::SetupSprint()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        BoilerPlateOnline(false);
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = 1;
        return;
    }
    if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
    AddToggleOption(::new ("TrafficLevel",0) TrafficLevel(true), true);
    if (!FEDatabase->IsSplitScreenMode())
    {
        AddToggleOption(::new ("NumOpponents",0) NumOpponents(true), true);
        AddToggleOption(::new ("AISkill",0) AISkill(true), true);
        AddToggleOption(::new ("CatchUp",0) CatchUp(true), true);
    }
}

void UIQRTrackOptions::SetupDrag()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        BoilerPlateOnline(false);
        FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps = 1;
        return;
    }
    if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
    if (!FEDatabase->IsSplitScreenMode())
    {
        AddToggleOption(::new ("NumOpponents",0) NumOpponents(true), true);
        AddToggleOption(::new ("AISkill",0) AISkill(true), true);
        AddToggleOption(::new ("CatchUp",0) CatchUp(true), true);
    }
}

void UIQRTrackOptions::SetupKnockout()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        BoilerPlateOnline(false);
        if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
        AddToggleOption(::new ("NumLaps",0) NumLaps(), true);
        return;
    }
    if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
    AddToggleOption(::new ("NumOpponents",0) NumOpponents(true), true);
    unsigned int laps = AddToggleOption(::new ("NumLaps",0) NumLaps(), true);
    unsigned int script = FEHashUpper("GREY");
    static_cast<FEToggleWidget*>(GetWidget(laps))->SetDisableScript(script);
    GetWidget(laps)->Disable();
    AddToggleOption(::new ("TrafficLevel",0) TrafficLevel(true), true);
    AddToggleOption(::new ("AISkill",0) AISkill(true), true);
    AddToggleOption(::new ("CatchUp",0) CatchUp(true), true);
}

void UIQRTrackOptions::SetupSpeedTrap()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        BoilerPlateOnline(false);
        if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
        return;
    }
    if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
    AddToggleOption(::new ("TrafficLevel",0) TrafficLevel(true), true);
    if (!FEDatabase->IsSplitScreenMode())
    {
        AddToggleOption(::new ("NumOpponents",0) NumOpponents(true), true);
        AddToggleOption(::new ("AISkill",0) AISkill(true), true);
        AddToggleOption(::new ("CatchUp",0) CatchUp(true), true);
    }
}

void UIQRTrackOptions::SetupTollbooth()
{
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        BoilerPlateOnline(false);
        if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
    }
    else
    {
        if (race->GetCanBeReversed()) AddToggleOption(::new ("TrackDirection",0) TrackDirection(true), true);
        AddToggleOption(::new ("TrafficLevel",0) TrafficLevel(true), true);
    }
}

void UIQRTrackOptions::Setup()
{
    unsigned int title = 0;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) title = 0x7DADEE33u;
    else
    {
        switch (static_cast<int>(race->GetRaceType()))
        {
        case 0: title = 0xB80BFC8Au; break;
        case 1: title = 0xA6ED015Du; break;
        case 2: title = 0xEC86E188u; break;
        case 3: title = 0x0CC959B8u; break;
        case 4: title = 0x141EDFE1u; break;
        case 5: title = 0xF2745852u; break;
        }
    }
    FEngSetLanguageHash(GetPackageName(), 0x42ADB44Cu, title);
    GRace::Type type;
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
    {
        type = FEDatabase->GetOnlineSettings()->RaceMode;
        LoadOnlineDefaults();
        int percentage = 0;
        FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc = OLS_DISCONNECT_PERC_ANY;
        if (FEDatabase->IsLANMode()) m_boDisconnectPercAvail = true;
        else if (!m_boDisconnectPercAvail)
        {
            if (GetDisconnectPercentage(&percentage) != 0)
            {
                if (!msgHandle)
                    msgHandle = DialogInterface::ShowOneButton(GetPackageName(), "", dialog_info,
                        0x1A294DADu, 0x1FAB5998u, 0x1FAB5998u, GetLocalizedString(0x59B40454u));
                return;
            }
            m_boDisconnectPercAvail = true;
            if (msgHandle) DialogInterface::DismissDialog(msgHandle);
            FEDatabase->GetOnlineSettings()->CurrPlayerDisconnectPerc = GetDiconnectPercentageThreshold(percentage);
        }
    }
    else type = FEDatabase->RaceMode;
    switch (static_cast<int>(type))
    {
    case 0: SetupSprint(); break;
    case 2: SetupDrag(); break;
    case 3: SetupKnockout(); break;
    case 4: SetupTollbooth(); break;
    case 5: SetupSpeedTrap(); break;
    default: SetupCircuit(); break;
    }
    if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode()) SetOnlineTogglesProperties();
    SetInitialOption(0);
}

void UIQRTrackOptions::NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2)
{
    UIWidgetMenu::NotificationMessage(message, object, param1, param2);
    switch (message)
    {
    case 0x406415E3u:
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
        {
            GRaceCustom* custom = GRaceDatabase::Get().AllocCustomRace(race);
            custom->SetCopsEnabled(false);
            RaceSettings* settings = FEDatabase->GetQuickRaceSettings(race->GetRaceType());
            FEDatabase->FillCustomRace(custom, settings);
            if (FEDatabase->IsSplitScreenMode()) custom->SetNumOpponents(1);
            GRaceDatabase::Get().SetStartupRace(custom, static_cast<GRace::Context>(0));
            GRaceDatabase::Get().FreeCustomRace(custom);
        }
        if (!FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode())
            cFEng::Get()->QueuePackageSwitch(FEDatabase->IsSplitScreenMode() ? "PressStart.fng" : "Car_Select.fng", 0, 0, false);
        else
        {
            FEWidget* selected = pCurrentOption;
            if (selected == GetWidget(EnterPasswordId)) return;
            selected = pCurrentOption;
            if (selected == GetWidget(ConfirmPasswordId)) return;
            const char* password = FEDatabase->GetOnlineSettings()->Password;
            if ((bStrLen(password) < 3 || bStrLen(FEDatabase->GetOnlineSettings()->Password) > 12) &&
                FEDatabase->GetOnlineSettings()->Passworded == true)
            {
                DialogInterface::ShowOk(GetPackageName(), "", dialog_alert, 0xD29A1A18u, 3, 12);
                return;
            }
            if (bStrCmp(FEDatabase->GetOnlineSettings()->VerifyPassword, FEDatabase->GetOnlineSettings()->Password) &&
                FEDatabase->GetOnlineSettings()->Passworded == true)
            {
                DialogInterface::ShowOk(GetPackageName(), "", dialog_alert, 0xFF99D845u);
                return;
            }
            cFEng::Get()->QueuePackageSwitch("OL_GameRoom.fng", 0, 0, false);
        }
        return;
    case 0x1FAB5998u:
        if (msgHandle) DialogInterface::DismissDialog(msgHandle);
        m_boDisconnectPercAvail = true;
        Setup();
        return;
    case 0x4EBED0A1u:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle = 0;
        }
        if (m_code)
            msgHandle = DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                0x417B2601u, 0x1FAB5998u, 0x1FAB5998u, GetLocalizedString(0xF77B0D99u));
        else Setup();
        return;
    case 0x9120409Eu:
    case 0xB5971BF1u:
        if (FEDatabase->IsOnlineMode() && !FEDatabase->IsLANMode() && pCurrentOption &&
            pCurrentOption == GetWidget(1)) SetOnlineTogglesProperties();
        return;
    case 0x911AB364u:
        cFEng::Get()->QueuePackageSwitch("Track_Select.fng", 0, 0, false);
        return;
    case 0xC98356BAu:
        if (onlineTogglesRefreshPending_)
        {
            onlineTogglesRefreshPending_ = false;
            SetOnlineTogglesProperties();
        }
        return;
    case 0xC519BFC4u:
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, 0x70E01038u, 0x417B25E4u,
            0xD05FC3A3u, 0x34DC1BCFu, 0x34DC1BCFu, first_dialog_button2, GetLocalizedString(0x8AEF5AE8u));
        return;
    case 0xD05FC3A3u:
        FEDatabase->DefaultRaceSettings();
        if (FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
        {
            LoadOnlineDefaults();
            Reset();
            onlineTogglesRefreshPending_ = true;
        }
        for (int i = 0; i < Options.CountElements(); ++i)
            static_cast<FEWidget*>(Options.GetNode(i))->Draw();
        return;
    case 0xDA5B8712u:
    {
        FEWidget* selected = pCurrentOption;
        FEWidget* password = GetWidget(EnterPasswordId);
        FEWidget* confirm = GetWidget(ConfirmPasswordId);
        if (selected == password)
            bStrNCpy(FEDatabase->GetOnlineSettings()->Password, static_cast<FEInputWidget*>(selected)->GetInputText(), 12);
        else if (selected == confirm)
            FEDatabase->GetOnlineSettings()->SetGameVerifyPassword(static_cast<FEInputWidget*>(selected)->GetInputText());
        return;
    }
    default: return;
    }
}


UIQRTrackOptions::UIQRTrackOptions(ScreenConstructorData* data):UIWidgetMenu(data)
{
    onlineTogglesRefreshPending_=false;m_code=0;msgHandle=0;m_boDisconnectPercAvail=false;
    cFrontendDatabase* database=FEDatabase;
    GRace::Type mode=database->RaceMode;
    GRaceDatabase& races=GRaceDatabase::Get();
    RaceSettings* settings=database->GetQuickRaceSettings(mode);
    race=races.GetRaceFromHash(settings->EventHash);iMaxWidgetsOnScreen=9;Setup();
}


unsigned int UIQRTrackOptions::GetDisconnectPercentage(int* percentage)
{
    PlayerDataT stats;
    int result=LobbyUsers::Instance().GetMyUserStats(stats,GetExtendedStatsCB,this);
    if(result!=0) {
        if(result<0) {
            if(msgHandle) DialogInterface::DismissDialog(msgHandle);
            const char* package=GetPackageName();
            const char* text=GetLocalizedString(0xF77B0D99u);
            msgHandle=DialogInterface::ShowOneButton(package,"",dialog_alert,0x417B2601u,0x1FAB5998u,0x1FAB5998u,text);
        }
        return static_cast<unsigned int>(result);
    }
    if(stats.GetTotalGamesPlayed(3)<20u) *percentage=0;
    else *percentage=static_cast<int>(stats.GetTotalDisconnectPercentage());
    return 0;
}


void UIQRTrackOptions::GetExtendedStatsCB(LobbyApiMsgT* message,void* context)
{
    UIQRTrackOptions* screen=static_cast<UIQRTrackOptions*>(context);
    if(!screen->m_boDisconnectPercAvail) {
        screen->m_code=message->code;
        cFEng::Get()->QueueGameMessage(0x4EBED0A1u,screen->GetPackageName(),0xFFu);
    }
}
