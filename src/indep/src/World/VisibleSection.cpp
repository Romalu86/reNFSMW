#include "VisibleSection.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
#include <cmath>
#include <new>

void InitVisibleZones();
void RefreshTrackStreamer();
// Original globals0178151C/01781528, independently named loader references.
DrivableScenerySection* pSectionD9;
DrivableScenerySection* pSectionC14;

// Original own global0177AF88. Native cinit0088B200 constructs009A3B50
// through the complete existing ctor; its destructor resets the embedded free
// list before normal member-list destruction. The asserted named size is0x6830.
VisibleSectionManager TheVisibleSectionManager;

// PC00731E70; complete native chunk dispatch, memory-image strides and reload.
int VisibleSectionManager::Loader(bChunk* chunk)
{
    if (chunk->ID==0x80034150u) {
        bChunk* last_chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size);
        for (chunk=chunk+1;chunk<last_chunk;
             chunk=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(chunk+1)+chunk->Size)) {
            switch (chunk->ID) {
            case 0x34152u: {
                VisibleSectionBoundary* boundary=reinterpret_cast<VisibleSectionBoundary*>(chunk+1);
                char* pc_boundary_chunk_end=reinterpret_cast<char*>(chunk+1)+chunk->Size;
                while (reinterpret_cast<char*>(boundary)<pc_boundary_chunk_end) {
                    const signed char pc_boundary_letter=static_cast<signed char>(boundary->SectionNumber/100+64);
                    if (pc_boundary_letter>='A' && pc_boundary_letter<='T'
                        && boundary->SectionNumber%100>=1
                        && boundary->SectionNumber%100<ScenerySectionLODOffset)
                        DrivableBoundaryList.AddTail(boundary);
                    else NonDrivableBoundaryList.AddTail(boundary);
                    boundary=reinterpret_cast<VisibleSectionBoundary*>(
                        reinterpret_cast<char*>(boundary)+36+8*boundary->NumPoints);
                }
                break;
            }
            case 0x34153u: {
                DrivableScenerySection* section=reinterpret_cast<DrivableScenerySection*>(chunk+1);
                char* pc_drivable_chunk_end=reinterpret_cast<char*>(chunk+1)+chunk->Size;
                while (reinterpret_cast<char*>(section)<pc_drivable_chunk_end) {
                    DrivableSectionList.AddTail(section);
                    section->pBoundary=FindBoundary(section->SectionNumber);
                    section=reinterpret_cast<DrivableScenerySection*>(
                        reinterpret_cast<char*>(section)+20+2*section->MaxVisibleSections);
                }
                pSectionD9=FindDrivableSection(409);
                pSectionC14=FindDrivableSection(314);
                break;
            }
            case 0x34151u:
                pInfo=reinterpret_cast<VisibleSectionManagerInfo*>(chunk+1);
                ScenerySectionLODOffset=pInfo->LODOffset;
                break;
            case 0x34155u: {
                LoadingSection* loading_sections=reinterpret_cast<LoadingSection*>(chunk+1);
                LoadingSection* section=loading_sections;
                int n=static_cast<int>(static_cast<unsigned int>(chunk->Size)/76u);
                while (n>0) {
                    LoadingSectionList.AddTail(section);
                    ++section;
                    --n;
                }
                break;
            }
            default:
                break;
            }
        }
        InitVisibleZones();
        RefreshTrackStreamer();
        return 1;
    }
    if (chunk->ID==0x34158u) {
        OverlayList.AddTail(reinterpret_cast<VisibleSectionOverlay*>(chunk+1));
        return 1;
    }
    return 0;
}

// PC00732140; original LoaderTable slot2 independently binds this wrapper.
int LoaderVisibleSections(bChunk* chunk)
{
    return TheVisibleSectionManager.Loader(chunk);
}

