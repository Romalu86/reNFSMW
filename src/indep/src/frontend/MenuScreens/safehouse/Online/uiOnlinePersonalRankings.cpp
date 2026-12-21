#include "OnlineMenuScreens.hpp"

// Original bool, written by MMOnlineRankingPersonal and consumed by the personal
// rankings constructor. Its native scalar storage is independent of the overlay.
#pragma bss_seg(".bss$206")
bool bShowPersonalStatsForOtherPlayer;
#pragma bss_seg(MW_ZERO_SECTION)
bool bShowPersonalStatsForOtherPlayerOverlay=false;

// Original static array name, native initialized sixteen-byte value8F3310.
char gOtherPlayerName[16]="otherplayer";

#include "../../../FEPackageManager.hpp"
#include "../../../../online/LobbyUsers.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../common/feWidget.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <algorithm>
#include <cstring>
char* GetLocalizedString(unsigned int);
extern "C" int TagFieldGetStructure(const char*,void*,int,const char*);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
class DialogInterface
{
public:
    static int ShowOneButton(const char*,const char*,eDialogTitle,unsigned int,unsigned int,unsigned int,const char*,...);
    static void DismissDialog(int);
};
namespace {
const unsigned int raceLabels[]={0x034FA2C1u,0xB94FD70Eu,0x6F547E4Cu};
const unsigned int raceTextures[]={0xE9638D3Eu,0x2521E5EBu,0xAAAB31E9u};
const unsigned int columnTitles[]={0xA89D8F41u,0xF760EABEu,0xCFCEEA1Du,0x7A451075u,0x739694A6u,
    0x81B5FBAAu,0xB0E04759u,0x178DF2F2u,0x649293A7u,0x648CA5A7u};
struct RankingDataT { int score,wins,losses,speed,jump,nos,disconnects; };
void rankError(const char* package,unsigned int code=0x6CF6E689u)
{
    DialogInterface::ShowOneButton(package,"",dialog_alert,0x417B2601u,0x911AB364u,0x911AB364u,GetLocalizedString(code));
}
void closeRankDialog(int& handle)
{
    if (handle) DialogInterface::DismissDialog(handle);
    handle=0;
}
void exitRanking()
{
    if (bShowPersonalStatsForOtherPlayer || bShowPersonalStatsForOtherPlayerOverlay) cFEng::Get()->QueuePackagePop(1);
    else { EnterRankingsMenu=true; cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false); }
}

template<class T>
void rankResult(LobbyApiMsgT* message,void* context)
{
    T& menu=*static_cast<T*>(context);
    closeRankDialog(menu.dialog);
    menu.command=-1;
    if (message->code) rankError(menu.GetPackageName());
    else menu.populate();
}
template<class T>
void queryRanks(T& menu)
{
    menu.list=LobbyRanks::GetRankListFromMode(static_cast<_OnlineRaceModeE>(menu.mode),
        static_cast<_RankListSubcategoryE>(menu.category),menu.period);
    LobbyCore::Instance().AbortCommand(rankResult<T>,true);
    menu.command=LobbyRanks::Instance().GetRanks(menu.list,rankResult<T>,&menu);
    if (menu.command<0) rankError(menu.GetPackageName());
    else if (!menu.command) menu.populate();
    else menu.dialog=DialogInterface::ShowOneButton(menu.GetPackageName(),"animating",dialog_alert,
        0x1A294DADu,0x00CA4CE1u,0x00CA4CE1u,GetLocalizedString(0x12DF9F4Fu));
}
template<class T>
void releaseRanks(T& menu)
{
    LobbyCore::Instance().AbortCommand(rankResult<T>,true);
    LobbyCore::Instance().AbortCommand(T::userStatsCB,true);
    closeRankDialog(menu.dialog);
}
}

