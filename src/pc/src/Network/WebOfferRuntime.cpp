#include "../../../indep/src/Identifiers/AsciiCodes.hpp"
#include "../../../indep/src/Identifiers/Network.hpp"
#include <C99Format.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "NetworkRuntime.hpp"
#include "NetworkSecureStreams.hpp"
#include <cstddef>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <new>

extern "C" int TagFieldMerge(char* record,int capacity,const char* source);

struct ProtoHttpRefT;
extern "C" ProtoHttpRefT* ProtoHttpCreate(int capacity);
extern "C" void ProtoHttpDestroy(ProtoHttpRefT* http);
extern "C" int ProtoHttpGet(ProtoHttpRefT* http,const char* url,int headOnly);
extern "C" int ProtoHttpPost(ProtoHttpRefT* http,const char* url,const char* data,int size,int put);
extern "C" void ProtoHttpUpdate(ProtoHttpRefT* http);
extern "C" int ProtoHttpStatus(ProtoHttpRefT* http,int selector);
extern "C" int ProtoHttpRecv(ProtoHttpRefT* http,char* buffer,int minimum,int maximum);

struct WebOfferT
{
    char* script;
    int capacity;
    char result[256];
    void* allocation;
    char setup[256];
    WebOfferCommandT command;
    char *next,*head,*tail,*text,*textEnd;
    ProtoHttpRefT* http;
    char* write;
    int remaining;
    char* resource;
    unsigned int timeout,display;
    enum State { Idle,Embedded,Waiting,Reading,Complete,Failed } state;
};

extern "C" const char* TagFieldFindIdx(const char* record,const char* name,int index)
{
    char key[256];
    C99Format::Print(key,sizeof(key),"%s%d",name,index);
    return TagFieldFind(record,key);
}

extern "C" int TagFieldRename(char* record,int capacity,const char* key,const char* newKey)
{
    const char* field=TagFieldFind(record,key);
    if (!field) return -1;
    char* end=record+(field-record);
    if (end!=record && end[-1]==' ') --end;
    --end;
    char* first=end;
    while (first!=record && static_cast<unsigned char>(first[-1])>ASCII_SPACE_CODE) --first;
    const int length=static_cast<int>(std::strlen(newKey));
    const int shift=length-static_cast<int>(end-first);
    if (shift>0 && static_cast<int>(std::strlen(record))>=capacity-shift) return -1;
    if (shift) std::memmove(end+shift,end,std::strlen(end)+1);
    std::memcpy(first,newKey,length);
    return 0;
}

namespace {
int CopyFieldText(char* output,int capacity,const char* input)
{
    int remaining=capacity;
    while(remaining>1 && *input) {
        *output++=*input++;
        --remaining;
    }
    if(remaining>0) *output=0;
    return capacity-remaining;
}

int ds_stricmp(const char* left,const char* right)
{
    for (;;) {
        int leftChar=*left++,rightChar=*right++;
        if (leftChar>='A' && leftChar<='Z') leftChar+=32;
        if (rightChar>='A' && rightChar<='Z') rightChar+=32;
        if (!leftChar || leftChar!=rightChar) return leftChar-rightChar;
    }
}

const char* ds_stristr(const char* text,const char* pattern)
{
    if (!text || !pattern || !*pattern) return 0;
    while (*text) {
        int index=0;
        while (pattern[index] && text[index] &&
            std::tolower(static_cast<unsigned char>(text[index]))==std::tolower(static_cast<unsigned char>(pattern[index]))) ++index;
        if (!pattern[index]) return text;
        ++text;
    }
    return 0;
}

__forceinline void _WebOfferGetColor(WebOfferT* offer,WebOfferColorT& color,const char* key)
{
    const unsigned int value=TagFieldGetAddress(TagFieldFind(offer->command.strParms,key),0);
    color.uAlpha=static_cast<unsigned char>(value>>24);
    color.uRed=static_cast<unsigned char>(value>>16);
    color.uGreen=static_cast<unsigned char>(value>>8);
    color.uBlue=static_cast<unsigned char>(value);
    if (value && !color.uAlpha) color.uAlpha=255;
}

void _WebOfferGetButton(WebOfferT* offer,WebOfferButtonT& button,int index)
{
    char text[64];
    TagFieldGetString(TagFieldFindIdx(offer->command.strParms,"BTN",index),text,sizeof(text),"");
    if (!text[0]) return;
    button.strType[0]=text[0]=='^'?'^':' ';
    CopyFieldText(button.strText,sizeof(button.strText),text+(text[0]=='^'));
}

char* _WebOfferFind(WebOfferT* offer,char* cursor,const char* key)
{
    char* match=0;
    bool advanced=false;
    char* const end=offer->script+offer->capacity;
    while (cursor && cursor<end) {
        char* head=std::strstr(cursor,"%{");
        cursor=head?head:cursor+std::strlen(cursor);
        if (advanced && !ds_stricmp(key,"$next")) { match=cursor; break; }
        if (!*cursor) break;
        if (!ds_stricmp(key,"$head") ||
            (!ds_stricmp(key,"$incl") && cursor[2]=='*') ||
            (ds_stristr(cursor,key)==cursor+2 && cursor[2+std::strlen(key)]<=' ')) {
            match=cursor;
            break;
        }
        char* close=std::strstr(cursor,"%}");
        cursor=close?close:cursor+std::strlen(cursor);
        if (!ds_stricmp(key,"$tail")) { match=cursor; break; }
        if (!close) break;
        char* percent=std::strchr(cursor+1,'%');
        cursor=percent?percent:cursor+std::strlen(cursor);
        if (*cursor && cursor[1]=='$') {
            if (end-cursor<13 || cursor[10]!=':') break;
            const unsigned long size=std::strtoul(cursor+2,0,16);
            if (size>=static_cast<unsigned long>(end-cursor-12)) break;
            if (!ds_stricmp(key,"$rsrc")) { match=cursor; break; }
            cursor+=12+size;
        }
        advanced=true;
        if (!ds_stricmp(key,"$rsrc")) break;
    }
    return !ds_stricmp(key,"$last")?cursor:match;
}

void _WebOfferActionExit(WebOfferT* offer,const char* result)
{
    CopyFieldText(offer->result,sizeof(offer->result),result);
    offer->next=0;
}

void _WebOfferActionGoto(WebOfferT* offer,const char* target)
{
    if (!ds_stricmp(target,"$http")) offer->next=offer->write;
    else if (!ds_stricmp(target,"$home")) {
        if (offer->write) {
            offer->remaining=static_cast<int>(_WebOfferFind(offer,offer->write,"$last")-offer->write);
            std::memmove(offer->script,offer->write,offer->remaining+1);
        }
        offer->write=0;
        offer->next=_WebOfferFind(offer,offer->script,"startup");
        if (!offer->next) offer->next=offer->script;
    } else if (!ds_stricmp(target,"$quit")) offer->next=0;
    else if (!std::strncmp(target,"$exit=",6)) _WebOfferActionExit(offer,target+6);
    else if (*target && ds_stricmp(target,"$next")) offer->next=_WebOfferFind(offer,offer->script,target);
}

void _WebOfferActionClear(WebOfferT* offer,const char* target)
{
    if (!ds_stricmp(target,"$all")) {
        if (offer->write) {
            const int available=static_cast<int>(offer->script+offer->capacity-offer->write);
            const int length=offer->remaining+1;
            std::memmove(offer->script,offer->write,length<available?length:available);
            offer->write=0;
            offer->next=offer->script;
        }
        return;
    }
    char* first=_WebOfferFind(offer,offer->script,target);
    char* next=_WebOfferFind(offer,first,"$next");
    char* last=_WebOfferFind(offer,next,"$last");
    if (!first || !next || !last) return;
    std::memmove(first,next,(last-next)+1);
    offer->write=0;
    if (offer->next>first) offer->next=offer->next<next?first:first+(offer->next-next);
}

void _WebOfferAction(WebOfferT* offer,char* actions)
{
    while (char* end=std::strchr(actions,';')) {
        *end=0;
        while (actions<end && *actions<=' ') ++actions;
        char* argument=actions;
        while (argument<end && *argument>' ') ++argument;
        *argument=0;
        while (argument<end && *argument<=' ') ++argument;
        if (!ds_stricmp(actions,"goto")) _WebOfferActionGoto(offer,argument);
        else if (!ds_stricmp(actions,"clear")) _WebOfferActionClear(offer,argument);
        else if (!ds_stricmp(actions,"exit")) _WebOfferActionExit(offer,argument);
        actions=end+1;
    }
}

void _WebOfferGoto(WebOfferT* offer,const char* primary,const char* secondary,const char* fallback)
{
    char action[1024];
    const char* parameters=offer->command.strParms;
    TagFieldGetString(TagFieldFind(parameters,fallback),action,sizeof(action),"");
    TagFieldGetString(TagFieldFind(parameters,secondary),action,sizeof(action),action);
    TagFieldGetString(TagFieldFind(parameters,primary),action,sizeof(action),action);
    if (std::strchr(action,';')) _WebOfferAction(offer,action);
    else _WebOfferActionGoto(offer,action);
}

void _WebOfferUrl(char* url,int capacity,const char* parameters)
{
    while (char* first=std::strchr(url,'$')) {
        char* end=std::strchr(first+1,'$');
        if (!end || end-first-1>=128) return;
        char key[128],value[128];
        std::memcpy(key,first+1,end-first-1);
        key[end-first-1]=0;
        TagFieldGetString(TagFieldFind(parameters,key),value,sizeof(value),"");
        TagFieldSetString(key,sizeof(key),0,value);
        int count=static_cast<int>(std::strlen(key));
        while (count && key[count-1]<=' ') key[--count]=0;
        if (static_cast<int>(std::strlen(url))+count>=capacity) return;
        std::memmove(first+count,end+1,std::strlen(end));
        std::memcpy(first,key,count);
    }
}
}