struct SectionRemapper { short SectionNumber,SectionNumber2P; };
// Complete PC-only initialized arrays, recovered from every native word store
// in00889F70..0088A883 and0088A890..0088B1FD. No PS2 table values substituted.
SectionRemapper SectionRemapperTable_Gamecube[129]={
    {407,1101},
    {447,1141},
    {421,1102},
    {461,1142},
    {429,1103},
    {469,1143},
    {435,1104},
    {475,1144},
    {438,1105},
    {478,1145},
    {604,1106},
    {644,1146},
    {611,1107},
    {651,1147},
    {613,1108},
    {653,1148},
    {702,1109},
    {742,1149},
    {703,1110},
    {743,1150},
    {704,1111},
    {744,1151},
    {708,1112},
    {748,1152},
    {709,1113},
    {749,1153},
    {710,1114},
    {750,1154},
    {712,1115},
    {752,1155},
    {714,1116},
    {754,1156},
    {715,1117},
    {755,1157},
    {720,1118},
    {760,1158},
    {722,1119},
    {762,1159},
    {729,1120},
    {769,1160},
    {730,1121},
    {770,1161},
    {802,1122},
    {842,1162},
    {803,1123},
    {843,1163},
    {804,1124},
    {844,1164},
    {810,1125},
    {850,1165},
    {811,1126},
    {851,1166},
    {813,1127},
    {853,1167},
    {815,1128},
    {855,1168},
    {818,1129},
    {858,1169},
    {907,1130},
    {947,1170},
    {913,1131},
    {953,1171},
    {919,1132},
    {959,1172},
    {920,1133},
    {960,1173},
    {922,1134},
    {962,1174},
    {931,1135},
    {971,1175},
    {932,1136},
    {972,1176},
    {1009,1137},
    {1049,1177},
    {1010,1138},
    {1050,1178},
    {1509,1139},
    {1549,1179},
    {1604,1401},
    {1644,1441},
    {1605,1402},
    {1645,1442},
    {1607,1403},
    {1647,1443},
    {1610,1404},
    {1650,1444},
    {1617,1405},
    {1657,1445},
    {1622,1406},
    {1662,1446},
    {1633,1407},
    {1673,1447},
    {1703,1408},
    {1743,1448},
    {1705,1409},
    {1745,1449},
    {1710,1410},
    {1750,1450},
    {1712,1411},
    {1752,1451},
    {1716,1412},
    {1756,1452},
    {1723,1413},
    {1763,1453},
    {1801,1414},
    {1841,1454},
    {1803,1415},
    {1843,1455},
    {1804,1416},
    {1844,1456},
    {1807,1417},
    {1847,1457},
    {1816,1418},
    {1856,1458},
    {1818,1419},
    {1858,1459},
    {1826,1420},
    {1866,1460},
    {1833,1421},
    {1873,1461},
    {2201,2299},
    {2204,2298},
    {2206,2297},
    {2214,2296},
    {2219,2295},
    {2222,2294},
    {2259,2293},
    {2271,2292},
    {2270,2291}
};
SectionRemapper SectionRemapperTable[134]={
    {1703,1739},
    {1743,1779},
    {708,739},
    {748,779},
    {611,639},
    {651,679},
    {810,839},
    {850,879},
    {1712,1738},
    {1752,1778},
    {712,738},
    {752,778},
    {804,838},
    {844,878},
    {710,737},
    {750,777},
    {720,736},
    {760,776},
    {1617,1737},
    {1657,1777},
    {1604,1733},
    {1644,1773},
    {1605,1734},
    {1645,1774},
    {1607,1735},
    {1647,1775},
    {1610,1736},
    {1650,1776},
    {435,439},
    {475,479},
    {416,338},
    {456,378},
    {421,337},
    {461,377},
    {2006,2034},
    {2046,2074},
    {2008,2035},
    {2048,2075},
    {2009,2036},
    {2049,2076},
    {2013,2037},
    {2053,2077},
    {2017,2038},
    {2057,2078},
    {2022,2039},
    {2062,2079},
    {1816,1936},
    {1856,1976},
    {1826,1938},
    {1866,1978},
    {1817,1937},
    {1857,1977},
    {1818,1939},
    {1858,1979},
    {1803,1935},
    {1843,1975},
    {1807,1934},
    {1847,1974},
    {1833,1933},
    {1873,1973},
    {1801,1928},
    {1841,1968},
    {1802,1927},
    {1842,1967},
    {1814,1926},
    {1854,1966},
    {1820,1925},
    {1860,1965},
    {1821,1924},
    {1861,1964},
    {1827,1923},
    {1867,1963},
    {1828,1236},
    {1868,1276},
    {1535,1932},
    {1575,1972},
    {1509,1931},
    {1549,1971},
    {1526,1930},
    {1566,1970},
    {1532,1929},
    {1572,1969},
    {1535,1237},
    {1575,1277},
    {902,939},
    {942,979},
    {903,938},
    {943,978},
    {901,937},
    {941,977},
    {920,936},
    {960,976},
    {922,935},
    {962,975},
    {931,1238},
    {971,1278},
    {932,1239},
    {972,1279},
    {1009,1039},
    {1049,1079},
    {1010,1038},
    {1050,1078},
    {606,638},
    {646,678},
    {613,637},
    {653,677},
    {802,837},
    {842,877},
    {803,836},
    {843,876},
    {811,835},
    {851,875},
    {815,834},
    {855,874},
    {717,735},
    {757,775},
    {2214,2299},
    {2204,2298},
    {2241,2297},
    {2231,2296},
    {2255,2295},
    {502,539},
    {542,579},
    {503,538},
    {543,578},
    {505,537},
    {545,577},
    {508,536},
    {548,576},
    {501,535},
    {541,575},
    {1312,1339},
    {1352,1379},
    {309,339}
};

#pragma data_seg(push, ".data$E7$1")
int ScenerySectionLODOffset=10;
#pragma data_seg(pop)
VisibleGroupInfo VisibleGroupInfoTable[5]={
    {const_cast<char*>("BARRIER_"),true},
    {const_cast<char*>("BARRIERS_"),true},
    {const_cast<char*>("PLAYER_BARRIERS_"),true},
    {const_cast<char*>("SCENERY_GROUP_"),true},
    {const_cast<char*>("FREE_ROAM"),false}
};

