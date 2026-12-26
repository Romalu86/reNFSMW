#include "../../../../Identifiers/InterfaceLimits.hpp"
#include "../../../../Identifiers/MenuFlags.hpp"
#include "../../../../Identifiers/Menus.hpp"
#include "OnlineMenuScreens.hpp"

#pragma bss_seg(".bss$206")
bool bShowPersonalStatsForOtherPlayer;
#pragma bss_seg(MW_ZERO_SECTION)
bool bShowPersonalStatsForOtherPlayerOverlay=false;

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
char* GetLocalizedString(unsigned int string_label);
extern "C" int TagFieldGetStructure(const char* value,void* destination,int byteCount,const char* pattern);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
class DialogInterface
{
public:
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static void DismissDialog(int handle);
};
namespace {
const unsigned int raceLabels[]={FE_TEXT_CIRCUIT,FE_TEXT_SPRINT,FE_TEXT_DRAG};
const unsigned int raceTextures[]={FE_ICON_CIRCUIT,FE_ICON_SPRINT,FE_ICON_DRAG};
const unsigned int columnTitles[]={FE_TEXT_RANK,FE_TEXT_PLAYER,FE_TEXT_WIN_PERCENTAGE,FE_TEXT_TOP_SPEED,FE_TEXT_AVERAGE_N20_CONSUMED,
    FE_TEXT_TOTAL_N20_CONSUMED,FE_TEXT_DISCONNECT_PERCENTAGE,FE_TEXT_GAMES_PLAYED,FE_TEXT_WINS,FE_TEXT_LOSSES};
struct RankingDataT { int score,wins,losses,speed,jump,nos,disconnects; };
void rankError(const char* package,unsigned int code=FE_TEXT_RANKING_RETRIEVAL_ERROR)
{
    DialogInterface::ShowOneButton(package,"",dialog_alert,text_hash_ok,FE_KEY_PAD_BACK,FE_KEY_PAD_BACK,GetLocalizedString(code));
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
        text_hash_cancel,FE_ONLINE_CANCEL_SEARCH,FE_ONLINE_CANCEL_SEARCH,GetLocalizedString(FE_TEXT_FETCHING_RANKINGS));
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
        FEPrintf(GetPackageName(),FE_KEY_PLAYER_INT,"%s",isOther()?gOtherPlayerName:FEDatabase->GetOnlineSettings()->GetLobbyPersona());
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
        cFEng::Get()->QueueGameMessage(FE_RANKING_REFRESH,screen.GetPackageName(),255);
    }
    void populate()
    {
        const char* pkg=GetPackageName();
        FEPrintf(pkg,static_cast<int>(FE_KEY_STAT11),"");
        FEPrintf(pkg,static_cast<int>(FE_KEY_HEADER11),"");
        if (!requested || !isOther()) {
            int result=isOther()?LobbyUsers::Instance().GetOtherUserStats(player,gOtherPlayerName,userStatsCB,this):
                LobbyUsers::Instance().GetMyUserStats(player,userStatsCB,this);
            if (result<0) { rankError(pkg,FE_TEXT_PERSONAL_RANKING_ERROR); return; }
            if (result>0) return;
        }
        const bool metric=FEDatabase->GetGameplaySettings()->SpeedoUnits==1;
        const char* speedUnit=GetLocalizedString(metric?FE_KEY_HUD_KMH:FE_KEY_HUD_MPH);
        const char* weightUnit=GetLocalizedString(metric?FE_TEXT_KGS:FE_TEXT_LBS);
        FEngSetLanguageHash(pkg,FE_ONLINE_SEARCH_TITLE,labels[mode]);
        struct PrintStat { static void Integer(const char* pkg,unsigned int objectHash,int statValue){ FEPrintf(pkg,static_cast<int>(objectHash),"%d",statValue); }
        static void Percent(const char* pkg,unsigned int objectHash,float statValue){ FEPrintf(pkg,static_cast<int>(objectHash),"%d%s",static_cast<int>(statValue),"%"); } };
        PrintStat::Integer(pkg,FE_RANKING_TOTAL_GAMES,player.GetTotalGamesPlayed(3));
        PrintStat::Integer(pkg,FE_KEY_TOTAL_WINS,player.GetTotalWins(3));
        PrintStat::Integer(pkg,FE_KEY_TOTAL_LOSSES,player.GetTotalLosses(3));
        PrintStat::Percent(pkg,FE_KEY_WIN_PERCENTAGE,player.GetWinPercentage(3));
        const unsigned int games=player.GetTotalGamesPlayed(mode);
        PlayerDataT::Stats::OnlineModeStats& stats=player.stats.raceModeStats[mode];
        PrintStat::Percent(pkg,FE_RANKING_DISCONNECT_RATIO,games?100.0f*stats.pcModeDisconnectCount/games:0.0f);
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
            PrintStat::Integer(pkg,FE_RANKING_RANK,rank);
        } else FEPrintf(pkg,FE_RANKING_RANK_INT,"%s","---");
        PrintStat::Integer(pkg,FE_KEY_STAT12,stats.points);
        PrintStat::Integer(pkg,FE_RANKING_GAMES,games);
        PrintStat::Integer(pkg,FE_RANKING_WINS,player.GetTotalWins(mode));
        PrintStat::Integer(pkg,FE_RANKING_LOSSES,player.GetTotalLosses(mode));
        PrintStat::Percent(pkg,FE_RANKING_WIN_PERCENTAGE,player.GetWinPercentage(mode));
        FEPrintf(pkg,FE_RANKING_TOP_SPEED,"%d %s",static_cast<int>(player.GetTopSpeedInMPS(mode)*(metric?3.6f:2.237f)),speedUnit);
        FEPrintf(pkg,FE_RANKING_LONGEST_JUMP,"%f %s",player.GetLongestJumpDuration(mode),GetLocalizedString(FE_TEXT_SEC));
        const float nitrous=player.GetTotalNOS(mode)*(metric?0.45359f:1.0f);
        FEPrintf(pkg,FE_RANKING_AVERAGE_NITROUS,"%d %s",games?static_cast<int>(nitrous/games):0,weightUnit);
        FEPrintf(pkg,FE_RANKING_TOTAL_NITROUS,"%d %s",static_cast<int>(nitrous),weightUnit);
        FEPrintf(pkg,static_cast<int>(FE_KEY_HEADER10),"");
        FEPrintf(pkg,static_cast<int>(FE_KEY_STAT10),"");
    }
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
    {
        switch(msg) {
        case FE_ONLINE_CANCEL_SEARCH: case FE_KEY_PAD_BACK: exitRanking();break;
        case FE_RANKING_REFRESH:
            closeRankDialog(dialog);
            if (statsResult) rankError(GetPackageName(),FE_TEXT_PERSONAL_RANKING_ERROR);
            else { requested=true;queryRanks(*this); }
            break;
        case FE_KEY_PAD_LTRIGGER: case FE_KEY_PAD_RTRIGGER:
            mode=(mode+(msg==FE_KEY_PAD_LTRIGGER?2:1))%3; requested=false;queryRanks(*this);break;
        }
    }
};