extern "C" WebOfferT* WebOfferCreate2(void* allocation,int size)
{

    if (!allocation) return 0;
    if (size<=static_cast<int>(sizeof(WebOfferT))+256) {
        NetFree(allocation);
        return 0;
    }
    if (size>10000000) size=10000000;
    WebOfferT* offer=::new(allocation) WebOfferT();
    offer->script=reinterpret_cast<char*>(offer+1);
    offer->capacity=size-static_cast<int>(sizeof(WebOfferT));
    offer->http=ProtoHttpCreate(4096);
    if (offer->http) return offer;
    NetFree(allocation);
    return 0;
}

extern "C" WebOfferT* WebOfferCreate(unsigned int scriptSize)
{
    const int size=static_cast<int>(scriptSize+sizeof(WebOfferT));
    void* allocation=NetAlloc(size);
    WebOfferT* offer=WebOfferCreate2(allocation,size);
    if (offer) offer->allocation=allocation;
    return offer;
}

extern "C" int WebOfferDestroy(WebOfferT* offer)
{
    if (!offer) return 0;
    if (offer->http) ProtoHttpDestroy(offer->http);
    if (offer->allocation) NetFree(offer->allocation);
    return 0;
}

extern "C" void WebOfferClear(WebOfferT* offer)
{
    offer->script[0]=0;
    offer->next=0;
}

extern "C" void WebOfferSetup(WebOfferT* offer,const WebOfferSetupT* setup)
{
    char* fields=offer->setup;
    fields[0]=0;
    TagFieldSetString(fields,256,"PERS",setup->strPersona);
    TagFieldSetString(fields,256,"FAVT",setup->strFavTeam);
    TagFieldSetString(fields,256,"PROD",setup->strProduct);
    TagFieldSetString(fields,256,"PLAT",setup->strPlatform);
    TagFieldSetString(fields,256,"LANG",setup->strLanguage);
    TagFieldSetString(fields,256,"FROM",setup->strCountry);
    TagFieldSetString(fields,256,"SLUS",setup->strSlusCode);
    TagFieldSetString(fields,256,"LKEY",setup->strLKey);
    TagFieldSetString(fields,256,"SKU",setup->strSkuCode);
}

extern "C" void WebOfferExecute(WebOfferT* offer,const char* script)
{
    WebOfferClear(offer);
    if (!std::strncmp(script,"http://",7) || !std::strncmp(script,"https://",8)) {
        C99Format::Print(offer->script,offer->capacity,"%%{ CMD=http SUCCESS-GOTO=\"$home\" URL-GET=%s\n%%}",script);
    } else if (ds_stristr(script,"%{*")) {
        const int count=C99Format::Print(offer->script,offer->capacity,"%%{ CMD=http SUCCESS-GOTO=\"$home\" URL-FAKE=1\n%%}");
        const int available=offer->capacity-count-1;
        if (available>0) std::strncpy(offer->script+count+1,script,available);
        offer->script[offer->capacity-1]=0;
    } else if (std::strlen(script)<static_cast<unsigned int>(offer->capacity)) std::strcpy(offer->script,script);
    offer->next=_WebOfferFind(offer,offer->script,"startup");
    offer->result[0]=0;
    if (!offer->next) offer->next=offer->script;
}