// PC 0072E9E0 | PS2 __21VisibleSectionManager
VisibleSectionManager::VisibleSectionManager()
{
    pBoundaryChunks=0;pInfo=0;pActiveOverlay=0;pUndoOverlay=0;
    std::memset(UserInfoTable,0,sizeof(UserInfoTable));
    NumAllocatedUserInfo=0;
    for(int i=0;i<512;++i)
        UnallocatedUserInfoList.AddTail(reinterpret_cast<UnallocatedVisibleSectionUserInfo*>(UserInfoStorageTable+i));
    VisibleBitTables=0;
    std::memset(EnabledGroups,0,sizeof(EnabledGroups));
}

// PC 007242A0 | PS2 Get2PlayerSectionNumber__FiPCc
int Get2PlayerSectionNumber(int section_number,const char* build_platform)
{
    if(bStrICmp(build_platform,"PC")==0)return section_number;
    const signed char letter=static_cast<signed char>(section_number/100+64);
    if(letter=='Y')return static_cast<short>(section_number%100+2300);
    if(letter=='X')return static_cast<short>(section_number%100+2100);
    SectionRemapper* table=SectionRemapperTable;
    int count=134;
    if(bStrICmp(build_platform,"GAMECUBE")==0)
    {
        table=SectionRemapperTable_Gamecube;
        count=129;
    }
    for(int i=0;i<count;++i)if(table[i].SectionNumber==section_number)return table[i].SectionNumber2P;
    return section_number;
}
// PC 00724340 | PS2 Get2PlayerSectionNumber__Fi
int Get2PlayerSectionNumber(int section_number)
{
    return Get2PlayerSectionNumber(section_number,"PC");
}
// PC 00724360 | PS2 Get1PlayerSectionNumber__FiPCc
int Get1PlayerSectionNumber(int section_number_2p,const char* build_platform)
{
    static bool initialized=false;
    static int map_table[2800];
    if(!initialized)
    {
        std::memset(map_table,0,sizeof(map_table));
        initialized=true;
        for(int sec_1p=0;sec_1p<2800;++sec_1p)
        {
            int sec_2p=Get2PlayerSectionNumber(sec_1p,build_platform);
            if(sec_2p!=sec_1p)map_table[sec_2p]=sec_1p;
        }
    }
    return map_table[section_number_2p]?map_table[section_number_2p]:section_number_2p;
}
// PC 007243C0 | PS2 GetBoundarySectionNumber__FiPCc
int GetBoundarySectionNumber(int section_number,const char* platform_name)
{
    section_number=Get1PlayerSectionNumber(section_number,platform_name);
    const int number=section_number%100;
    if(number>=ScenerySectionLODOffset&&number<2*ScenerySectionLODOffset)section_number-=ScenerySectionLODOffset;
    return section_number;
}
// PC 00724400 | PS2 GetScenerySectionNumber__FPCc
int GetScenerySectionNumber(const char* section_name)
{
    if(!section_name||bStrLen(section_name)<2)return 0;
    signed char letter=static_cast<signed char>(*section_name);
    if(letter>='a'&&letter<='z')letter&=0x5f;
    const int number=static_cast<short>((letter-'@')*100+bStrToLong(section_name+1));
    return number>=0&&number<2800?number:0;
}
// PC 00724450 | PS2 GetScenerySectionName__FPci
char* GetScenerySectionName(char* text,int section_number)
{
    if(section_number<=0){text[0]='-';text[1]='-';text[2]=0;}
    else bSPrintf(text,"%c%d",static_cast<signed char>(section_number/100+64),section_number%100);
    return text;
}
// PC 00724490 | PS2 GetScenerySectionName__Fi
char* GetScenerySectionName(int section_number)
{
    static char text[4][16];
    static int counter=0;
    return GetScenerySectionName(text[counter++&3],section_number);
}
// PC 007244F0 | PS2 MyIsPointInPoly__FPC8bVector2T0i
static bool MyIsPointInPoly(const bVector2* point,const bVector2* points,int num_points)
{
    bool inside=false;
    for(int i=0,j=num_points-1;i<num_points;j=i++)
        if(((points[i].y<=point->y&&point->y<points[j].y)||
            (points[j].y<=point->y&&point->y<points[i].y))&&
           (points[j].x-points[i].x)*(point->y-points[i].y)/
           (points[j].y-points[i].y)+points[i].x>point->x)
            inside=!inside;
    return inside;
}
// PC 007247A0 | PS2 IsPointInside__22VisibleSectionBoundaryPC8bVector2
bool VisibleSectionBoundary::IsPointInside(const bVector2* point)
{
    if(!bBoundingBoxIsInside(&BBoxMin,&BBoxMax,point,0.0f))return false;
    return MyIsPointInPoly(point,Points,NumPoints);
}
// PC 007247E0 | PS2 GetDistanceOutside__22VisibleSectionBoundaryPC8bVector2f
float VisibleSectionBoundary::GetDistanceOutside(const bVector2* point,float max_distance)
{
    if(!bBoundingBoxIsInside(&BBoxMin,&BBoxMax,point,max_distance))return max_distance;
    if(IsPointInside(point))return 0.0f;
    float distance=max_distance;
    for(int i=0;i<NumPoints;++i)
    {
        float current=bDistToLine(point,Points+i,Points+(i+1)%NumPoints);
        if(current<distance)distance=current;
    }
    return distance;
}
// PC 007248A0 | PS2 GetDistanceInside__22VisibleSectionBoundaryPC8bVector2
float VisibleSectionBoundary::GetDistanceInside(const bVector2* point)
{
    if(!IsPointInside(point))return 0.0f;
    float dx=point->x-Points[0].x,dy=point->y-Points[0].y;
    float distance=std::sqrt(dx*dx+dy*dy);
    for(int i=0;i<NumPoints;++i)
    {
        const bVector2& first=Points[i];
        const bVector2& second=Points[(i+1)%NumPoints];
        bVector2 delta(point->x-first.x, point->y-first.y);
        bVector2 direction(second.x-first.x, second.y-first.y);
        float length=std::sqrt(direction.x*direction.x+direction.y*direction.y);
        bNormalize(&direction,&direction);
        float along=delta.x*direction.x+delta.y*direction.y;
        float across=-direction.x*delta.y+delta.x*direction.y;
        float current;
        if(along<0.0f)current=std::sqrt(along*along+across*across);
        else if(along>length)
        {
            float beyond=along-length;
            current=std::sqrt(beyond*beyond+across*across);
        }
        else current=std::fabs(across);
        if(current<distance)distance=current;
    }
    return distance;
}
// PC 00724A30 | PS2 GetCentre__22VisibleSectionBoundaryP8bVector2
void VisibleSectionBoundary::GetCentre(bVector2* centre)
{
    const float x=Centre.x;
    const float y=Centre.y;
    centre->x=x;
    centre->y=y;
}
// PC 00729850 | PS2 AddVisibleSection__22DrivableScenerySectioni
void DrivableScenerySection::AddVisibleSection(int section_number)
{
    if(NumVisibleSections>=MaxVisibleSections)return;
    for(int i=0;i<NumVisibleSections;++i)if(VisibleSections[i]==section_number)return;
    VisibleSections[NumVisibleSections++]=static_cast<short>(section_number);
    if(NumVisibleSections>MostVisibleSections)MostVisibleSections=static_cast<signed char>(NumVisibleSections);
}
// PC 00724A50 | PS2 IsSectionVisible__22DrivableScenerySectioni
bool DrivableScenerySection::IsSectionVisible(int section_number)
{
    for(int i=0;i<NumVisibleSections;++i)if(VisibleSections[i]==section_number)return true;
    return false;
}
// PC 00724A80 | PS2 RemoveVisibleSection__22DrivableScenerySectioni
void DrivableScenerySection::RemoveVisibleSection(int section)
{
    for(int i=0;i<NumVisibleSections;++i)
        if(VisibleSections[i]==section)
        {
            for(int j=i;j<NumVisibleSections-1;++j)VisibleSections[j]=VisibleSections[j+1];
            VisibleSections[--NumVisibleSections]=0;
            return;
        }
}
// PC 00724AF0 | PS2 SortVisibleSections__22DrivableScenerySection
void DrivableScenerySection::SortVisibleSections()
{
    bool swapped;
    do
    {
        swapped=false;
        for(int i=0;i<NumVisibleSections-1;++i)
            if(VisibleSections[i+1]<VisibleSections[i])
            {
                short value=VisibleSections[i+1];
                VisibleSections[i+1]=VisibleSections[i];
                VisibleSections[i]=value;
                swapped=true;
            }
    }while(swapped);
}
// PC 00724B30 | PS2 AddVisibleTextureSection__21VisibleTextureSections
void VisibleTextureSection::AddVisibleTextureSection(short section_number)
{
    if(NumVisibleFromSections>=128)return;
    int found=-1;
    for(int i=0;i<NumVisibleFromSections;++i)
        if(VisibleFromSections[i]==section_number) { found=i;break; }
    if(found<0) VisibleFromSections[NumVisibleFromSections++]=section_number;
}
// PC 00724B90 | PS2 AddSuperTextureSection__21VisibleTextureSections
void VisibleTextureSection::AddSuperTextureSection(short section_number)
{
    if(NumSuperSections>=32)return;
    int found=-1;
    for(int i=0;i<NumSuperSections;++i)
        if(SuperSections[i]==section_number) { found=i;break; }
    if(found<0) SuperSections[NumSuperSections++]=section_number;
}
// PC 00724BF0 | PS2 RemoveVisibleTextureSection__21VisibleTextureSections
void VisibleTextureSection::RemoveVisibleTextureSection(short section)
{
    for(int i=0;i<NumVisibleFromSections;++i)
        if(VisibleFromSections[i]==section)
        {
            for(int j=i;j<NumVisibleFromSections-1;++j)VisibleFromSections[j]=VisibleFromSections[j+1];
            VisibleFromSections[--NumVisibleFromSections]=0;
            return;
        }
}
// PC 00724C60 | PS2 RemoveSuperTextureSection__21VisibleTextureSections
void VisibleTextureSection::RemoveSuperTextureSection(short section)
{
    for(int i=0;i<NumSuperSections;++i)
        if(SuperSections[i]==section)
        {
            for(int j=i;j<NumSuperSections-1;++j)SuperSections[j]=SuperSections[j+1];
            SuperSections[--NumSuperSections]=0;
            return;
        }
}
// PC 00724CF0 | PS2 RemoveDrivableSection__14LoadingSectioni
void LoadingSection::RemoveDrivableSection(int section)
{
    for(int i=0;i<NumDrivableSections;++i)
        if(DrivableSections[i]==section)
        {
            for(int j=i;j<NumDrivableSections-1;++j)DrivableSections[j]=DrivableSections[j+1];
            DrivableSections[--NumDrivableSections]=0;
            return;
        }
}
// PC 00724D60 | PS2 RemoveExtraSection__14LoadingSectioni
void LoadingSection::RemoveExtraSection(int section)
{
    for(int i=0;i<NumExtraSections;++i)
        if(ExtraSections[i]==section)
        {
            for(int j=i;j<NumExtraSections-1;++j)ExtraSections[j]=ExtraSections[j+1];
            ExtraSections[--NumExtraSections]=0;
            return;
        }
}
// PC 00724DD0 | PS2 GetDrivableSectionNames__14LoadingSectionPci
char* LoadingSection::GetDrivableSectionNames(char* text,int)
{
    int length=0;
    for(int i=0;i<NumDrivableSections;++i)
        length+=bSPrintf(text+length,"%s ",GetScenerySectionName(DrivableSections[i]));
    return text;
}
// PC 00724E70 | PS2 BuildTable__22VisibleSectionBitTablePsi
#pragma optimize("y", off)
int VisibleSectionBitTable::BuildTable(short* table,int table_size)
{
    int count=0;
    // PC reads the last word at byte348, including two bytes beyond Bits[350].
    // Keep that original read; changing its bound would change PC behavior.
    for(int byte=0;byte<350;byte+=4)
        if(*reinterpret_cast<const unsigned int*>(Bits+byte))
            for(int section=byte*8;section<byte*8+32;++section)
                if((Bits[section>>3]&(1u<<(section&7)))&&count<table_size)
                    table[count++]=static_cast<short>(section);
    return count;
}
#pragma optimize("", on)
// PC 00724EE0 | PS2 SortFunction__21OverrideSectionObjectP21OverrideSectionObjectT1
int OverrideSectionObject::SortFunction(OverrideSectionObject* before,OverrideSectionObject* after)
{
    if(before->SectionNumber>after->SectionNumber)return 0;
    if(before->SectionNumber<after->SectionNumber)return 1;
    return std::strcmp(before->ObjectName,after->ObjectName)<=0;
}
// PC 007298B0 | PS2 FindVisibleTextureSection__21VisibleSectionManageri
VisibleTextureSection* VisibleSectionManager::FindVisibleTextureSection(int section_number)
{
    for(bNode* node=VisibleTextureSectionList.HeadNode.Next;node!=&VisibleTextureSectionList.HeadNode;node=node->Next)
        if(static_cast<VisibleTextureSection*>(node)->SectionNumber==section_number)return static_cast<VisibleTextureSection*>(node);
    return 0;
}
// PC 007298E0 | PS2 FindLoadingSection__21VisibleSectionManageri
LoadingSection* VisibleSectionManager::FindLoadingSection(int drivable_section_number)
{
    for(bNode* node=LoadingSectionList.HeadNode.Next;node!=&LoadingSectionList.HeadNode;node=node->Next)
    {
        LoadingSection* loading=static_cast<LoadingSection*>(node);
        const int count=loading->NumDrivableSections;
        int found=-1;
        for(int i=0;i<count;++i)
            if(loading->DrivableSections[i]==static_cast<short>(drivable_section_number))
            {
                found=i;
                break;
            }
        if(found>=0)return loading;
    }
    return 0;
}
// PC 00729930 | PS2 FindLoadingSection__21VisibleSectionManagerPCc
LoadingSection* VisibleSectionManager::FindLoadingSection(const char* name)
{
    for(bNode* node=LoadingSectionList.HeadNode.Next;node!=&LoadingSectionList.HeadNode;node=node->Next)
    {
        LoadingSection* loading=static_cast<LoadingSection*>(node);
        if(bStrICmp(loading->Name,name)==0)return loading;
    }
    return 0;
}
// PC 00729970 | PS2 FindOverrideSectionObject__21VisibleSectionManagerPCcP21OverrideSectionObjectb
OverrideSectionObject* VisibleSectionManager::FindOverrideSectionObject(const char* name,
                                                                      OverrideSectionObject* prev_object,bool partial_compare)
{
    bNode* node=OverrideSectionObjectList.HeadNode.Next;
    if(prev_object)node=prev_object->Next;
    for(;node!=&OverrideSectionObjectList.HeadNode;node=node->Next)
    {
        OverrideSectionObject* object=static_cast<OverrideSectionObject*>(node);
        int comparison=partial_compare?_strnicmp(object->ObjectName,name,std::strlen(object->ObjectName)):
                              _stricmp(object->ObjectName,name);
        if(!comparison)return object;
    }
    return 0;
}
// PC 007299E0 | PS2 AllocateUserInfo__21VisibleSectionManageri
VisibleSectionUserInfo* VisibleSectionManager::AllocateUserInfo(int section)
{
    VisibleSectionUserInfo* info=UserInfoTable[section];
    if(!info)
    {
        ++NumAllocatedUserInfo;
        info=reinterpret_cast<VisibleSectionUserInfo*>(UnallocatedUserInfoList.RemoveHead());
        std::memset(info,0,sizeof(*info));
        UserInfoTable[section]=info;
    }
    ++info->ReferenceCount;
    return info;
}
// PC 00729AE0 | PS2 FindBoundary__21VisibleSectionManageri
VisibleSectionBoundary* VisibleSectionManager::FindBoundary(int section)
{
    for(bNode* node=DrivableBoundaryList.HeadNode.Next;node!=&DrivableBoundaryList.HeadNode;node=node->Next)
        if(static_cast<VisibleSectionBoundary*>(node)->SectionNumber==section)return static_cast<VisibleSectionBoundary*>(node);
    for(bNode* node=NonDrivableBoundaryList.HeadNode.Next;node!=&NonDrivableBoundaryList.HeadNode;node=node->Next)
        if(static_cast<VisibleSectionBoundary*>(node)->SectionNumber==section)return static_cast<VisibleSectionBoundary*>(node);
    return 0;
}
// PC 00729B20 | PS2 FindClosestBoundary__21VisibleSectionManagerPC8bVector2Pf
VisibleSectionBoundary* VisibleSectionManager::FindClosestBoundary(const bVector2* point,float* distance_outside)
{
    float closestDistance=9999999.0f;
    VisibleSectionBoundary* closest=0;
    for(bNode* node=DrivableBoundaryList.HeadNode.Next;node!=&DrivableBoundaryList.HeadNode;node=node->Next)
    {
        VisibleSectionBoundary* boundary=static_cast<VisibleSectionBoundary*>(node);
        if(boundary->IsPointInside(point))
        {
            boundary->Remove();
            bNode* head=DrivableBoundaryList.HeadNode.Next;
            DrivableBoundaryList.HeadNode.Next=boundary;head->Prev=boundary;
            boundary->Prev=&DrivableBoundaryList.HeadNode;boundary->Next=head;
            closest=boundary;closestDistance=0.0f;
            break;
        }
        float current=boundary->GetDistanceOutside(point,closestDistance);
        if(!closest||current<closestDistance||(current==closestDistance&&boundary->SectionNumber<closest->SectionNumber))
        {
            closest=boundary;closestDistance=current;
        }
    }
    if(distance_outside)*distance_outside=closestDistance;
    return closest;
}
// PC 00729BF0 | PS2 FindBoundary__21VisibleSectionManagerPC8bVector2
VisibleSectionBoundary* VisibleSectionManager::FindBoundary(const bVector2* point)
{
    for(bNode* node=DrivableBoundaryList.HeadNode.Next;node!=&DrivableBoundaryList.HeadNode;node=node->Next)
    {
        VisibleSectionBoundary* boundary=static_cast<VisibleSectionBoundary*>(node);
        if(boundary->IsPointInside(point))
        {
            boundary->Remove();
            bNode* head=DrivableBoundaryList.HeadNode.Next;
            DrivableBoundaryList.HeadNode.Next=boundary;head->Prev=boundary;
            boundary->Prev=&DrivableBoundaryList.HeadNode;boundary->Next=head;
            return boundary;
        }
    }
    float distance;
    VisibleSectionBoundary* boundary=FindClosestBoundary(point,&distance);
    return distance<0.1f?boundary:0;
}
// PC 00729C90 | PS2 FindCloseBoundaries__21VisibleSectionManagerPP22VisibleSectionBoundaryiPC8bVector2f
int VisibleSectionManager::FindCloseBoundaries(VisibleSectionBoundary** boundaries,int maximum,
                                              const bVector2* point,float distance)
{
    int count=0;
    for(bNode* node=DrivableBoundaryList.HeadNode.Next;node!=&DrivableBoundaryList.HeadNode;node=node->Next)
    {
        VisibleSectionBoundary* boundary=static_cast<VisibleSectionBoundary*>(node);
        if(boundary->GetDistanceOutside(point,distance)<distance&&count<maximum)boundaries[count++]=boundary;
    }
    return count;
}
// PC 00729CE0 | PS2 FindDrivableSection__21VisibleSectionManageri
DrivableScenerySection* VisibleSectionManager::FindDrivableSection(int section)
{
    for(bNode* node=DrivableSectionList.HeadNode.Next;node!=&DrivableSectionList.HeadNode;node=node->Next)
        if(static_cast<DrivableScenerySection*>(node)->SectionNumber==section)return static_cast<DrivableScenerySection*>(node);
    return 0;
}
// PC 0072CA00 | PS2 FindDrivableSection__21VisibleSectionManagerPC8bVector2
#pragma optimize("s", on)
DrivableScenerySection* VisibleSectionManager::FindDrivableSection(const bVector2* point)
{
    for(bNode* node=DrivableSectionList.HeadNode.Next;node!=&DrivableSectionList.HeadNode;node=node->Next)
    {
        DrivableScenerySection* section=static_cast<DrivableScenerySection*>(node);
        if(section->pBoundary->IsPointInside(point))
        {
            section->Remove();
            bNode* head=DrivableSectionList.HeadNode.Next;
            DrivableSectionList.HeadNode.Next=section;head->Prev=section;
            section->Prev=&DrivableSectionList.HeadNode;section->Next=head;
            return section;
        }
    }
    float distance;
    VisibleSectionBoundary* boundary=FindClosestBoundary(point,&distance);
    if(distance<0.1f)return FindDrivableSection(boundary->SectionNumber);
    return 0;
}
#pragma optimize("", on)
// PC 00729D10 | PS2 GetVisibleSectionChecksum__21VisibleSectionManageri
unsigned int VisibleSectionManager::GetVisibleSectionChecksum(int section_number)
{
    unsigned int checksum=0;
    for(bNode* node=DrivableSectionList.HeadNode.Next;node!=&DrivableSectionList.HeadNode;node=node->Next)
    {
        DrivableScenerySection* drivable=static_cast<DrivableScenerySection*>(node);
        if(drivable->IsSectionVisible(section_number))
        {
            VisibleSectionBoundary* boundary=drivable->pBoundary;
            // The PC repeats the whole-polygon CRC once for every point.
            for(int i=0;i<boundary->NumPoints;++i)
                checksum+=bCalculateCrc32(boundary->Points,boundary->NumPoints*sizeof(bVector2),~0u);
        }
    }
    return checksum;
}
// PC 00724FF0 | PS2 GetGroupInfo__21VisibleSectionManagerPCc
#pragma optimize("s", on)
VisibleGroupInfo* VisibleSectionManager::GetGroupInfo(const char* name)
{
    for(int i=0;i<5;++i)
        if(bStrNICmp(name,VisibleGroupInfoTable[i].SelectionSetName,bStrLen(VisibleGroupInfoTable[i].SelectionSetName))==0)
            return VisibleGroupInfoTable+i;
    return 0;
}
#pragma optimize("", on)
// PC 00725030 | PS2 IsGroupEnabled__21VisibleSectionManagerUi
bool VisibleSectionManager::IsGroupEnabled(unsigned int group_name_hash)
{
    for(int i=0;i<256;++i)if(EnabledGroups[i]==group_name_hash)return true;
    return false;
}
// PC 00725060 | PS2 EnableGroup__21VisibleSectionManagerUi
void VisibleSectionManager::EnableGroup(unsigned int group)
{
    for(int i=0;i<256;++i)if(!EnabledGroups[i]){EnabledGroups[i]=group;return;}
}
// PC 00725090 | PS2 DisableGroup__21VisibleSectionManagerUi
void VisibleSectionManager::DisableGroup(unsigned int group_name_hash)
{
    for(int i=0;i<256;++i)if(EnabledGroups[i]==group_name_hash)EnabledGroups[i]=0;
}
// PC 00729A80 | PS2 Unloader__21VisibleSectionManagerP6bChunk
int VisibleSectionManager::Unloader(bChunk* chunk)
{
    if(chunk->ID==0x80034150u)
    {
        DrivableBoundaryList.InitList();
        NonDrivableBoundaryList.InitList();
        LoadingSectionList.InitList();
        DrivableSectionList.InitList();
        pInfo=0;
        return 1;
    }
    if(chunk->ID==0x34158u)
    {
        reinterpret_cast<bNode*>(chunk+1)->Remove();
        return 1;
    }
    return 0;
}
// PC 0072C6A0 | PS2 UnloaderVisibleSections__FP6bChunk
int UnloaderVisibleSections(bChunk* chunk)
{
    return TheVisibleSectionManager.Unloader(chunk);
}
// PC 0072C750 | PS2 GetSectionsToLoad__21VisibleSectionManagerP14LoadingSectionPsi
int VisibleSectionManager::GetSectionsToLoad(LoadingSection* loading,short* sections,int maximum)
{
    if(!loading)return 0;
    int count=0;
    for(int i=0;i<loading->NumDrivableSections;++i)
    {
        DrivableScenerySection* drivable=FindDrivableSection(loading->DrivableSections[i]);
        if(!drivable)continue;
        for(int j=0;j<drivable->NumVisibleSections;++j)
        {
            short section=drivable->VisibleSections[j];
            int k=0;
            while(k<count&&sections[k]!=section)++k;
            if(k==count&&count<maximum)sections[count++]=section;
        }
    }
    for(int i=0;i<loading->NumExtraSections;++i)
    {
        int section=loading->ExtraSections[i];
        int k=0;
        while(k<count&&sections[k]!=static_cast<short>(section))++k;
        if(k==count&&count<maximum)sections[count++]=static_cast<short>(section);
        const signed char letter=static_cast<signed char>(section/100+64);
        const int number=section%100;
        if(letter>='A'&&letter<='T'&&number>=1&&number<ScenerySectionLODOffset)
        {
            section+=ScenerySectionLODOffset;
            k=0;
            while(k<count&&sections[k]!=static_cast<short>(section))++k;
            if(k==count&&count<maximum)sections[count++]=static_cast<short>(section);
        }
    }
    return count;
}

