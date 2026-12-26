#include "../world/RaceParameters.hpp"
#include "../misc/GameFlow.hpp"
#include "RaceStarter.hpp"
#include "database/FEDatabase.hpp"
#include "../camera/Camera.hpp"
#include "../online/ConnectionCore.hpp"
#include "../online/NetworkCore.hpp"
#include "../world/OnlineManager.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
extern RaceParameters TheRaceParameters;

void RaceStarter::StartRace()
{ TheRaceParameters.InitWithDefaults();TheRaceParameters.bOnlineRace=false;TheRaceParameters.TrackNumber=2000;TheGameFlowManager.UnloadFrontend(); }

void RaceStarter::StartCareerFreeRoam()
{ if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)TheGameFlowManager.UnloadFrontend();else TheGameFlowManager.LoadTrack(); }

extern int OnlineEnabled,OnlineIsServer,SkipFEOnlineNumExpectedRemotePlayers;
extern unsigned int SkipFEOnlineHostAddr,SkipFEOnlineClientAddr[3];
extern int SkipFETrackNumber,SkipFENumPlayerCars,SkipFENumAICars,SkipFENumLaps;
extern int SkipFEMaxCops,SkipFEPoint2Point,SkipFEDamageEnabled;
extern int SkipFEPovType1,SkipFEControllerConfig1,SkipFEControllerConfig2;
extern float SkipFETrafficOncoming;
extern eTrackDirection SkipFETrackDirection;
extern RaceTypes SkipFERaceType;
extern eOpponentStrength SkipFEDifficulty;
ePlayerSettingsCameras GetPlayerCameraFromPOVType(POVTypes type);
extern "C" int DirtyAddrFromHostAddr(DirtyAddrT* destination,const void* source);

void RaceStarter::StartSkipFERace()
{
    int track_num=SkipFETrackNumber;
    if (OnlineEnabled) TheRaceParameters.bOnlineRace=true;
    TheRaceParameters.TrafficOncoming=SkipFETrafficOncoming;
    TheRaceParameters.NumLapsInRace=SkipFENumLaps;
    TheRaceParameters.TrackNumber=track_num;
    TheRaceParameters.nMaxCops=SkipFEMaxCops;
    TheRaceParameters.TrackDirection=SkipFETrackDirection;
    TheRaceParameters.RaceType=SkipFERaceType;
    TheRaceParameters.Point2Point=SkipFEPoint2Point;
    TheRaceParameters.OpponentStrength=SkipFEDifficulty;
    TheRaceParameters.CopStrength=SkipFEDifficulty;
    TheRaceParameters.NumPlayerCars=SkipFENumPlayerCars;
    TheRaceParameters.NumAICars=SkipFENumAICars;
    TheRaceParameters.PlayerStartPosition[1]=static_cast<signed char>(
        static_cast<unsigned char>(SkipFENumAICars)+2u);
    TheRaceParameters.DamageEnabled=SkipFEDamageEnabled!=0;
    TheRaceParameters.PlayerStartPosition[0]=static_cast<signed char>(
        static_cast<unsigned char>(SkipFENumAICars)+1u);
    if (SkipFEControllerConfig1!=-1)
        FEDatabase->GetPlayerSettings(0)->Config=static_cast<eControllerConfig>(SkipFEControllerConfig1);
    if (SkipFEControllerConfig2!=-1)
        FEDatabase->GetPlayerSettings(0)->Config=static_cast<eControllerConfig>(SkipFEControllerConfig2);
    FEDatabase->GetPlayerSettings(0)->CurCam=GetPlayerCameraFromPOVType(static_cast<POVTypes>(SkipFEPovType1));
    FEDatabase->GetPlayerSettings(1)->CurCam=GetPlayerCameraFromPOVType(static_cast<POVTypes>(SkipFEPovType1));
    for (int kk=0;kk<TheRaceParameters.NumPlayerCars;++kk)
        TheRaceParameters.PlayerJoyports[kk]=FEDatabase->GetPlayersJoystickPort(kk);
    TheRaceParameters.BoostScale[0]=1.0f;
    TheRaceParameters.BoostScale[1]=1.0f;
    TheRaceParameters.NumDriverInfo=0;
    if (OnlineEnabled) InitSkipFEOnline();
    else if (TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND)
        TheGameFlowManager.UnloadFrontend();
    else TheGameFlowManager.LoadTrack();
}