extern "C" int WebOfferResultData(WebOfferT* offer,char* result,int capacity)
{
    if (result) CopyFieldText(result,capacity,offer->result);
    return std::atoi(offer->result);
}

extern "C" WebOfferCommandT* WebOfferCommand(WebOfferT* offer)
{
    WebOfferCommandT* command=reinterpret_cast<WebOfferCommandT*>(
        reinterpret_cast<std::size_t>(offer)+offsetof(WebOfferT,command));
    if (!offer) return 0;
    for (int jumps=0;jumps<5 && offer->next;++jumps) {
        offer->head=_WebOfferFind(offer,offer->next,"$head");
        offer->tail=_WebOfferFind(offer,offer->head,"$tail");
        if (!offer->head || !offer->tail) break;
        offer->head+=2;
        const int length=static_cast<int>(offer->tail-offer->head);
        if (length<=0 || length>=4096) break;
        std::memcpy(command->strParms,offer->head,length);
        command->strParms[length]=0;
        command->iCommand=static_cast<int>(TagFieldGetToken(TagFieldFind(command->strParms,"CMD"),0));
        if (!command->iCommand) break;
        offer->next=_WebOfferFind(offer,offer->head-2,"$next");
        char* text=offer->tail+2;
        while (*text>0 && *text<=' ') ++text;
        offer->text=text;
        offer->textEnd=offer->next;
        if (offer->text!=offer->textEnd && offer->textEnd) *offer->textEnd=0;
        else offer->text=offer->textEnd=0;
        if (command->iCommand!=NET_TAG_GO_TO) return command;
        _WebOfferGoto(offer,"GOTO","","DEFAULT-GOTO");
    }
    return 0;
}

extern "C" void WebOfferAction(WebOfferT* offer,int action)
{
    if (action<=0 || action>=9) {
        WebOfferClear(offer);
        return;
    }
    const char (&parameters)[sizeof(offer->command.strParms)]=offer->command.strParms;
    TagFieldSetNumber(offer->command.strParms,sizeof(parameters),"ACTION",action);
    if (offer->text!=offer->textEnd) {
        *offer->textEnd='%';
        offer->textEnd=offer->text=0;
    }
    const int previous=static_cast<int>(offer->tail-offer->head);
    const int current=static_cast<int>(std::strlen(parameters));
    char* script=offer->script;
    char* last=_WebOfferFind(offer,script,"$last");
    const int used=static_cast<int>(last-script+1);
    if (used-previous+current>offer->capacity) {
        *script=0;
        offer->next=0;
        return;
    }
    std::memmove(offer->head+current,offer->tail,script+used-offer->tail);
    std::memcpy(offer->head,parameters,current);
    static const char* const actionTargets[]={"","BTN1-GOTO","BTN2-GOTO","BTN3-GOTO","BTN4-GOTO",
        "BTN5-GOTO","BTN6-GOTO","BTN7-GOTO","BTN8-GOTO"};
    _WebOfferGoto(offer,actionTargets[action],"","DEFAULT-GOTO");
}

namespace {
template<std::size_t N>
void ReadOfferText(WebOfferT* offer,const char* key,char (&buffer)[N],const char* fallback="")
{
    TagFieldGetString(TagFieldFind(offer->command.strParms,key),buffer,static_cast<int>(N),fallback);
}
}

extern "C" void WebOfferGetBusy(WebOfferT* offer,WebOfferBusyT* data)
{
    const char* parameters=offer->command.strParms;
    std::memset(data,0,sizeof(*data));
    TagFieldGetString(TagFieldFind(parameters,"TITLE"),data->strTitle,sizeof(data->strTitle),"");
    TagFieldGetString(TagFieldFind(parameters,"MESG"),data->strMessage,sizeof(data->strMessage),"PLEASE WAIT");
    _WebOfferGetColor(offer,data->MsgColor,"MESG-RGB");
    _WebOfferGetButton(offer,data->Button[0],1);
}

extern "C" void WebOfferGetAlert(WebOfferT* offer,WebOfferAlertT* data)
{
    const char* parameters=offer->command.strParms;
    std::memset(data,0,sizeof(*data));
    TagFieldGetString(TagFieldFind(parameters,"TITLE"),data->strTitle,sizeof(data->strTitle),"");
    TagFieldGetString(TagFieldFind(parameters,"IMAGE"),data->strImage,sizeof(data->strImage),"");
    TagFieldGetString(TagFieldFind(parameters,"MESG"),data->strMessage,sizeof(data->strMessage),"");
    _WebOfferGetColor(offer,data->MsgColor,"MESG-RGB");
    _WebOfferGetButton(offer,data->Button[0],1);
    _WebOfferGetButton(offer,data->Button[1],2);
    _WebOfferGetButton(offer,data->Button[2],3);
    _WebOfferGetButton(offer,data->Button[3],4);
    if (!data->Button[0].strText[0]) {
        std::memcpy(data->Button[0].strText,"OK",sizeof("OK"));
        data->Button[0].strType[0]=' ';
    }
}