// PC 0072EAE0 | PS2 _$_21VisibleSectionManager
VisibleSectionManager::~VisibleSectionManager()
{
    // These nodes point into UserInfoStorageTable; PC resets the sentinel before
    // compiler-generated member destruction reaches the original list destructor.
    UnallocatedUserInfoList.HeadNode.Next=&UnallocatedUserInfoList.HeadNode;
    UnallocatedUserInfoList.HeadNode.Prev=&UnallocatedUserInfoList.HeadNode;
}

// Native009A3A70: non-owning overlay activation counter; provisional name.
extern int DisablePrecullerCounter;


void VisibleSectionManager::ActivateOverlay(VisibleSectionOverlay* overlay,VisibleSectionOverlay* undo)
{
    for (int entryIndex=0;entryIndex<overlay->NumEntries;++entryIndex)
    {
        const VisibleSectionOverlay::OverlayEntry& entry=overlay->EntryTable[entryIndex];
        DrivableScenerySection* section=FindDrivableSection(entry.DrivableSectionNumber);
        if (!section) continue;
        if (entry.AddRemove)
        {
            if (section->IsSectionVisible(entry.SectionNumber)) continue;
            section->AddVisibleSection(entry.SectionNumber);
        }
        else
        {
            if (!section->IsSectionVisible(entry.SectionNumber)) continue;
            section->RemoveVisibleSection(entry.SectionNumber);
        }
        section->SortVisibleSections();
        if (undo)
        {
            VisibleSectionOverlay::OverlayEntry& undoEntry=undo->EntryTable[undo->NumEntries++];
            undoEntry=entry;
            undoEntry.AddRemove=entry.AddRemove==0;
        }
    }
}