void RaceStarter::InitSkipFEOnline()
{
    NetworkCore::Instance().Init();
    while (!NetworkCore::MyIPAddress()) THREAD_yield(0);
    ConnectionCore::Instance().Init(SkipFEOnlineNumExpectedRemotePlayers+1,0,0);
    if (OnlineIsServer)
        ConnectionCore::Instance().HostSession(static_cast<int>(NetworkCore::MyIPAddress()),3);
    else
    {
        ConnApiUserInfoT hostInfo;
        bStrCpy(hostInfo.strName,"TheHost");
        hostInfo.uLocalAddr=SkipFEOnlineHostAddr;
        hostInfo.uAddr=SkipFEOnlineHostAddr;
        DirtyAddrFromHostAddr(&hostInfo.DirtyAddr,&SkipFEOnlineHostAddr);
        ConnectionCore::Instance().JoinSession(hostInfo,static_cast<int>(SkipFEOnlineHostAddr),3);
    }
    for (int i=0;i<3;++i)
    {
        if (SkipFEOnlineClientAddr[i])
        {
            ConnApiUserInfoT client;
            bSPrintf(client.strName,"Client%d",i);
            client.uLocalAddr=SkipFEOnlineClientAddr[i];
            client.uAddr=SkipFEOnlineClientAddr[i];
            DirtyAddrFromHostAddr(&client.DirtyAddr,&client.uAddr);
            ConnectionCore::Instance().AddPlayer(client);
        }
    }
    while (ConnectionCore::Instance().GetNumConnectedPlayers()<SkipFEOnlineNumExpectedRemotePlayers)
        THREAD_yield(0);
    TheOnlineManager.StartLobby();
}

#include "../world/CarInfo.hpp"
#include "../Gameplay/GRaceDatabase.h"

void RaceStarter::SetupOnlineRace()
{
    const unsigned int eventHash=FEDatabase->GetOnlineSettings()->GetRaceSettings()->EventHash;
    GRaceParameters* raceParameters=GRaceDatabase::Get().GetRaceFromHash(eventHash);
    TheRaceParameters.bOnlineRace=true;
    TheRaceParameters.TrackNumber=2000;
    TheRaceParameters.TrackDirection=static_cast<eTrackDirection>(FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection);
    TheRaceParameters.TrafficDensity=eTRAFFICDENSITY_LOW;
    TheRaceParameters.TrafficOncoming=0.5f;
    TheRaceParameters.RaceType=RACE_TYPE_NONE;
    TheRaceParameters.Point2Point=0;
    TheRaceParameters.NumLapsInRace=FEDatabase->GetOnlineSettings()->RaceMode==static_cast<GRace::Type>(1)?FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps:1;
    TheRaceParameters.NumPlayerCars=1;
    TheRaceParameters.NumAICars=0;
    TheRaceParameters.nMaxCops=FEDatabase->GetOnlineSettings()->GetRaceSettings()->CopDensity>0?9:0;
    TheRaceParameters.DamageEnabled=true;
    TheRaceParameters.OpponentStrength=eOPPONENTSTRENGTH_LOW;
    TheRaceParameters.CopStrength=eOPPONENTSTRENGTH_LOW;
    TheRaceParameters.PlayerStartPosition[0]=1;
    TheRaceParameters.PlayerStartPosition[1]=2;
    TheRaceParameters.BoostScale[0]=1.0f;
    TheRaceParameters.BoostScale[1]=1.0f;
    TheRaceParameters.NumDriverInfo=0;
    for(int player=0;player<TheRaceParameters.NumPlayerCars;++player)
        TheRaceParameters.PlayerJoyports[player]=FEDatabase->GetPlayersJoystickPort(player);
    for(int player=0;player<TheRaceParameters.NumPlayerCars;++player) {
        RideInfo ride;
        FEDatabase->BuildCurrentRideForPlayer(player,&ride);
        DriverInfo driver(player,static_cast<DriverTypeEnum>(1),&ride,"Free Roamer",-2,0,
                          TheRaceParameters.PlayerStartPosition[player]);
        TheRaceParameters.AddDriverInfo(driver);
    }
    GRaceCustom* race=GRaceDatabase::Get().AllocCustomRace(raceParameters);
    race->SetNumOpponents(0);
    race->SetCopsEnabled(false);
    race->SetTrafficDensity(0);
    race->SetNumLaps(FEDatabase->GetOnlineSettings()->RaceMode==static_cast<GRace::Type>(1)?FEDatabase->GetOnlineSettings()->GetRaceSettings()->NumLaps:1);
    race->SetReversed(FEDatabase->GetOnlineSettings()->GetRaceSettings()->TrackDirection!=0);
    GRaceDatabase::Get().SetStartupRace(race,static_cast<GRace::Context>(1));
    GRaceDatabase::Get().FreeCustomRace(race);
}