extern "C" void WebOfferGetCredit(WebOfferT* offer,WebOfferCreditT* data)
{
    const char* parameters=offer->command.strParms;
    std::memset(data,0,sizeof(*data));
    TagFieldGetString(TagFieldFind(parameters,"TITLE"),data->strTitle,sizeof(data->strTitle),"");
    TagFieldGetString(TagFieldFind(parameters,"MESG"),data->strMessage,sizeof(data->strMessage),"");
    _WebOfferGetColor(offer,data->MsgColor,"MESG-RGB");
    TagFieldGetString(TagFieldFind(parameters,"FIRSTNAME"),data->strFirstName,sizeof(data->strFirstName),"");
    TagFieldGetString(TagFieldFind(parameters,"LASTNAME"),data->strLastName,sizeof(data->strLastName),"");
    TagFieldGetString(TagFieldFind(parameters,"NAMEONCARD"),data->strNameOnCard,sizeof(data->strNameOnCard),"");
    TagFieldGetString(TagFieldFind(parameters,"ADDRESS1"),data->strAddress[0],sizeof(data->strAddress[0]),"");
    TagFieldGetString(TagFieldFind(parameters,"ADDRESS2"),data->strAddress[1],sizeof(data->strAddress[1]),"");
    TagFieldGetString(TagFieldFind(parameters,"CITY"),data->strCity,sizeof(data->strCity),"");
    TagFieldGetString(TagFieldFind(parameters,"STATE"),data->strState,sizeof(data->strState),"");
    TagFieldGetString(TagFieldFind(parameters,"POSTCODE"),data->strPostCode,sizeof(data->strPostCode),"");
    TagFieldGetString(TagFieldFind(parameters,"COUNTRY"),data->strCountry,sizeof(data->strCountry),"");
    TagFieldGetString(TagFieldFind(parameters,"EMAIL"),data->strEmail,sizeof(data->strEmail),"");
    TagFieldGetString(TagFieldFind(parameters,"CARDTYPE"),data->strCardType,sizeof(data->strCardType),"");
    TagFieldGetString(TagFieldFind(parameters,"CARDNUMBER"),data->strCardNumber,sizeof(data->strCardNumber),"");
    data->pCardList=TagFieldFind(offer->command.strParms,"CARDLIST");
    if (!data->pCardList) data->pCardList="UNKNOWN";
    data->pCountryList=TagFieldFind(offer->command.strParms,"COUNTRYLIST");
    if (!data->pCountryList) data->pCountryList="UNKNOWN";
    char number[32];
    TagFieldGetString(TagFieldFind(parameters,"EXPIRYMONTH"),number,sizeof(number),"1");
    data->iExpiryMonth=std::atoi(number);
    TagFieldGetString(TagFieldFind(parameters,"EXPIRYYEAR"),number,sizeof(number),"2004");
    data->iExpiryYear=std::atoi(number);
    _WebOfferGetButton(offer,data->Button[0],1);
    _WebOfferGetButton(offer,data->Button[1],2);
    _WebOfferGetButton(offer,data->Button[2],3);
    _WebOfferGetButton(offer,data->Button[3],4);
}

extern "C" void WebOfferSetCredit(WebOfferT* offer,const WebOfferCreditT* data)
{
    char* parameters=offer->command.strParms;
    TagFieldSetString(parameters,4096,"FIRSTNAME",data->strFirstName);
    TagFieldSetString(parameters,4096,"LASTNAME",data->strLastName);
    TagFieldSetString(parameters,4096,"NAMEONCARD",data->strNameOnCard);
    TagFieldSetString(parameters,4096,"ADDRESS1",data->strAddress[0]);
    TagFieldSetString(parameters,4096,"ADDRESS2",data->strAddress[1]);
    TagFieldSetString(parameters,4096,"CITY",data->strCity);
    TagFieldSetString(parameters,4096,"STATE",data->strState);
    TagFieldSetString(parameters,4096,"POSTCODE",data->strPostCode);
    TagFieldSetString(parameters,4096,"COUNTRY",data->strCountry);
    TagFieldSetString(parameters,4096,"EMAIL",data->strEmail);
    TagFieldSetString(parameters,4096,"CARDTYPE",data->strCardType);
    TagFieldSetString(parameters,4096,"CARDNUMBER",data->strCardNumber);
    TagFieldSetNumber(parameters,4096,"EXPIRYMONTH",data->iExpiryMonth);
    TagFieldSetNumber(parameters,4096,"EXPIRYYEAR",data->iExpiryYear);
}

extern "C" void WebOfferGetPromo(WebOfferT* offer,WebOfferPromoT* data)
{
    const char* parameters=offer->command.strParms;
    std::memset(data,0,sizeof(*data));
    TagFieldGetString(TagFieldFind(parameters,"TITLE"),data->strTitle,sizeof(data->strTitle),"");
    TagFieldGetString(TagFieldFind(parameters,"MESG"),data->strMessage,sizeof(data->strMessage),"");
    _WebOfferGetColor(offer,data->MsgColor,"MESG-RGB");
    TagFieldGetString(TagFieldFind(parameters,"PROMO"),data->strPromo,sizeof(data->strPromo),"");
    TagFieldGetString(TagFieldFind(parameters,"K-TITLE"),data->strPromoKPopTitle,sizeof(data->strPromoKPopTitle),"");
    _WebOfferGetButton(offer,data->Button[0],1);
    _WebOfferGetButton(offer,data->Button[1],2);
    _WebOfferGetButton(offer,data->Button[2],3);
    _WebOfferGetButton(offer,data->Button[3],4);
}

extern "C" void WebOfferSetPromo(WebOfferT* offer,const WebOfferPromoT* data)
{
    TagFieldSetString(offer->command.strParms,4096,"PROMO",data->strPromo);
}

extern "C" const char* WebOfferGetNews(WebOfferT* offer,WebOfferNewsT* data)
{
    const char* parameters=offer->command.strParms;
    std::memset(data,0,sizeof(*data));
    TagFieldGetString(TagFieldFind(parameters,"TITLE"),data->strTitle,sizeof(data->strTitle),"");
    TagFieldGetString(TagFieldFind(parameters,"IMAGE"),data->strImage,sizeof(data->strImage),"");
    _WebOfferGetColor(offer,data->NewsColor,"NEWS-RGB");
    _WebOfferGetButton(offer,data->Button[0],1);
    _WebOfferGetButton(offer,data->Button[1],2);
    _WebOfferGetButton(offer,data->Button[2],3);
    _WebOfferGetButton(offer,data->Button[3],4);
    return offer->text;
}

#pragma inline_depth(0)
extern "C" unsigned int NetTick();