void VisibleSectionManager::UnactivateOverlay()
{
    if (pActiveOverlay)
    {
        --DisablePrecullerCounter;
        ActivateOverlay(pUndoOverlay,0);
        if (pUndoOverlay) ::operator delete(pUndoOverlay);
        pActiveOverlay=0;
    }
}


int PcIsSectionBandWY(int section)
{
    const unsigned char band=static_cast<unsigned char>(section/100+64);
    return band=='Y'||band=='W';
}


int PcIsSectionBandUX(int section)
{
    const unsigned char band=static_cast<unsigned char>(section/100+64);
    return band=='X'||band=='U';
}

// Native903164 is the original ScenerySectionLODOffset, written by
// Loader731FDE and shared by the section-band helpers; no second storage.


int PcIsSectionInSecondNumericBand(int section)
{
    const int remainder=section%100;
    const int width=ScenerySectionLODOffset;
    const int upper=static_cast<int>(static_cast<unsigned int>(width)*2u);
    if(remainder>=width && remainder<upper)return 1;
    return 0;
}


__declspec(noinline) VisibleSectionOverlay::VisibleSectionOverlay(const char* name)
{
    NumEntries = 0;
    std::memset(Name,0,sizeof(Name));
    bSafeStrCpy(Name,name,sizeof(Name));
}

// Whole PC00731D80..00731E6E. Own original procedure01780C4C. The resource
// overlay remains non-owning; only its dynamically allocated undo image is
// destroyed on a switch. Refresh follows the applied overlay.
void VisibleSectionManager::ActivateOverlay(const char* name)
{
    for (VisibleSectionOverlay* overlay=OverlayList.GetHead();overlay!=OverlayList.EndOfList();overlay=overlay->GetNext()) {
        if (bStrICmp(overlay->Name,name)!=0) continue;
        if (overlay!=pActiveOverlay) {
            if (pActiveOverlay) UnactivateOverlay();
            ++DisablePrecullerCounter;
            pActiveOverlay=overlay;
            pUndoOverlay=new("VisibleSectionOverlay",0) VisibleSectionOverlay("Undo");
            ActivateOverlay(overlay,pUndoOverlay);
            RefreshTrackStreamer();
        }
        return;
    }
}