MenuScreen* CreateOnlinePersonalRankingsScreen(ScreenConstructorData* data)
{
    void* memory=::operator new[](FE_PERSONAL_RANKINGS_ALLOCATION_BYTES);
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
    case FE_KEY_PAD_BACK: case FE_ONLINE_CANCEL_SEARCH:
        closeRankDialog(menu.dialog);
        EnterRankingsMenu=true;
        cFEng::Get()->QueuePackageSwitch("OL_MAIN.fng",0,0,false);
        break;
    case FE_RANKING_RESPONSE:
        if (menu.statsResult) rankError(menu.GetPackageName());
        else loadStats(menu);
        break;
    case FE_MSG_PAD_ACCEPT:
        if (LobbyApiRankT* record=menu.selected()) {
            bStrCpy(gOtherPlayerName,record->name);
            bShowPersonalStatsForOtherPlayer=true;
            cFEng::Get()->QueuePackagePush("OL_Rankings_Personal.fng",0,0,false);
        }
        break;
    case FE_KEY_PAD_LTRIGGER: case FE_KEY_PAD_RTRIGGER:
        menu.mode=(menu.mode+(msg==FE_KEY_PAD_LTRIGGER?2:1))%3;
        menu.GetRanks();
        break;
    case FE_MSG_PAD_BUTTON4: case FE_MSG_PAD_BUTTON5:
        menu.period=1-menu.period;
        FEngSetLanguageHash(menu.GetPackageName(),FE_KEY_DATE,menu.period?FE_TEXT_WEEKLY:FE_TEXT_ALL_TIME);
        menu.GetRanks();
        break;
    case FE_KEY_PAD_UP: menu.scroll(-1);break;
    case FE_KEY_PAD_DOWN: menu.scroll(1);break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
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
        FEngSetLanguageHash(pkg,FE_RANKING_SCORE_HEADING,FE_TEXT_NAME);
        FEngSetLanguageHash(pkg,FE_KEY_DATE,FE_TEXT_ALL_TIME);
        clearRankingRows(pkg,15,3);
        FEngSetLanguageHash(pkg,FE_KEY_PLAYER,FE_TEXT_WEEKLY);
        FEPrintf(pkg,static_cast<int>(FE_RANKING_PLAYER_NAME),FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        loadStats(*this);
    }
    ~UIOnlineOverallRankings()  { releaseRanks(*this); }
    static void userStatsCB(LobbyApiMsgT* message,void* context)
    {
        UIOnlineOverallRankings* menu=static_cast<UIOnlineOverallRankings*>(context);
        menu->statsResult=message->code;
        cFEng::Get()->QueueGameMessage(FE_RANKING_RESPONSE,menu->GetPackageName(),255);
    }
    void GetRanks()
    {
        FEngSetLanguageHash(GetPackageName(),FE_RANKING_RACE_MODE,labels[mode]);
        FEngSetTextureHash(GetPackageName(),FE_RANKING_RACE_TEXTURE,raceTextures[mode]);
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
        if (mine) FEPrintf(pkg,FE_RANKING_MY_RANK,"%d",mine->rank);
        else FEPrintf(pkg,FE_RANKING_MY_RANK,"--");
        FEPrintf(pkg,static_cast<int>(FE_RANKING_PLAYER_NAME),mine?mine->name:FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        FEPrintf(pkg,FE_RANKING_MY_POINTS,mine?"%d":"%$d",mine?mine->pts:player.stats.raceModeStats[mode].points);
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
    void NotificationMessage(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2)
    {
        if (msg==FE_KEY_HANDLE_MOUSE_OBJECT) { previousPosition=position; previousFirst=first; viewingOther=true; }
        else if (msg==FE_KEY_EXIT_COMPLETE && viewingOther) { position=previousPosition;first=previousFirst;viewingOther=false;draw(); }
        else rankNotification(*this,msg);
    }
};

MenuScreen* CreateOnlineRankingsScreen(ScreenConstructorData* data)
{
    return AllocateOnlineMenuScreen<UIOnlineOverallRankings>(data);
}

extern "C" void DispListSort(DispListRef* list,void* context,int argument,int (*compare)(void*,int,void*,void*));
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
        FEngSetLanguageHash(pkg,FE_RANKING_SCORE_HEADING,FE_TEXT_PERSONA);
        clearRankingRows(pkg,10,6);
        FEngSetLanguageHash(pkg,FE_KEY_PLAYER,FE_TEXT_WEEKLY);
        FEngSetLanguageHash(pkg,FE_KEY_HEADER_DEFINITION,columnTitles[sortColumn]);
        loadStats(*this);
        FEngSetScript(pkg,FE_ONLINE_SORT_COLUMN,FE_KEY_PORT,true);
        FEngSetLanguageHash(pkg,FE_KEY_DATE,FE_TEXT_ALL_TIME);
        FEngSetLanguageHash(pkg,FE_ONLINE_SEARCH_TITLE,labels[mode]);
    }
    ~UIOnlineRankingsLeaderboard()  { releaseRanks(*this); }
    static void userStatsCB(LobbyApiMsgT* message,void* context)
    {
        UIOnlineRankingsLeaderboard* menu=static_cast<UIOnlineRankingsLeaderboard*>(context);
        menu->statsResult=message->code;
        cFEng::Get()->QueueGameMessage(FE_RANKING_RESPONSE,menu->GetPackageName(),255);
    }
    void GetRanks()
    {
        FEngSetLanguageHash(GetPackageName(),FE_ONLINE_SEARCH_TITLE,labels[mode]);
        reversed=0;
        loaded=false;
        queryRanks(*this);
    }
    LobbyApiRankT* selected()
    {
        return shown?LobbyRanks::Instance().GetRankData(list,RLT_TOP100,position-1):0;
    }
    void scroll(int amount) { rankScroll(*this,amount,10); }

    static int GetColumnValue(const LobbyApiRankT& rank,int column)
    {
        RankingDataT rankStats={};
        TagFieldGetStructure(rank.stat,&rankStats,sizeof(rankStats),"l*");
        const int games=rankStats.wins+rankStats.losses;
        switch (column)
        {
        case 0:return -rank.rank;
        case 2:return rank.pts;
        case 3:return games;
        case 4:return rankStats.wins;
        case 5:return rankStats.losses;
        case 6:return games?100*rankStats.wins/games:0;
        case 7:return rankStats.speed;
        case 8:return games?rankStats.nos/games:0;
        case 9:return games?100*rankStats.disconnects/games:0;
        default:return 0;
        }
    }
    static int SortFunc(void* sortref,int flags,void* recptr1,void* recptr2)
    {
        LobbyApiRankT& leftRank=*static_cast<LobbyApiRankT*>(recptr1);
        LobbyApiRankT& rightRank=*static_cast<LobbyApiRankT*>(recptr2);
        const int sortField=flags&FE_ROOM_SORT_COLUMN_MASK;
        int result;
        if (sortField==1) result=bStrICmp(leftRank.name,rightRank.name);
        else
        {
            const int leftValue=GetColumnValue(leftRank,sortField),rightValue=GetColumnValue(rightRank,sortField);
            result=(rightValue>leftValue)-(rightValue<leftValue);
        }
        return flags<0?-result:result;
    }
    void SortCurrentColumn()
    {
        reversed=(lastSort==sortColumn)?reversed^FE_ROOM_SORT_REVERSED:0u;
        FEngSetScript(GetPackageName(),FE_RANKING_DIRECTION,FEHashUpper(reversed?"UP":"DOWN"),true);
        DispListSort(LobbyRanks::Instance().GetDisplayListReference(list),this,static_cast<int>(sortColumn|reversed),SortFunc);
        lastSort=sortColumn;
        cFEng::Get()->QueueGameMessage(FE_RANKING_REFRESH_RANKING,GetPackageName(),255);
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
        const unsigned int headings[]={FE_KEY_RESULTS_TERTIARY_STATS,FE_RANKING_SECOND_HEADING,FE_RANKING_THIRD_HEADING,FE_RANKING_FOURTH_HEADING};
        const unsigned int titles[]={FE_TEXT_WIN,FE_TEXT_TS,FE_TEXT_N20,FE_TEXT_TN20,FE_TEXT_DIS,FE_TEXT_GP,FE_TEXT_WINS,FE_TEXT_LOSSES};
        FEngSetLanguageHash(pkg,FE_KEY_HEADER_DEFINITION,columnTitles[sortColumn]);
        for (int i=0;i<4;++i) FEngSetLanguageHash(pkg,headings[i],titles[leftColumn+i]);
        shown=(std::min)(10,count-first+1);
        for (int row=0;row<=shown;++row)
        {
            const int index=first+row-1;
            LobbyApiRankT* entry=LobbyRanks::Instance().GetRankData(list,row?RLT_TOP100:RLT_PERSONAL,row?index-1:0);
            if (row && entry) showRankEntry(pkg,entry,row,position==index);
            if (!row) {
                if (entry) FEPrintf(pkg,FE_RANKING_ENTRY_RANK,"%d",entry->rank);
                else FEPrintf(pkg,FE_RANKING_ENTRY_RANK,"--");
                FEPrintf(pkg,FE_RANKING_ENTRY_NAME,"%s",entry?entry->name:FEDatabase->GetOnlineSettings()->GetLobbyPersona());
            }
            for (int i=0;i<4;++i) {
                int hash=static_cast<int>(row?FEngHashString("COLUMN%d_%d",i+3,row):FE_RANKING_COLUMN_BASE+FE_RANKING_COLUMN_STRIDE*i);
                const int column=leftColumn+i+2;
                if (!entry) FEPrintf(pkg,hash," ");
                else FEPrintf(pkg,hash,(column==6 || column==9)?"%d%%":"%d",GetColumnValue(*entry,column));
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
        FEngSetScript(GetPackageName(),FE_ONLINE_SORT_COLUMN,FEngHashString("POS%d",cursorColumn+1),true);
        draw();
    }
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
    {
        if (bShowPersonalStatsForOtherPlayer || bShowPersonalStatsForOtherPlayerOverlay) return;
        switch(msg)
        {
        case FE_MSG_PAD_LEFT: changeColumn(-1);break;
        case FE_MSG_PAD_RIGHT: changeColumn(1);break;
        case FE_MSG_PAD_BUTTON5: SortCurrentColumn();break;
        case FE_RANKING_REFRESH_RANKING: populate();break;
        case FE_KEY_HANDLE_MOUSE_OBJECT:
            if (obj) for (int i=0;i<6;++i) if (obj==FEngFindObject(GetPackageName(),FEngHashString("COLUMN%d",i+1))) {
                changeColumn(i-cursorColumn); SortCurrentColumn();break;
            }
            break;
        case FE_KEY_UPDATE_MOUSE_SELECTION:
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

    void* memory=::operator new[](FE_LEADERBOARD_ALLOCATION_BYTES);
    if (!memory) return 0;
    try { return ::new (memory) UIOnlineRankingsLeaderboard(data); }
    catch (...) { ::operator delete[](memory);throw; }
}