extern "C" void WebOfferHttp(WebOfferT* offer)
{
    if (offer->command.iCommand!=NET_TAG_HTTP) {
        WebOfferClear(offer);
        return;
    }
    offer->state=WebOfferT::Failed;
    offer->display=NetTick()+3000;
    offer->timeout=NetTick()+1000;
    offer->write=_WebOfferFind(offer,offer->script,"$last")+1;
    offer->remaining=offer->capacity-static_cast<int>(offer->write-offer->script)-1;
    offer->resource=0;
    if (offer->remaining<256) {
        WebOfferClear(offer);
        return;
    }
    char* params=offer->command.strParms;
    if (TagFieldGetNumber(TagFieldFind(params,"URL-FAKE"),0)>0) {
        offer->state=WebOfferT::Embedded;
        return;
    }
    *offer->write=0;
    TagFieldMerge(params,4096,offer->setup);
    TagFieldSetNumber(params,4096,"MAXLEN",offer->remaining);
    char label[64];
    if (TagFieldGetString(TagFieldFind(params,"INCL"),label,sizeof(label),"")>0) {
        char* start=_WebOfferFind(offer,offer->script,label);
        char* end=_WebOfferFind(offer,start,"$tail");
        if (start && end) {
            *end=0;
            TagFieldMerge(params,4096,start+2+std::strlen(label));
            *end='%';
        }
    }
    for (int i=1;TagFieldGetString(TagFieldFindIdx(params,"PARM",i),label,sizeof(label),"")>0;++i) {
        char* dot=std::strchr(label,'.');
        if (!dot) break;
        *dot=0;
        if (char* start=_WebOfferFind(offer,offer->script,label)) {
            char value[256];
            TagFieldGetString(TagFieldFind(start+2+std::strlen(label),dot+1),value,sizeof(value),"");
            *dot='.';
            TagFieldSetString(params,4096,label,value);
        }
    }
    char url[256];
    ReadOfferText(offer,"URL",url);
    ReadOfferText(offer,"URL-GET",url,url);
    ReadOfferText(offer,"URL-POST",url,url);
    if (!*url) {
        WebOfferClear(offer);
        return;
    }
    int seconds=TagFieldGetNumber(TagFieldFind(params,"TIME"),10);
    offer->timeout=NetTick()+1000u*(seconds<2?2:seconds>60?60:seconds);
    seconds=TagFieldGetNumber(TagFieldFind(params,"DISP"),3);
    offer->display=NetTick()+1000u*(seconds<0?0:seconds>60?60:seconds);
    _WebOfferUrl(url,sizeof(url),params);
    const int result=TagFieldFind(params,"URL-GET")?ProtoHttpGet(offer->http,url,0):ProtoHttpPost(offer->http,url,params,-1,0);
    if (result<0) WebOfferClear(offer);
    else offer->state=WebOfferT::Waiting;
}
#pragma inline_depth()

#pragma inline_depth(0)
extern "C" void WebOfferUpdate(WebOfferT* offer)
{
    if (offer->state==WebOfferT::Waiting) {
        ProtoHttpUpdate(offer->http);
        const int size=ProtoHttpStatus(offer->http,NET_TAG_DATA);
        if (size<0) offer->state=WebOfferT::Failed;
        else if (size>0)
            offer->state=ProtoHttpStatus(offer->http,NET_TAG_CODE)==200?WebOfferT::Reading:WebOfferT::Failed;
    }
    while (offer->state==WebOfferT::Reading) {
        ProtoHttpUpdate(offer->http);
        int size=ProtoHttpRecv(offer->http,offer->write,0,offer->remaining);
        if (size<=0) {
            if (size==-1) offer->state=WebOfferT::Complete;
            else if (size<0) offer->state=WebOfferT::Failed;
            break;
        }
        if (!offer->resource) {
            int count=0;
            for (int i=0;i<size;++i) if (offer->write[i]!='\r') offer->write[count++]=offer->write[i];
            size=count;
        } else C99Format::Print(offer->resource-10,10,"%08x:",static_cast<unsigned int>(offer->write-offer->resource+size));
        offer->write+=size;
        offer->remaining-=size;
        *offer->write=0;
        if (offer->remaining<1) offer->state=WebOfferT::Failed;
    }
    if (offer->state==WebOfferT::Embedded) {
        const int length=static_cast<int>(std::strlen(offer->write));
        offer->write+=length;
        offer->remaining-=length;
        offer->state=WebOfferT::Complete;
    }
    if (offer->state!=WebOfferT::Complete) return;
    char* first=_WebOfferFind(offer,_WebOfferFind(offer,offer->script,"$last")+1,"$incl");
    char* next=_WebOfferFind(offer,first,"$next");
    if (!first || !next || next-first>=offer->remaining || !ds_stristr(first,"URL=")) return;
    const int length=static_cast<int>(next-first);
    std::memmove(offer->write,first,length);
    std::memmove(first,next,offer->write-first);
    *offer->write=0;
    char* include=offer->write-length;
    char url[256];
    TagFieldGetString(TagFieldFind(include,"URL"),url,sizeof(url),"");
    const int timeout=TagFieldGetNumber(TagFieldFind(include,"TIME"),0);
    TagFieldRename(include,static_cast<int>(next-include),"URL","UUU");
    offer->state=WebOfferT::Failed;
    if (!url[0] || offer->remaining<=256) return;
    const int header=C99Format::Print(offer->write,offer->remaining,"%%$00000000:")+1;
    offer->write+=header;
    offer->remaining-=header;
    offer->resource=offer->write;
    _WebOfferUrl(url,sizeof(url),offer->setup);
    if (ProtoHttpGet(offer->http,url,0)>=0) {
        offer->timeout+=1000u*timeout;
        offer->state=WebOfferT::Waiting;
    }
}
#pragma inline_depth()

extern "C" int WebOfferHttpComplete(WebOfferT* offer)
{
    int result=0;
    WebOfferUpdate(offer);
    if (offer->state==WebOfferT::Complete) {
        offer->write=_WebOfferFind(offer,offer->script,"$last");
        *offer->write='\n';
        _WebOfferGoto(offer,"SUCCESS-GOTO","","DEFAULT-GOTO");
        offer->write=0;
        offer->state=WebOfferT::Idle;
    }
    if (offer->state==WebOfferT::Failed) {
        _WebOfferGoto(offer,"FAILURE-GOTO","","DEFAULT-GOTO");
        offer->state=WebOfferT::Idle;
    }
    if (offer->state!=WebOfferT::Idle && NetTick()>offer->timeout) {
        _WebOfferGoto(offer,"TIMEOUT-GOTO","FAILURE-GOTO","DEFAULT-GOTO");
        offer->state=WebOfferT::Idle;
    }
    if (offer->state==WebOfferT::Idle && NetTick()>offer->display) {
        result=1;
        if ((!offer->next || !*offer->next) && !*offer->result) result=-1;
    }
    return result;
}

struct ProtoHttpRefT
{
    NetworkSecureStreams::Stream* stream;
    char response[1024],extraHeaders[256],host[256];
    int port,secure;
    enum State { Idle,Connecting,Sending,Waiting,Header,Body,Complete,Failed } state;
    int headOnly,status;
    unsigned int modified;
    int close,headerLength,contentLength;
    char* buffer;
    int capacity,offset,length,received,chunkLeft,redirects;
    unsigned int timeout,deadline;
    int timedOut,chunked,requests;
};

