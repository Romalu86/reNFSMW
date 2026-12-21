#include "../carsfx/SFXObj_Pathfinder.hpp"
#include "../Stream/SpeechManager.hpp"
#include <cstdint>
#include "../../../bware/inc/bware.hpp"
#include "../EAXSound.hpp"
#include "../carsfx/SFXObj_NISStream.hpp"
#include "../../EAXSound/SND_GEN/NISAudio.hpp"

// PC TypeInfo 0x8efd84; all four original fields traced.
#pragma data_seg(push, ".data$464")
SndBase::TypeInfo SFXObj_NISStream::s_TypeInfo = {static_cast<int>(0x50u), const_cast<char*>("SFXObj_NISStream"), &SndBase::s_TypeInfo, &SFXObj_NISStream::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXObj_NISStream::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_NISStream::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXObj_NISStream::Destroy()
{

}

#pragma bss_seg(".bss$063")
bool SFXObj_NISStream::m_bNISButtonThroughAnimationReady;
#pragma bss_seg(MW_ZERO_SECTION)

#pragma bss_seg(".bss$062")
bool SFXObj_NISStream::m_bNISAudioStreamReady;
#pragma bss_seg(MW_ZERO_SECTION)

#pragma bss_seg(".bss$064")
bool SFXObj_NISStream::m_bNISButtonThroughReady;
#pragma bss_seg(MW_ZERO_SECTION)


SFXObj_NISStream::SFXObj_NISStream()
{
    m_bNISAnimationReady = false;
    m_bNISButtonThroughAnimationReady = false;
    m_bNISAudioStreamReady = false;
    m_bNISButtonThroughReady = false;
    m_bBackupStreamCleared = true;
    m_mselapsedtimecb = 0;
}


SFXObj_NISStream::~SFXObj_NISStream()
{
    Destroy();
    g_pEAXSound->SetSFXBaseObject(0, static_cast<eMAINMAPSTATES>(0), 5, 0);
}


int GetCsisEventIndex(unsigned int hash)
{
    for (int index = 0; index < 68; ++index)
        if (uNIS_STRINGHASHMAP[index][0] == hash) return index;
    return -1;
}

unsigned int uNIS_STRINGHASHMAP[68][3];


void GenerateNISAnimHashMap()
{
    uNIS_STRINGHASHMAP[0][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("GenericStart"));
    uNIS_STRINGHASHMAP[0][1] = 262144u;
    uNIS_STRINGHASHMAP[0][0] = bStringHash("GenericStart");
    uNIS_STRINGHASHMAP[1][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis01"));
    uNIS_STRINGHASHMAP[1][1] = 1u;
    uNIS_STRINGHASHMAP[1][0] = bStringHash("IntroNis01");
    uNIS_STRINGHASHMAP[2][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis02"));
    uNIS_STRINGHASHMAP[2][1] = 2u;
    uNIS_STRINGHASHMAP[2][0] = bStringHash("IntroNis02");
    uNIS_STRINGHASHMAP[3][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis03"));
    uNIS_STRINGHASHMAP[3][1] = 4u;
    uNIS_STRINGHASHMAP[3][0] = bStringHash("IntroNis03");
    uNIS_STRINGHASHMAP[4][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis04"));
    uNIS_STRINGHASHMAP[4][1] = 8u;
    uNIS_STRINGHASHMAP[4][0] = bStringHash("IntroNis04");
    uNIS_STRINGHASHMAP[5][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis05"));
    uNIS_STRINGHASHMAP[5][1] = 16u;
    uNIS_STRINGHASHMAP[5][0] = bStringHash("IntroNis05");
    uNIS_STRINGHASHMAP[6][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis06"));
    uNIS_STRINGHASHMAP[6][1] = 32u;
    uNIS_STRINGHASHMAP[6][0] = bStringHash("IntroNis06");
    uNIS_STRINGHASHMAP[7][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis07"));
    uNIS_STRINGHASHMAP[7][1] = 64u;
    uNIS_STRINGHASHMAP[7][0] = bStringHash("IntroNis07");
    uNIS_STRINGHASHMAP[8][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis08"));
    uNIS_STRINGHASHMAP[8][1] = 128u;
    uNIS_STRINGHASHMAP[8][0] = bStringHash("IntroNis08");
    uNIS_STRINGHASHMAP[9][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis09"));
    uNIS_STRINGHASHMAP[9][1] = 256u;
    uNIS_STRINGHASHMAP[9][0] = bStringHash("IntroNis09");
    uNIS_STRINGHASHMAP[10][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNis10"));
    uNIS_STRINGHASHMAP[10][1] = 512u;
    uNIS_STRINGHASHMAP[10][0] = bStringHash("IntroNis10");
    uNIS_STRINGHASHMAP[11][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("Flythrough"));
    uNIS_STRINGHASHMAP[11][1] = 4096u;
    uNIS_STRINGHASHMAP[11][0] = bStringHash("Flythrough");
    uNIS_STRINGHASHMAP[12][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisDD"));
    uNIS_STRINGHASHMAP[12][1] = 16384u;
    uNIS_STRINGHASHMAP[12][0] = bStringHash("IntroNisDD");
    uNIS_STRINGHASHMAP[13][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisDDEnd"));
    uNIS_STRINGHASHMAP[13][1] = 524288u;
    uNIS_STRINGHASHMAP[13][0] = bStringHash("IntroNisDDEnd");
    uNIS_STRINGHASHMAP[14][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisToll01"));
    uNIS_STRINGHASHMAP[14][1] = 131072u;
    uNIS_STRINGHASHMAP[14][0] = bStringHash("IntroNisToll01");
    uNIS_STRINGHASHMAP[15][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("GarageEnter"));
    uNIS_STRINGHASHMAP[15][1] = 8192u;
    uNIS_STRINGHASHMAP[15][0] = bStringHash("GarageEnter");
    uNIS_STRINGHASHMAP[16][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("GarageExit"));
    uNIS_STRINGHASHMAP[16][1] = 8192u;
    uNIS_STRINGHASHMAP[16][0] = bStringHash("GarageExit");
    uNIS_STRINGHASHMAP[17][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("OPMRivalIntro"));
    uNIS_STRINGHASHMAP[17][1] = 32768u;
    uNIS_STRINGHASHMAP[17][0] = bStringHash("OPMRivalIntro");
    uNIS_STRINGHASHMAP[18][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL01"));
    uNIS_STRINGHASHMAP[18][1] = 1u;
    uNIS_STRINGHASHMAP[18][0] = bStringHash("IntroNisBL01");
    uNIS_STRINGHASHMAP[19][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL02"));
    uNIS_STRINGHASHMAP[19][1] = 2u;
    uNIS_STRINGHASHMAP[19][0] = bStringHash("IntroNisBL02");
    uNIS_STRINGHASHMAP[20][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL03"));
    uNIS_STRINGHASHMAP[20][1] = 4u;
    uNIS_STRINGHASHMAP[20][0] = bStringHash("IntroNisBL03");
    uNIS_STRINGHASHMAP[21][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL04"));
    uNIS_STRINGHASHMAP[21][1] = 8u;
    uNIS_STRINGHASHMAP[21][0] = bStringHash("IntroNisBL04");
    uNIS_STRINGHASHMAP[22][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL05"));
    uNIS_STRINGHASHMAP[22][1] = 16u;
    uNIS_STRINGHASHMAP[22][0] = bStringHash("IntroNisBL05");
    uNIS_STRINGHASHMAP[23][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL06"));
    uNIS_STRINGHASHMAP[23][1] = 32u;
    uNIS_STRINGHASHMAP[23][0] = bStringHash("IntroNisBL06");
    uNIS_STRINGHASHMAP[24][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL06End"));
    uNIS_STRINGHASHMAP[24][1] = 32u;
    uNIS_STRINGHASHMAP[24][0] = bStringHash("IntroNisBL06End");
    uNIS_STRINGHASHMAP[25][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL07"));
    uNIS_STRINGHASHMAP[25][1] = 64u;
    uNIS_STRINGHASHMAP[25][0] = bStringHash("IntroNisBL07");
    uNIS_STRINGHASHMAP[26][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL07End"));
    uNIS_STRINGHASHMAP[26][1] = 64u;
    uNIS_STRINGHASHMAP[26][0] = bStringHash("IntroNisBL07End");
    uNIS_STRINGHASHMAP[27][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL08"));
    uNIS_STRINGHASHMAP[27][1] = 128u;
    uNIS_STRINGHASHMAP[27][0] = bStringHash("IntroNisBL08");
    uNIS_STRINGHASHMAP[28][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL09"));
    uNIS_STRINGHASHMAP[28][1] = 256u;
    uNIS_STRINGHASHMAP[28][0] = bStringHash("IntroNisBL09");
    uNIS_STRINGHASHMAP[29][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL10"));
    uNIS_STRINGHASHMAP[29][1] = 512u;
    uNIS_STRINGHASHMAP[29][0] = bStringHash("IntroNisBL10");
    uNIS_STRINGHASHMAP[30][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL11"));
    uNIS_STRINGHASHMAP[30][1] = 1024u;
    uNIS_STRINGHASHMAP[30][0] = bStringHash("IntroNisBL11");
    uNIS_STRINGHASHMAP[31][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL12"));
    uNIS_STRINGHASHMAP[31][1] = 2048u;
    uNIS_STRINGHASHMAP[31][0] = bStringHash("IntroNisBL12");
    uNIS_STRINGHASHMAP[32][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL13"));
    uNIS_STRINGHASHMAP[32][1] = 4096u;
    uNIS_STRINGHASHMAP[32][0] = bStringHash("IntroNisBL13");
    uNIS_STRINGHASHMAP[33][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL14"));
    uNIS_STRINGHASHMAP[33][1] = 8192u;
    uNIS_STRINGHASHMAP[33][0] = bStringHash("IntroNisBL14");
    uNIS_STRINGHASHMAP[34][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL15"));
    uNIS_STRINGHASHMAP[34][1] = 16384u;
    uNIS_STRINGHASHMAP[34][0] = bStringHash("IntroNisBL15");
    uNIS_STRINGHASHMAP[35][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("IntroNisBL16"));
    uNIS_STRINGHASHMAP[35][1] = 32768u;
    uNIS_STRINGHASHMAP[35][0] = bStringHash("IntroNisBL16");
    uNIS_STRINGHASHMAP[36][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF02"));
    uNIS_STRINGHASHMAP[36][1] = 128u;
    uNIS_STRINGHASHMAP[36][0] = bStringHash("ArrestF02");
    uNIS_STRINGHASHMAP[37][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF06"));
    uNIS_STRINGHASHMAP[37][1] = 256u;
    uNIS_STRINGHASHMAP[37][0] = bStringHash("ArrestF06");
    uNIS_STRINGHASHMAP[38][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF07"));
    uNIS_STRINGHASHMAP[38][1] = 512u;
    uNIS_STRINGHASHMAP[38][0] = bStringHash("ArrestF07");
    uNIS_STRINGHASHMAP[39][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF14"));
    uNIS_STRINGHASHMAP[39][1] = 1024u;
    uNIS_STRINGHASHMAP[39][0] = bStringHash("ArrestF14");
    uNIS_STRINGHASHMAP[40][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF18"));
    uNIS_STRINGHASHMAP[40][1] = 16384u;
    uNIS_STRINGHASHMAP[40][0] = bStringHash("ArrestF18");
    uNIS_STRINGHASHMAP[41][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF23"));
    uNIS_STRINGHASHMAP[41][1] = 2048u;
    uNIS_STRINGHASHMAP[41][0] = bStringHash("ArrestF23");
    uNIS_STRINGHASHMAP[42][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM01"));
    uNIS_STRINGHASHMAP[42][1] = 1u;
    uNIS_STRINGHASHMAP[42][0] = bStringHash("ArrestM01");
    uNIS_STRINGHASHMAP[43][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM04"));
    uNIS_STRINGHASHMAP[43][1] = 2u;
    uNIS_STRINGHASHMAP[43][0] = bStringHash("ArrestM04");
    uNIS_STRINGHASHMAP[44][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM06"));
    uNIS_STRINGHASHMAP[44][1] = 4u;
    uNIS_STRINGHASHMAP[44][0] = bStringHash("ArrestM06");
    uNIS_STRINGHASHMAP[45][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM07"));
    uNIS_STRINGHASHMAP[45][1] = 32768u;
    uNIS_STRINGHASHMAP[45][0] = bStringHash("ArrestM07");
    uNIS_STRINGHASHMAP[46][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM14"));
    uNIS_STRINGHASHMAP[46][1] = 8u;
    uNIS_STRINGHASHMAP[46][0] = bStringHash("ArrestM14");
    uNIS_STRINGHASHMAP[47][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM16"));
    uNIS_STRINGHASHMAP[47][1] = 16u;
    uNIS_STRINGHASHMAP[47][0] = bStringHash("ArrestM16");
    uNIS_STRINGHASHMAP[48][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM19"));
    uNIS_STRINGHASHMAP[48][1] = 32u;
    uNIS_STRINGHASHMAP[48][0] = bStringHash("ArrestM19");
    uNIS_STRINGHASHMAP[49][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM23"));
    uNIS_STRINGHASHMAP[49][1] = 64u;
    uNIS_STRINGHASHMAP[49][0] = bStringHash("ArrestM23");
    uNIS_STRINGHASHMAP[50][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF02b"));
    uNIS_STRINGHASHMAP[50][1] = 128u;
    uNIS_STRINGHASHMAP[50][0] = bStringHash("ArrestF02b");
    uNIS_STRINGHASHMAP[51][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF06b"));
    uNIS_STRINGHASHMAP[51][1] = 256u;
    uNIS_STRINGHASHMAP[51][0] = bStringHash("ArrestF06b");
    uNIS_STRINGHASHMAP[52][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF07b"));
    uNIS_STRINGHASHMAP[52][1] = 512u;
    uNIS_STRINGHASHMAP[52][0] = bStringHash("ArrestF07b");
    uNIS_STRINGHASHMAP[53][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF14b"));
    uNIS_STRINGHASHMAP[53][1] = 1024u;
    uNIS_STRINGHASHMAP[53][0] = bStringHash("ArrestF14b");
    uNIS_STRINGHASHMAP[54][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF18b"));
    uNIS_STRINGHASHMAP[54][1] = 16384u;
    uNIS_STRINGHASHMAP[54][0] = bStringHash("ArrestF18b");
    uNIS_STRINGHASHMAP[55][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestF23b"));
    uNIS_STRINGHASHMAP[55][1] = 2048u;
    uNIS_STRINGHASHMAP[55][0] = bStringHash("ArrestF23b");
    uNIS_STRINGHASHMAP[56][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM01b"));
    uNIS_STRINGHASHMAP[56][1] = 1u;
    uNIS_STRINGHASHMAP[56][0] = bStringHash("ArrestM01b");
    uNIS_STRINGHASHMAP[57][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM04b"));
    uNIS_STRINGHASHMAP[57][1] = 2u;
    uNIS_STRINGHASHMAP[57][0] = bStringHash("ArrestM04b");
    uNIS_STRINGHASHMAP[58][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM06b"));
    uNIS_STRINGHASHMAP[58][1] = 4u;
    uNIS_STRINGHASHMAP[58][0] = bStringHash("ArrestM06b");
    uNIS_STRINGHASHMAP[59][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM07b"));
    uNIS_STRINGHASHMAP[59][1] = 32768u;
    uNIS_STRINGHASHMAP[59][0] = bStringHash("ArrestM07b");
    uNIS_STRINGHASHMAP[60][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM14b"));
    uNIS_STRINGHASHMAP[60][1] = 8u;
    uNIS_STRINGHASHMAP[60][0] = bStringHash("ArrestM14b");
    uNIS_STRINGHASHMAP[61][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM16b"));
    uNIS_STRINGHASHMAP[61][1] = 16u;
    uNIS_STRINGHASHMAP[61][0] = bStringHash("ArrestM16b");
    uNIS_STRINGHASHMAP[62][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM19b"));
    uNIS_STRINGHASHMAP[62][1] = 32u;
    uNIS_STRINGHASHMAP[62][0] = bStringHash("ArrestM19b");
    uNIS_STRINGHASHMAP[63][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("ArrestM23b"));
    uNIS_STRINGHASHMAP[63][1] = 64u;
    uNIS_STRINGHASHMAP[63][0] = bStringHash("ArrestM23b");
    uNIS_STRINGHASHMAP[64][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("EndingNis01"));
    uNIS_STRINGHASHMAP[64][1] = 131072u;
    uNIS_STRINGHASHMAP[64][0] = bStringHash("EndingNis01");
    uNIS_STRINGHASHMAP[65][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("EndingNis02"));
    uNIS_STRINGHASHMAP[65][1] = 262144u;
    uNIS_STRINGHASHMAP[65][0] = bStringHash("EndingNis02");
    uNIS_STRINGHASHMAP[66][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("EndingNis03"));
    uNIS_STRINGHASHMAP[66][1] = 524288u;
    uNIS_STRINGHASHMAP[66][0] = bStringHash("EndingNis03");
    uNIS_STRINGHASHMAP[67][2] = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>("EndingNis04"));
    uNIS_STRINGHASHMAP[67][1] = 1048576u;
    uNIS_STRINGHASHMAP[67][0] = bStringHash("EndingNis04");
}


void SFXObj_NISStream::InitSFX()
{
    SndBase::InitSFX();
    GenerateNISAnimHashMap();
    m_bNISAnimationReady=false;
    m_bNISButtonThroughAnimationReady=false;
    m_bNISAudioStreamReady=false;
    m_bNISButtonThroughReady=false;
    m_bBackupStreamCleared=true;
    g_pEAXSound->SetSFXBaseObject(this, eMM_MAIN, 5, 0);
}

int SFXObj_NISStream::m_mstimeelapsed = -1;


bool SFXObj_NISStream::QueueNISStream(unsigned int animation, int collection, void (*callback)(unsigned int, int), bool buttonThrough)
{
    m_mselapsedtimecb=callback;
    m_mstimeelapsed=0;
    return QueueNISStream(animation, collection, buttonThrough, true);
}

extern "C" void SNDSYS_service();

int SFXObj_NISStream::m_mslengthofstream = -1;


void SFXObj_NISStream::StopStream()
{
    Speech::Manager::GetSpeechModule(0)->PurgeSpeech();
}


void SFXObj_NISStream::NISActivityDone()
{
    GetOutputBlockPtr()[6]=0;
    GetOutputBlockPtr()[7]=0;
    m_mselapsedtimecb=0;
    m_mslengthofstream=-1;
    m_mstimeelapsed=-1;
    SFXObj_Pathfinder* pathfinder=static_cast<SFXObj_Pathfinder*>(g_pEAXSound->GetSFXBase_Object(0x40010010));
    if (pathfinder) pathfinder->m_Flags &= ~0x200u;
}


void SFXObj_NISStream::StartNIS()
{
    m_bNISAnimationReady=true;
    if (m_bNISAudioStreamReady) {
        Speech::Manager::GetSpeechModule(0)->PlayStream(2);
        SNDSYS_service();
        m_bNISAudioStreamReady=false;
    }
}


void SFXObj_NISStream::UpdateParams(float t )
{
    if (m_bNISAnimationReady && m_bNISAudioStreamReady) {
        bool result=Speech::Manager::GetSpeechModule(0)->PlayStream(2);
        EAXS_StreamChannel* channel=Speech::Manager::GetSpeechModule(0)->GetStreamChannel();
        if (m_mslengthofstream==0) {
            SNDSYS_service();
            m_mslengthofstream=channel->GetTimeRemaining();
        }
        if (result) {
            m_bNISAnimationReady=false;
            m_bNISAudioStreamReady=false;
            m_bBackupStreamCleared=false;
        }
    } else if (m_bNISButtonThroughAnimationReady && m_bNISButtonThroughReady) {
        if (Speech::Manager::GetSpeechModule(0)->PlayStream(7)) {
            m_bNISButtonThroughAnimationReady=false;
            m_bNISButtonThroughReady=false;
        }
    } else if (m_mselapsedtimecb) {
        EAXS_StreamChannel* channel=Speech::Manager::GetSpeechModule(0)->GetStreamChannel();
        if (m_mslengthofstream==0) m_mslengthofstream=channel->GetTimeRemaining();
        m_mstimeelapsed=channel->GetCurrentTime();
        m_mselapsedtimecb(m_animid,m_mstimeelapsed);
    }
}


void SFXObj_NISStream::PlayNISStream()
{
    m_bNISButtonThroughReady=false;
    m_bNISAudioStreamReady=true;
    m_mstimeelapsed=0;
    m_mslengthofstream=0;
    EAXS_StreamChannel* channel=Speech::Manager::GetSpeechModule(0)->GetStreamChannel();
    m_mslengthofstream=channel->GetTimeRemaining();
}


SndBase* SFXObj_NISStream::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXObj_NISStream;
    return new (GetStaticTypeInfo()->typeName, true) SFXObj_NISStream;
}

// Original raw globals BE7960/BE796C; native zero-fill and initialized byte1.
#pragma bss_seg(".bss$112")
unsigned int g_laststartanimid;
#pragma bss_seg(MW_ZERO_SECTION)
bool g_bWasLastNISaStart = true;

// Original generated names, exact PC InterfaceId bytes, and actual default
// handle initialization at startup; definition placement is journaled.
namespace Csis {
#pragma data_seg(push, ".data$502")
InterfaceId NIS_Select_StartId={"NIS_Select_Start",0x0BE4u,0x67D1u};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$503")
InterfaceId SoundFX_SelectId={"SoundFX_Select",0x0BE4u,0x2052u};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$504")
InterfaceId NIS_Select_BlacklistId={"NIS_Select_Blacklist",0x0BE4u,0x3B39u};
#pragma data_seg(pop)
#pragma data_seg(push, ".data$505")
InterfaceId NIS_Select_EndId={"NIS_Select_End",0x0BE4u,0x4888u};
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$700")
FunctionHandle gNIS_Select_StartHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$703")
FunctionHandle gSoundFX_SelectHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$699")
FunctionHandle gNIS_Select_BlacklistHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$701")
FunctionHandle gNIS_Select_EndHandle;
#pragma bss_seg(pop)
}

// Original static member, raw FDR10 type00B6EA48; PC zero-fill byte00914343.
bool SFXObj_NISStream::m_bIsButtonThrough=false;

// PC 004E7D30..004E8031; both stream-selection phases and every failure path.
bool SFXObj_NISStream::QueueNISStream(unsigned int anim_id, int camera_track_number,
                                    bool bbuttonthrough, bool btracktime)
{
    m_bNISAnimationReady=false;
    m_animid=anim_id;
    if (!btracktime) m_mselapsedtimecb=0;
    Speech::Module* streamModule=Speech::Manager::GetSpeechModule(0);
    m_bIsButtonThrough=bbuttonthrough;
    if (bbuttonthrough==true || streamModule->GetStreamChannel()->IsPlaying())
        Speech::Manager::GetSpeechModule(0)->PurgeSpeech();

    Csis::Type_NIS_Track csiscamtrack=Csis::Type_NIS_Track_Track00;
    switch (camera_track_number) {
    case 1: csiscamtrack=Csis::Type_NIS_Track_Track01; break;
    case 2: csiscamtrack=Csis::Type_NIS_Track_Track02; break;
    case 3: csiscamtrack=Csis::Type_NIS_Track_Track03; break;
    case 4: csiscamtrack=Csis::Type_NIS_Track_Track04; break;
    case 5: csiscamtrack=Csis::Type_NIS_Track_Track05; break;
    case 6: csiscamtrack=Csis::Type_NIS_Track_Track06; break;
    case 7: csiscamtrack=Csis::Type_NIS_Track_Track07; break;
    case 8: csiscamtrack=Csis::Type_NIS_Track_Track08; break;
    case 9: csiscamtrack=Csis::Type_NIS_Track_Track09; break;
    case 10: csiscamtrack=Csis::Type_NIS_Track_Track10; break;
    case 11: csiscamtrack=Csis::Type_NIS_Track_Track11; break;
    case 12: csiscamtrack=Csis::Type_NIS_Track_Track12; break;
    case 13: csiscamtrack=Csis::Type_NIS_Track_Track13; break;
    default: break;
    }
    int CSISindex=GetCsisEventIndex(anim_id);
    if (CSISindex==-1) {
        m_bNISAudioStreamReady=true;
        SetSoundControlState(false,SNDSTATE_NIS_STORY,const_cast<char*>("Clear NIS"));
        SetSoundControlState(false,SNDSTATE_NIS_INTRO,const_cast<char*>("Clear NIS"));
        SetSoundControlState(false,SNDSTATE_NIS_321,const_cast<char*>("Clear NIS"));
        SetSoundControlState(false,SNDSTATE_NIS_BLK,const_cast<char*>("Clear NIS"));
        SetSoundControlState(false,SNDSTATE_NIS_ARREST,const_cast<char*>("Clear NIS"));
        return false;
    }
    if (CSISindex) csiscamtrack=Csis::Type_NIS_Track_Track00;
    SFXObj_Pathfinder* ppf=static_cast<SFXObj_Pathfinder*>(g_pEAXSound->GetSFXBase_Object(0x40010010));
    bool breturn;
    if (CSISindex<=17) {
        // These two alternatives are present even under the native <=17 gate.
        if (CSISindex==24) { CSISindex=23; bbuttonthrough=true; }
        else if (CSISindex==26) { CSISindex=25; bbuttonthrough=true; }
        g_laststartanimid=anim_id;
        g_bWasLastNISaStart=true;
        if (bbuttonthrough==true) {
            SetSoundControlState(false,SNDSTATE_NIS_321,const_cast<char*>("NIS 321"));
            Csis::SelectNisStartSpeech(static_cast<Csis::Type_NIS_Scene_Start>(uNIS_STRINGHASHMAP[CSISindex][1]),
                                      csiscamtrack,Csis::Type_NIS_Section_End);
            breturn=Speech::Manager::GetSpeechModule(0)->QueStream(STRM_NIS_RACE_START,PlayNISStream,false);
            GetOutputBlockPtr()[6]=0;
            if (ppf) ppf->SetNISPlaying(false);
        } else {
            Csis::SelectNisStartSpeech(static_cast<Csis::Type_NIS_Scene_Start>(uNIS_STRINGHASHMAP[CSISindex][1]),
                                      csiscamtrack,Csis::Type_NIS_Section_Complete);
            breturn=Speech::Manager::GetSpeechModule(0)->QueStream(STRM_NIS_RACE_START,PlayNISStream,false);
            GetOutputBlockPtr()[6]=32767;
            if (ppf) ppf->SetNISPlaying(true);
        }
    } else if (CSISindex<=35) {
        g_laststartanimid=anim_id;
        g_bWasLastNISaStart=true;
        if (bbuttonthrough==true) {
            SetSoundControlState(false,SNDSTATE_NIS_321,const_cast<char*>("NIS 321"));
            Csis::SelectNisBlacklistSpeech(csiscamtrack,Csis::Type_NIS_Section_End,
                static_cast<Csis::Type_NIS_Blacklist>(uNIS_STRINGHASHMAP[CSISindex][1]));
            breturn=Speech::Manager::GetSpeechModule(0)->QueStream(STRM_NIS_RACE_START,PlayNISStream,false);
            GetOutputBlockPtr()[6]=0;
            if (ppf) ppf->SetNISPlaying(false);
        } else {
            Csis::SelectNisBlacklistSpeech(csiscamtrack,Csis::Type_NIS_Section_Complete,
                static_cast<Csis::Type_NIS_Blacklist>(uNIS_STRINGHASHMAP[CSISindex][1]));
            breturn=Speech::Manager::GetSpeechModule(0)->QueStream(STRM_NIS_RACE_START,PlayNISStream,false);
            GetOutputBlockPtr()[6]=32767;
            if (ppf) ppf->SetNISPlaying(true);
        }
    } else {
        g_bWasLastNISaStart=false;
        Csis::SelectNisEndSpeech(static_cast<Csis::Type_NIS_Scene_End>(uNIS_STRINGHASHMAP[CSISindex][1]),
                                Csis::Type_NIS_Track_Track00,Csis::Type_NIS_Section_Complete);
        breturn=Speech::Manager::GetSpeechModule(0)->QueStream(STRM_NIS_BUSTED,PlayNISStream,false);
        GetOutputBlockPtr()[7]=32767;
        if (ppf) ppf->SetNISPlaying(true);
    }
    if (!breturn) m_bNISAudioStreamReady=true;
    return breturn;
}

// PC 004E0880; original own method and the flag consumed by UpdateParams.
void SFXObj_NISStream::StartNISButtonThrough()
{
    m_bNISButtonThroughAnimationReady=true;
}

// PC 004E0990; preserve the actual getter call even though its result is unused.
void SFXObj_NISStream::AnimationEnded(bool bunloaded)
{
    if (bunloaded) Speech::Manager::GetSpeechModule(0);
}

// PC 004E09F0; original own static callback and the matching ready flag.
void SFXObj_NISStream::PlayNISButtonThroughStream()
{
    m_bNISButtonThroughReady=true;
}