class UIOnlinePersonalRankings : public MenuScreen
{
public:
    int dialog;
    bool requested;
    unsigned int labels[3];
    int mode,statsResult;
    PlayerDataT player;
    int rank,category;
    _RankListE list;
    int command,period;
    explicit UIOnlinePersonalRankings(ScreenConstructorData* sd):MenuScreen(sd),dialog(0), requested(false), mode(0), statsResult(0), rank(0), category(3), list(RL_INVALID), command(-1), period(0)
    {
        for (int i=0;i<3;++i) labels[i]=raceLabels[i];
        LobbyUsers::Instance().ClearUserStats();
        FEPrintf(GetPackageName(),0x7326E44C,"%s",isOther()?gOtherPlayerName:FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        queryRanks(*this);
    }
    ~UIOnlinePersonalRankings() 
    {
        releaseRanks(*this);
        if (GetPackageName()) {
            if (FEngFindScreen("OL_Rankings_Personal_Overlay.fng")) bShowPersonalStatsForOtherPlayerOverlay=false;
            else bShowPersonalStatsForOtherPlayer=false;
        }
    }
    static bool isOther() { return bShowPersonalStatsForOtherPlayer || bShowPersonalStatsForOtherPlayerOverlay; }
    static void userStatsCB(LobbyApiMsgT* msg,void* context)
    {
        UIOnlinePersonalRankings& screen=*static_cast<UIOnlinePersonalRankings*>(context);
        screen.statsResult=msg->code;
        if (isOther()) screen.player.ExtractRecord(msg->pData);
        cFEng::Get()->QueueGameMessage(0x4EBED0A1u,screen.GetPackageName(),255);
    }
    void populate()
    {
        const char* pkg=GetPackageName();
        FEPrintf(pkg,static_cast<int>(0xD19915BCu),"");
        FEPrintf(pkg,static_cast<int>(0x9BEAFC09u),"");
        if (!requested || !isOther()) {
            int result=isOther()?LobbyUsers::Instance().GetOtherUserStats(player,gOtherPlayerName,userStatsCB,this):
                LobbyUsers::Instance().GetMyUserStats(player,userStatsCB,this);
            if (result<0) { rankError(pkg,0xB6AAE6A6u); return; }
            if (result>0) return;
        }
        const bool metric=FEDatabase->GetGameplaySettings()->SpeedoUnits==1;
        const char* speedUnit=GetLocalizedString(metric?0x8569A25Fu:0x8569AB44u);
        const char* weightUnit=GetLocalizedString(metric?0xC173DE1Fu:0xC173E1BBu);
        FEngSetLanguageHash(pkg,0x116D2D5Cu,labels[mode]);
        struct PrintStat { static void Integer(const char* pkg,unsigned int h,int v){ FEPrintf(pkg,static_cast<int>(h),"%d",v); }
        static void Percent(const char* pkg,unsigned int h,float v){ FEPrintf(pkg,static_cast<int>(h),"%d%s",static_cast<int>(v),"%"); } };
        PrintStat::Integer(pkg,0xC354E4CFu,player.GetTotalGamesPlayed(3));
        PrintStat::Integer(pkg,0x89D52D43u,player.GetTotalWins(3));
        PrintStat::Integer(pkg,0x3A9C253Bu,player.GetTotalLosses(3));
        PrintStat::Percent(pkg,0xAB46130Au,player.GetWinPercentage(3));
        const unsigned int games=player.GetTotalGamesPlayed(mode);
        PlayerDataT::Stats::OnlineModeStats& stats=player.stats.raceModeStats[mode];
        PrintStat::Percent(pkg,0x134DAC12u,games?100.0f*stats.pcModeDisconnectCount/games:0.0f);
        LobbyRanks& ranks=LobbyRanks::Instance();
        LobbyApiRankT* entry=ranks.GetRankData(list,RLT_PERSONAL,0);
        if (isOther()) {
            entry=0;
            for (int i=0;i<ranks.GetRankListSize(list,RLT_TOP100);++i) {
                LobbyApiRankT* other=ranks.GetRankData(list,RLT_TOP100,i);
                if (other && !bStrCmp(other->name,gOtherPlayerName)) { entry=other;break; }
            }
        }
        RankingDataT details={};
        if (entry) {
            TagFieldGetStructure(entry->stat,&details,sizeof(details),"l*");
            rank=entry->rank;
            PrintStat::Integer(pkg,0x7AB7102Bu,rank);
        } else FEPrintf(pkg,0x7AB7102B,"%s","---");
        PrintStat::Integer(pkg,0xD19915BDu,stats.points);
        PrintStat::Integer(pkg,0x7AB7102Cu,games);
        PrintStat::Integer(pkg,0x7AB7102Du,player.GetTotalWins(mode));
        PrintStat::Integer(pkg,0x7AB7102Eu,player.GetTotalLosses(mode));
        PrintStat::Percent(pkg,0x7AB7102Fu,player.GetWinPercentage(mode));
        FEPrintf(pkg,0x7AB71030,"%d %s",static_cast<int>(player.GetTopSpeedInMPS(mode)*(metric?3.6f:2.237f)),speedUnit);
        FEPrintf(pkg,0x7AB71031,"%f %s",player.GetLongestJumpDuration(mode),GetLocalizedString(0x58968929u));
        const float nitrous=player.GetTotalNOS(mode)*(metric?0.45359f:1.0f);
        FEPrintf(pkg,0x7AB71032,"%d %s",games?static_cast<int>(nitrous/games):0,weightUnit);
        FEPrintf(pkg,0x7AB71033,"%d %s",static_cast<int>(nitrous),weightUnit);
        FEPrintf(pkg,static_cast<int>(0x9BEAFC08u),"");
        FEPrintf(pkg,static_cast<int>(0xD19915BBu),"");
    }
    void NotificationMessage(unsigned int msg,FEObject*,unsigned int,unsigned int) 
    {
        switch(msg) {
        case 0x00CA4CE1u: case 0x911AB364u: exitRanking();break;
        case 0x4EBED0A1u:
            closeRankDialog(dialog);
            if (statsResult) rankError(GetPackageName(),0xB6AAE6A6u);
            else { requested=true;queryRanks(*this); }
            break;
        case 0x5073EF13u: case 0xD9FEEC59u:
            mode=(mode+(msg==0x5073EF13u?2:1))%3; requested=false;queryRanks(*this);break;
        }
    }
};
static_assert(sizeof(UIOnlinePersonalRankings)<=0x288,"sizeof(UIOnlinePersonalRankings)<=0x288");
MenuScreen* CreateOnlinePersonalRankingsScreen(ScreenConstructorData* data)
{
    void* memory=::operator new[](0x288);
    if (!memory) return 0;
    try { return ::new (memory) UIOnlinePersonalRankings(data); }
    catch (...) { ::operator delete[](memory);throw; }
}

template<class Menu>
static void loadStats(Menu& menu)
{
    const int request=LobbyUsers::Instance().GetMyUserStats(menu.player,Menu::userStatsCB,&menu);
    if (request<0) rankError(menu.GetPackageName());
    else if (!request) menu.GetRanks();
}

template<class Menu>
static void rankNotification(Menu& menu,unsigned int msg)
{
    switch (msg)
    {
    case 0x911AB364u: case 0x00CA4CE1u:
        closeRankDialog(menu.dialog);
        EnterRankingsMenu=true;
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
        break;
    case 0x6B7BAA6Fu:
        if (menu.statsResult) rankError(menu.GetPackageName());
        else loadStats(menu);
        break;
    case 0x406415E3u:
        if (LobbyApiRankT* record=menu.selected()) {
            bStrCpy(gOtherPlayerName,record->name);
            bShowPersonalStatsForOtherPlayer=true;
            cFEng::Get()->QueuePackagePush("OL_Rankings_Personal.fng",0,0,false);
        }
        break;
    case 0x5073EF13u: case 0xD9FEEC59u:
        menu.mode=(menu.mode+(msg==0x5073EF13u?2:1))%3;
        menu.GetRanks();
        break;
    case 0xC519BFC3u: case 0xC519BFC4u:
        menu.period=1-menu.period;
        FEngSetLanguageHash(menu.GetPackageName(),0x001450DDu,menu.period?0xB90429EAu:0xE9A7DA00u);
        menu.GetRanks();
        break;
    case 0x72619778u: menu.scroll(-1);break;
    case 0x911C0A4Bu: menu.scroll(1);break;
    case 0x9803F6E2u:
        menu.bar.UpdateMouse();
        if (menu.bar.pcScrollDirection!=10001) menu.scroll(menu.bar.pcScrollDirection);
        break;
    }
}

namespace {
void clearRankingRows(const char* pkg,int rows,int columns)
{
    const char* const formats[]={"RANK_%d","GAMERTAG_%d","COLUMN3_%d","COLUMN4_%d","COLUMN5_%d","COLUMN6_%d"};
    for (int i=1;i<=rows;++i)
        for (int c=0;c<columns;++c)
            FEPrintf(pkg,static_cast<int>(FEngHashString(formats[c],i))," ");
}

void showRankEntry(const char* pkg,LobbyApiRankT* entry,int row,bool selected)
{
    unsigned int index=FEngHashString("RANK_%d",row);
    unsigned int name=FEngHashString("GAMERTAG_%d",row);
    unsigned int script=FEHashUpper(selected?"HIGHLIGHT":"UNHIGHLIGHT");
    FEPrintf(pkg,static_cast<int>(index),"%d",entry->rank);
    FEPrintf(pkg,static_cast<int>(name),"%s",entry->name);
    FEngSetScript(pkg,index,script,true);
    FEngSetScript(pkg,name,script,true);
}

template<class T>
void rankScroll(T& menu,int amount,int lines)
{
    if (!menu.count) return;
    menu.position=(std::max)(1,(std::min)(menu.position+amount,menu.count));
    if (menu.position<menu.first) menu.first=menu.position;
    if (menu.position>=menu.first+lines) menu.first=menu.position-lines+1;
    menu.draw();
}
}

class UIOnlineOverallRankings : public MenuScreen
{
public:
    int mode,category;
    _RankListE list;
    int command;
    PlayerDataT player;
    int dialog;
    bool loaded;
    unsigned int labels[3];
    int count;
    FEScrollBar bar;
    int position;
    bool viewingOther;
    int previousPosition,previousFirst,shown,first,statsResult,period;
    LobbyApiRankT* current;
    explicit UIOnlineOverallRankings(ScreenConstructorData* sd)
        :MenuScreen(sd),mode(0), category(0), list(RL_INVALID), command(-1), dialog(0), loaded(false), count(0),bar(GetPackageName(),"ScrollBar",true,true,false), position(1), viewingOther(false), previousPosition(1), previousFirst(1), shown(0), first(1), statsResult(0), period(0), current(0)
    {
        for (int i=0;i<3;++i) labels[i]=raceLabels[i];
        LobbyCore::Instance().AbortCommand(rankResult<UIOnlineOverallRankings>,true);
        LobbyRanks& ranks=LobbyRanks::Instance();
        ranks.ClearCache();
        ranks.Reset();
        const char* pkg=GetPackageName();
        FEngSetLanguageHash(pkg,0xCA5BCC10u,0xCE678AD3u);
        FEngSetLanguageHash(pkg,0x001450DDu,0xE9A7DA00u);
        clearRankingRows(pkg,15,3);
        FEngSetLanguageHash(pkg,0x7326E44Cu,0xB90429EAu);
        FEPrintf(pkg,static_cast<int>(0x92D8775Bu),FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        loadStats(*this);
    }
    ~UIOnlineOverallRankings()  { releaseRanks(*this); }
    static void userStatsCB(LobbyApiMsgT* message,void* context)
    {
        UIOnlineOverallRankings* menu=static_cast<UIOnlineOverallRankings*>(context);
        menu->statsResult=message->code;
        cFEng::Get()->QueueGameMessage(0x6B7BAA6Fu,menu->GetPackageName(),255);
    }
    void GetRanks()
    {
        FEngSetLanguageHash(GetPackageName(),0x3D2937D5u,labels[mode]);
        FEngSetTextureHash(GetPackageName(),0x1166C783u,raceTextures[mode]);
        loaded=false;
        queryRanks(*this);
    }
    LobbyApiRankT* selected() { return shown?current:0; }
    void scroll(int amount) { rankScroll(*this,amount,15); }
    void populate()
    {
        count=LobbyRanks::Instance().GetRankListSize(list,RLT_TOP100);
        position=first=1;
        loaded=true;
        LobbyApiRankT* mine=LobbyRanks::Instance().GetRankData(list,RLT_PERSONAL,0);
        const char* pkg=GetPackageName();
        if (mine) FEPrintf(pkg,0x0E01061F,"%d",mine->rank);
        else FEPrintf(pkg,0x0E01061F,"--");
        FEPrintf(pkg,static_cast<int>(0x92D8775Bu),mine?mine->name:FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        FEPrintf(pkg,0x72346254,mine?"%d":"%$d",mine?mine->pts:player.stats.raceModeStats[mode].points);
        draw();
    }
    void draw()
    {
        const char* pkg=GetPackageName();
        clearRankingRows(pkg,15,3);
        shown=(std::min)(15,count-first+1);
        current=0;
        for (int row=1;row<=shown;++row)
        {
            const int index=first+row-1;
            LobbyApiRankT* entry=LobbyRanks::Instance().GetRankData(list,RLT_TOP100,index-1);
            if (!entry) continue;
            if (position==index) current=entry;
            showRankEntry(pkg,entry,row,position==index);
            FEPrintf(pkg,static_cast<int>(FEngHashString("COLUMN3_%d",row)),"%d",entry->pts);
        }
        bar.Update(15,count,first,position);
    }
    void NotificationMessage(unsigned int msg,FEObject*,unsigned int,unsigned int) 
    {
        if (msg==0x7EABCA56u) { previousPosition=position; previousFirst=first; viewingOther=true; }
        else if (msg==0xE1FDE1D1u && viewingOther) { position=previousPosition;first=previousFirst;viewingOther=false;draw(); }
        else rankNotification(*this,msg);
    }
};
static_assert(sizeof(UIOnlineOverallRankings)==0x2f8,"sizeof(UIOnlineOverallRankings)==0x2f8");
MenuScreen* CreateOnlineRankingsScreen(ScreenConstructorData* data)
{
    return AllocateOnlineMenuScreen<UIOnlineOverallRankings>(data);
}

extern "C" void DispListSort(DispListRef*,void*,int,int (*)(void*,int,void*,void*));
class UIOnlineRankingsLeaderboard : public MenuScreen
{
public:
    int mode,category;
    _RankListE list;
    int leftColumn,cursorColumn,command;
    PlayerDataT player;
    int dialog;
    bool loaded;
    unsigned int labels[3];
    int count;
    FEScrollBar bar,horizontal;
    int first,position;
    bool selectedRow;
    int shown,statsResult,sortColumn,period,lastSort;
    unsigned int reversed;

    explicit UIOnlineRankingsLeaderboard(ScreenConstructorData* sd)
        :MenuScreen(sd),mode(0), category(3), list(RL_INVALID), leftColumn(0), cursorColumn(2), command(-1), dialog(0), loaded(false), count(0),bar(GetPackageName(),"ScrollBar",true,true,false),
         horizontal(GetPackageName(),"H_ScrollBar",false,true,false), first(1), position(1), selectedRow(false), shown(0), statsResult(0), sortColumn(2), period(0), lastSort(2), reversed(0)
    {
        for (int i=0;i<3;++i) labels[i]=raceLabels[i];
        const char* pkg=GetPackageName();
        FEngSetLanguageHash(pkg,0xCA5BCC10u,0x99602893u);
        clearRankingRows(pkg,10,6);
        FEngSetLanguageHash(pkg,0x7326E44Cu,0xB90429EAu);
        FEngSetLanguageHash(pkg,0x2CAEC5D0u,columnTitles[sortColumn]);
        loadStats(*this);
        FEngSetScript(pkg,0x9321399Cu,0x001B20C4u,true);
        FEngSetLanguageHash(pkg,0x001450DDu,0xE9A7DA00u);
        FEngSetLanguageHash(pkg,0x116D2D5Cu,labels[mode]);
    }
    ~UIOnlineRankingsLeaderboard()  { releaseRanks(*this); }
    static void userStatsCB(LobbyApiMsgT* message,void* context)
    {
        UIOnlineRankingsLeaderboard* menu=static_cast<UIOnlineRankingsLeaderboard*>(context);
        menu->statsResult=message->code;
        cFEng::Get()->QueueGameMessage(0x6B7BAA6Fu,menu->GetPackageName(),255);
    }
    void GetRanks()
    {
        FEngSetLanguageHash(GetPackageName(),0x116D2D5Cu,labels[mode]);
        reversed=0;
        loaded=false;
        queryRanks(*this);
    }
    LobbyApiRankT* selected()
    {
        return shown?LobbyRanks::Instance().GetRankData(list,RLT_TOP100,position-1):0;
    }
    void scroll(int amount) { rankScroll(*this,amount,10); }

    static int value(const LobbyApiRankT& rank,int column)
    {
        RankingDataT data={};
        TagFieldGetStructure(rank.stat,&data,sizeof(data),"l*");
        const int games=data.wins+data.losses;
        switch (column)
        {
        case 0:return -rank.rank;
        case 2:return rank.pts;
        case 3:return games;
        case 4:return data.wins;
        case 5:return data.losses;
        case 6:return games?100*data.wins/games:0;
        case 7:return data.speed;
        case 8:return games?data.nos/games:0;
        case 9:return games?100*data.disconnects/games:0;
        default:return 0;
        }
    }
    static int SortFunc(void*,int flags,void* a,void* b)
    {
        LobbyApiRankT& one=*static_cast<LobbyApiRankT*>(a);
        LobbyApiRankT& two=*static_cast<LobbyApiRankT*>(b);
        const int column=flags&0x7fffffff;
        int result;
        if (column==1) result=bStrICmp(one.name,two.name);
        else
        {
            const int l=value(one,column),r=value(two,column);
            result=(r>l)-(r<l);
        }
        return flags<0?-result:result;
    }
    void SortCurrentColumn()
    {
        reversed=(lastSort==sortColumn)?reversed^0x80000000u:0u;
        FEngSetScript(GetPackageName(),0x4F7E6AE9u,FEHashUpper(reversed?"UP":"DOWN"),true);
        DispListSort(LobbyRanks::Instance().GetDisplayListReference(list),this,static_cast<int>(sortColumn|reversed),SortFunc);
        lastSort=sortColumn;
        cFEng::Get()->QueueGameMessage(0xF1943CA3u,GetPackageName(),255);
    }
    void populate()
    {
        count=LobbyRanks::Instance().GetRankListSize(list,RLT_TOP100);
        first=position=1;
        loaded=true;
        draw();
    }
    void draw()
    {
        const char* pkg=GetPackageName();
        clearRankingRows(pkg,10,6);
        const unsigned int headings[]={0x30EE5E68u,0x1D303349u,0x0972082Au,0xF5B3DD0Bu};
        const unsigned int titles[]={0x64929379u,0x29B37F6Du,0x60234F76u,0x649103EAu,0x648828EBu,0x29B37DBDu,0x649293A7u,0x648CA5A7u};
        FEngSetLanguageHash(pkg,0x2CAEC5D0u,columnTitles[sortColumn]);
        for (int i=0;i<4;++i) FEngSetLanguageHash(pkg,headings[i],titles[leftColumn+i]);
        shown=(std::min)(10,count-first+1);
        for (int row=0;row<=shown;++row)
        {
            const int index=first+row-1;
            LobbyApiRankT* entry=LobbyRanks::Instance().GetRankData(list,row?RLT_TOP100:RLT_PERSONAL,row?index-1:0);
            if (row && entry) showRankEntry(pkg,entry,row,position==index);
            if (!row) {
                if (entry) FEPrintf(pkg,0x502CAA6D,"%d",entry->rank);
                else FEPrintf(pkg,0x502CAA6D,"--");
                FEPrintf(pkg,0x68BE9CA9,"%s",entry?entry->name:FEDatabase->GetOnlineSettings()->GetLobbyPersona());
            }
            for (int i=0;i<4;++i) {
                int hash=static_cast<int>(row?FEngHashString("COLUMN%d_%d",i+3,row):0xE7ADC641u+0x8C61u*i);
                const int column=leftColumn+i+2;
                if (!entry) FEPrintf(pkg,hash," ");
                else FEPrintf(pkg,hash,(column==6 || column==9)?"%d%%":"%d",value(*entry,column));
            }
        }
        bar.Update(10,count,first,position);
        horizontal.Update(4,8,leftColumn+1,sortColumn-1);
    }
    void changeColumn(int step)
    {
        sortColumn=(sortColumn+step+10)%10;
        if (sortColumn>=leftColumn+6) leftColumn=sortColumn-5;
        if (sortColumn<leftColumn+2) leftColumn=(std::max)(0,sortColumn-2);
        cursorColumn=sortColumn-leftColumn;
        FEngSetScript(GetPackageName(),0x9321399Cu,FEngHashString("POS%d",cursorColumn+1),true);
        draw();
    }
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int,unsigned int) 
    {
        if (bShowPersonalStatsForOtherPlayer || bShowPersonalStatsForOtherPlayerOverlay) return;
        switch(msg)
        {
        case 0x9120409Eu: changeColumn(-1);break;
        case 0xB5971BF1u: changeColumn(1);break;
        case 0xC519BFC4u: SortCurrentColumn();break;
        case 0xF1943CA3u: populate();break;
        case 0x7EABCA56u:
            if (obj) for (int i=0;i<6;++i) if (obj==FEngFindObject(GetPackageName(),FEngHashString("COLUMN%d",i+1))) {
                changeColumn(i-cursorColumn); SortCurrentColumn();break;
            }
            break;
        case 0x9803F6E2u:
            rankNotification(*this,msg);
            horizontal.UpdateMouse();
            if (horizontal.pcScrollDirection!=10001) changeColumn(horizontal.pcScrollDirection);
            break;
        default: rankNotification(*this,msg);break;
        }
    }
};
MenuScreen* CreateOnlineLeaderboardScreen(ScreenConstructorData* data)
{
    static_assert(sizeof(UIOnlineRankingsLeaderboard)<=0x360,"sizeof(UIOnlineRankingsLeaderboard)<=0x360");
    void* memory=::operator new[](0x360);
    if (!memory) return 0;
    try { return ::new (memory) UIOnlineRankingsLeaderboard(data); }
    catch (...) { ::operator delete[](memory);throw; }
}