namespace {
struct HttpDate
{
    int second,minute,hour,day,month,year;
};

void SplitHttpTime(unsigned int time,HttpDate& date)
{
    date.second=time%60;
    date.minute=time/60%60;
    date.hour=time/3600%24;
    int days=static_cast<int>(time/86400);
    int year=1970;
    struct Calendar
    {
        static bool Leap(int calendarYear) { return !(calendarYear%4) && (calendarYear%100 || !(calendarYear%400)); }
        static int LeapDays(int calendarYear) { return calendarYear/4-calendarYear/100+calendarYear/400; }
    };
    while (days>=365+Calendar::Leap(year)) {
        int next=year+days/366;
        if (next==year) ++next;
        days-=365*(next-year)+Calendar::LeapDays(next-1)-Calendar::LeapDays(year-1);
        year=next;
    }
    const int months[]={31,28,31,30,31,30,31,31,30,31,30,31};
    date.year=year-1900;
    date.month=0;
    for (;;) {
        const int length=months[date.month]+(date.month==1 && Calendar::Leap(year));
        if (days<length) break;
        days-=length;
        ++date.month;
    }
    date.day=days+1;
}

unsigned int JoinHttpTime(HttpDate date)
{
    unsigned int low=0,high=~0u;
    while (low<=high) {
        const unsigned int middle=(low>>1)+(high>>1)+(low&high&1);
        HttpDate candidate;
        SplitHttpTime(middle,candidate);
        int difference=candidate.year-date.year;
        if (!difference) difference=candidate.month-date.month;
        if (!difference) difference=candidate.day-date.day;
        if (!difference) difference=candidate.hour-date.hour;
        if (!difference) difference=candidate.minute-date.minute;
        if (!difference) difference=candidate.second-date.second;
        if (!difference) return middle;
        if (low==high) break;
        if (difference>0) {
            if (!middle) break;
            high=middle-1;
        } else low=middle+1;
    }
    return 0;
}

unsigned int ParseHttpDate(const char* text)
{
    const char* const  weekdays[]={"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
    const char* const  months[]={"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
    struct DateReader
    {
        static bool Digit(char character) { return character>='0' && character<='9'; }
        static void Skip(const char*& text) { while (*text && !Digit(*text)) ++text; }
        static int Number(const char*& text)
        {
            unsigned int value=0;
            while (Digit(*text)) value=value*10+(*text++-'0');
            return static_cast<int>(value);
        }
        static int ReadTime(const char*& text)
        {
            if (!Digit(*text)) return -1;
            int value=*text++-'0';
            if (Digit(*text)) value=value*10+(*text++-'0');
            if (*text==':') ++text;
            return value;
        }
    };
    HttpDate date={-1,-1,-1,-1,-1,-1};
    while (*text && *text<=' ') ++text;
    for (int weekday=0;weekday<7;++weekday) if (!std::strncmp(text,weekdays[weekday],3)) {
        while (*text && *text!=',' && *text!=' ') ++text;
        while (*text==',' || *text==' ') ++text;
        break;
    }
    if (!DateReader::Digit(*text)) {
        for (int i=0;i<12;++i) if (!std::strncmp(text,months[i],3)) {
            date.month=i;
            DateReader::Skip(text);
            date.day=DateReader::Number(text);
            break;
        }
    }
    if (date.month<0 && DateReader::Digit(*text)) {
        if (text[1] && (text[1]>'@' || (text[2] && (text[2]>'@' || text[3]>'@')))) {
            date.day=DateReader::Number(text);
            while (*text && *text<'@') ++text;
            for (int i=0;i<12;++i) if (!std::strncmp(text,months[i],3)) {
                date.month=i;
                while (*text && *text!=' ') ++text;
                break;
            }
        }
        if (date.month<0 && DateReader::Digit(*text)) {
            date.month=DateReader::Number(text);
            if (*text) ++text;
            date.day=DateReader::Number(text);
            if (*text) ++text;
        }
    }
    DateReader::Skip(text);
    if (DateReader::Digit(*text) && text[1]!=':' && (!text[1] || text[2]!=':')) {
        date.year=DateReader::Number(text);
        if (date.year<=999) date.year+=date.year>=50?1900:2000;
        DateReader::Skip(text);
    }
    date.hour=DateReader::ReadTime(text);
    date.minute=DateReader::ReadTime(text);
    date.second=DateReader::ReadTime(text);
    if (date.year<0 && DateReader::Digit(*text)) {
        const int year=DateReader::Number(text);
        if (year>999) date.year=year;
    }
    if (date.year>1900) date.year-=1900;
    return JoinHttpTime(date);
}

const char* FindHttpHeader(const char* input,const char* header)
{
    while (*input) {
        const char* start=input;
        const char* pattern=header;
        while (true) {
            int first=*input++,second=*pattern++;
            if (first>='A' && first<='Z') first+=32;
            if (second>='A' && second<='Z') second+=32;
            if (!second) return start;
            if (!first) return 0;
            if (first!=second) break;
        }
    }
    return 0;
}

const char* ParseHttpUrl(const char* url,char* scheme,int schemeSize,char* host,int hostSize,int& port)
{
    while (*url && *url<=' ') ++url;
    *scheme=0;
    const char* colon=url;
    while (*colon>='a' && *colon<='z') ++colon;
    if (*colon==':' && colon-url<schemeSize) {
        std::memcpy(scheme,url,colon-url);
        scheme[colon-url]=0;
        url=colon+1;
    }
    while (*url && *url<=' ') ++url;
    if (url[0]=='/' && url[1]=='/') url+=2;
    int length=0;
    while (length<hostSize-1 && *url>' ' && *url!='/' && *url!='?' && *url!=':') host[length++]=*url++;
    host[length]=0;
    unsigned int value=0;
    if (*url==':') {
        ++url;
        while (*url>='0' && *url<='9') value=value*10+(*url++-'0');
    }
    port=static_cast<int>(value);
    while (*url && *url<=' ') ++url;
    return url;
}

void ResetHttpRequest(ProtoHttpRefT* http)
{
    std::memset(http->response,0,sizeof(http->response));
    http->state=ProtoHttpRefT::Idle;
    http->status=-1;
    http->modified=0;
    http->contentLength=http->headerLength=http->chunkLeft=0;
    http->redirects=http->timedOut=http->chunked=http->headOnly=0;
}

int FormatHttpRequest(ProtoHttpRefT* http,const char* path,const char* host,int port,const char* method,int size)
{
    char portText[16]={},headers[1152];
    if (port) C99Format::Print(portText,sizeof(portText),":%d",port);
    C99Format::Print(headers,sizeof(headers),
        " HTTP/1.1\r\nHost: %s%s\r\nContent-Length: %d\r\n%sUser-Agent: Custom/1.1\r\nAccept: */*\r\n\r\n",
        host,portText,size,http->requests?"":"Connection: Close\r\n");
    if (*http->extraHeaders) {
        if (const char* agent=FindHttpHeader(headers,"User-Agent:")) {
            char* tail=headers+(agent-headers);
            const std::size_t sizeExtra=std::strlen(http->extraHeaders);
            std::memcpy(tail,http->extraHeaders,sizeExtra);
            std::memcpy(tail+sizeExtra,"\r\n",3);
        }
    }
    const std::size_t methodSize=std::strlen(method),pathSize=std::strlen(path),headerSize=std::strlen(headers);
    if (methodSize+pathSize+headerSize>=static_cast<std::size_t>(http->capacity)) return -1;
    std::memcpy(http->buffer,method,methodSize);
    std::memcpy(http->buffer+methodSize,path,pathSize);
    std::memcpy(http->buffer+methodSize+pathSize,headers,headerSize+1);
    http->length=static_cast<int>(methodSize+pathSize+headerSize);
    return 0;
}

int ParseHttpResponse(ProtoHttpRefT* http)
{
    char* end=http->buffer;
    while (end<http->buffer+http->length-3 && std::memcmp(end,"\r\n\r\n",4)) ++end;
    if (end==http->buffer+http->length-3) return -1;
    http->headerLength=static_cast<int>(end-http->buffer)+4;
    end[2]=end[3]=0;
    if (std::strncmp(http->buffer,"HTTP",4)) {
        http->state=ProtoHttpRefT::Failed;
        return -2;
    }
    std::memset(http->response,0,sizeof(http->response));
    CopyFieldText(http->response,sizeof(http->response),http->buffer);
    http->offset=http->headerLength;
    http->received=http->length-http->headerLength;
    const char* code=http->response;
    while (*code>' ') ++code;
    while (*code && *code<=' ') ++code;
    http->status=0;
    while (*code>='0' && *code<='9') http->status=http->status*10+(*code++-'0');
    http->contentLength=-1;
    if (const char* length=FindHttpHeader(http->response,"\nContent-Length:")) {
        ++length;
        while (*length>=' ' && (*length<'0' || *length>'9')) ++length;
        unsigned int bytes=0;
        while (*length>='0' && *length<='9') bytes=bytes*10+(*length++-'0');
        http->contentLength=static_cast<int>(bytes);
    }
    const char* modified=FindHttpHeader(http->response,"\nLast-Modified:");
    http->modified=modified?ParseHttpDate(modified+15):0;
    if (FindHttpHeader(http->response,"\nTransfer-Encoding: chunked")) http->chunked=1;
    http->close=FindHttpHeader(http->response,"\nConnection: close")!=0;
    return 0;
}

int ReadHttpChunk(ProtoHttpRefT* http,int maximum)
{
    if (http->length==http->offset) return 0;
    if (!http->chunkLeft) {
        char* start=http->buffer+http->offset;
        char* cursor=start;
        char* last=http->buffer+http->length-1;
        while (cursor<last && (cursor[0]!='\r' || cursor[1]!='\n')) ++cursor;
        if (cursor>=last) return 0;
        http->chunkLeft=static_cast<int>(std::strtoul(start,0,16));
        if (http->chunkLeft<=0) {
            http->offset=http->length;
            return 0;
        }
        http->offset+=static_cast<int>(cursor-start)+2;
    }
    int size=http->length-http->offset;
    if (size>maximum) size=maximum;
    if (size-2>=http->chunkLeft) {
        size=http->chunkLeft;
        http->chunkLeft=0;
    } else http->chunkLeft-=size;
    return size;
}

int ReceiveHttpBytes(ProtoHttpRefT* http,char* data,int length)
{
    const int received=NetworkSecureStreams::Receive(http->stream,data,length);
    if (received>0) http->deadline=GetTickCount()+http->timeout;
    return received;
}

void RedirectHttpRequest(ProtoHttpRefT* http)
{
    const char* location=FindHttpHeader(http->response,"\nLocation:");
    if (!location || ++http->redirects>3) {
        http->state=ProtoHttpRefT::Failed;
        return;
    }
    while (*location && *location!=' ') ++location;
    while (*location && *location<=' ') ++location;
    char url[512];
    int index=0;
    while (*location>' ' && index<511) url[index++]=*location++;
    url[index]=0;
    http->requests=0;
    ProtoHttpGet(http,url,http->headOnly);
}

int StartHttpRequest(ProtoHttpRefT* http,const char* url,const char* method,int headOnly,const char* body,int bodySize)
{
    ResetHttpRequest(http);
    char scheme[64],host[256];
    int port;
    const char* path=ParseHttpUrl(url,scheme,sizeof(scheme),host,sizeof(host),port);
    if (!*host) {
        http->state=ProtoHttpRefT::Failed;
        return -1;
    }
    if (ds_stricmp(host,http->host)) {
        NetworkSecureStreams::Disconnect(http->stream);
        http->state=ProtoHttpRefT::Idle;
    }
    if (http->state!=ProtoHttpRefT::Complete || http->close || !http->stream) {
        NetworkSecureStreams::Disconnect(http->stream);
        http->state=ProtoHttpRefT::Idle;
    }
    if (body && bodySize<0) bodySize=static_cast<int>(std::strlen(body));
    if (FormatHttpRequest(http,path,host,port,method,bodySize)<0) return -2;
    int copied=0;
    if (body && bodySize>0) {
        copied=http->capacity-http->length;
        if (bodySize<copied) copied=bodySize;
        std::memcpy(http->buffer+http->length,body,copied);
        http->length+=copied;
    }
    http->headOnly=headOnly;
    ++http->requests;
    const int secure=!ds_stricmp(scheme,"https");
    http->deadline=GetTickCount()+http->timeout;
    if (http->state==ProtoHttpRefT::Complete && !ds_stricmp(host,http->host) &&
        secure==http->secure && port==http->port) http->state=ProtoHttpRefT::Sending;
    else {
        std::memcpy(http->host,host,std::strlen(host)+1);
        http->port=port;
        NetworkSecureStreams::Connect(http->stream,secure,host,0,port);
        http->state=ProtoHttpRefT::Connecting;
    }
    ProtoHttpUpdate(http);
    return copied;
}
}

extern "C" ProtoHttpRefT* ProtoHttpCreate(int capacity)
{
    if (capacity<4096) capacity=4096;
    NetworkSecureStreams::Stream* stream=NetworkSecureStreams::Create();
    char* buffer=static_cast<char*>(NetAlloc(capacity));
    void* allocation=NetAlloc(sizeof(ProtoHttpRefT));
    if (!stream || !buffer || !allocation) {
        if (stream) NetworkSecureStreams::Destroy(stream);
        if (buffer) NetFree(buffer);
        if (allocation) NetFree(allocation);
        return 0;
    }
    ProtoHttpRefT* http=::new(allocation) ProtoHttpRefT();
    http->stream=stream;
    http->buffer=buffer;
    http->capacity=capacity;
    http->timeout=30000;
    return http;
}

extern "C" __declspec(noinline) void ProtoHttpDestroy(ProtoHttpRefT* http)
{
    NetworkSecureStreams::Destroy(http->stream);
    NetFree(http->buffer);
    NetFree(http);
}

extern "C" int ProtoHttpGet(ProtoHttpRefT* http,const char* url,int headOnly)
{
    return StartHttpRequest(http,url,headOnly?"HEAD ":"GET ",headOnly,0,0);
}

extern "C" int ProtoHttpPost(ProtoHttpRefT* http,const char* url,const char* data,int size,int put)
{
    return StartHttpRequest(http,url,put?"PUT ":"POST ",0,data,size);
}

extern "C" int ProtoHttpStatus(ProtoHttpRefT* http,int selector)
{
    const bool failed=http->state==ProtoHttpRefT::Failed;
    const bool ready=http->state==ProtoHttpRefT::Body || http->state==ProtoHttpRefT::Complete;
    switch (selector) {
    case NET_TAG_SEND_QUEUE: return http->stream?NetworkSecureStreams::Status(http->stream,selector,0,0):-1;
    case NET_TAG_DONE: return failed?-1:http->state==ProtoHttpRefT::Complete;
    case NET_TAG_DATA: return failed?-1:ready?http->length:0;
    case NET_TAG_CODE: return http->status;
    case NET_TAG_TIME: return http->timedOut;
    }
    if (failed) return -1;
    if (!ready) return -2;
    if (selector==NET_TAG_HEADER) return http->headerLength;
    if (selector==NET_TAG_BODY) return http->contentLength;
    if (selector==NET_TAG_DATE) return static_cast<int>(http->modified);
    return 0;
}

extern "C" void ProtoHttpUpdate(ProtoHttpRefT* http)
{
    using namespace NetworkSecureStreams;
    Update(http->stream);
    if (http->state!=ProtoHttpRefT::Idle && http->state!=ProtoHttpRefT::Complete &&
        http->state!=ProtoHttpRefT::Failed && static_cast<int>(GetTickCount()-http->deadline)>=0) {
        http->state=ProtoHttpRefT::Failed;
        http->timedOut=1;
    }
    if (http->state==ProtoHttpRefT::Connecting) {
        const int status=Status(http->stream,NET_TAG_STATUS,0,0);
        if (status>0) {
            http->deadline=GetTickCount()+http->timeout;
            http->state=ProtoHttpRefT::Sending;
        } else if (status<0) http->state=ProtoHttpRefT::Failed;
    }
    if (http->state==ProtoHttpRefT::Sending) {
        Send(http->stream,http->buffer,http->length);
        http->length=0;
        http->state=ProtoHttpRefT::Waiting;
    }
    if (http->state==ProtoHttpRefT::Waiting) {
        char first;
        const int received=ReceiveHttpBytes(http,&first,1);
        if (received>0) {
            http->buffer[0]=first;
            http->length=1;
            http->state=ProtoHttpRefT::Header;
        } else if (received<0) http->state=ProtoHttpRefT::Failed;
    }
    if (http->state==ProtoHttpRefT::Header) {
        const int received=ReceiveHttpBytes(http,http->buffer+http->length,http->capacity-http->length);
        if (received>0) http->length+=received;
        else if (received<0) http->state=ProtoHttpRefT::Failed;
        if (http->state==ProtoHttpRefT::Header && http->length>4) {
            if (ParseHttpResponse(http)<0) return;
            if (http->headOnly==1 || (http->contentLength>=0 && http->received>=http->contentLength))
                http->state=ProtoHttpRefT::Complete;
            else http->state=ProtoHttpRefT::Body;
            if (http->status/100==3) RedirectHttpRequest(http);
        }
    }
    while (http->state==ProtoHttpRefT::Body) {
        if (http->length>0 && http->offset==http->length) http->length=http->offset=0;
        const int available=http->capacity-http->length;
        if (available<=0) break;
        const int received=ReceiveHttpBytes(http,http->buffer+http->length,available);
        if (!received) break;
        if (received==-1 && (http->contentLength==-1 || http->contentLength==http->received)) {
            http->contentLength=http->received;
            Disconnect(http->stream);
            http->state=ProtoHttpRefT::Complete;
        } else if (received<0) http->state=ProtoHttpRefT::Failed;
        else {
            http->length+=received;
            http->received+=received;
            if (http->contentLength>=0 && http->received>=http->contentLength) http->state=ProtoHttpRefT::Complete;
        }
    }
    if (http->state==ProtoHttpRefT::Failed && Status(http->stream,NET_TAG_STATUS,0,0)>=0)
        Disconnect(http->stream);
}

extern "C" int ProtoHttpRecv(ProtoHttpRefT* http,char* buffer,int minimum,int maximum)
{
    if (http->state==ProtoHttpRefT::Failed) return -2;
    if (http->state!=ProtoHttpRefT::Body && http->state!=ProtoHttpRefT::Complete) return -3;
    if (http->headOnly==1) return -4;
    if (maximum<1) return 0;
    if (minimum<1) minimum=1;
    if (maximum<minimum) maximum=minimum;
    if (minimum>http->capacity) minimum=http->capacity;
    if (maximum>http->capacity) maximum=http->capacity;
    if (minimum>http->capacity-http->offset) {
        http->length-=http->offset;
        std::memmove(http->buffer,http->buffer+http->offset,http->length);
        http->offset=0;
        ProtoHttpUpdate(http);
    }
    int size=http->length-http->offset;
    if (http->chunked==1) size=ReadHttpChunk(http,maximum);
    else if (size>maximum) size=maximum;
    if (!size && http->state==ProtoHttpRefT::Complete) return -1;
    if (size<minimum && http->received!=http->contentLength) return 0;
    if (buffer) std::memcpy(buffer,http->buffer+http->offset,size);
    http->offset+=size;
    if (http->chunked==1 && !http->chunkLeft) http->offset+=2;
    return size;
}
