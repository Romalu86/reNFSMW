#include "../../Identifiers/AnimationValues.hpp"
#include "ICEReplay.hpp"
#include "ICEManager.hpp"
#include "../../camera/CameraAI.hpp"
#include "../../ecstasy/eMath.hpp"
#include "../../ecstasy/Ecstasy.hpp"
#include "../../frontend/Database/FEDatabase.hpp"
#include <memory>
#include <cmath>

extern bool bMirrorICEData;

float CameraAngleTangent(unsigned short angle)
{
    const float sine=bSin(angle);
    return sine/bCos(angle);
}

#pragma bss_seg(".bss$006")
int ICEReplay::nRecentlyUsedIndex;
#pragma bss_seg()
#pragma bss_seg(".bss$007")
ICETrack* ICEReplay::RecentlyUsedTracks[3];
#pragma bss_seg()

static float ReplayNosScore(ICEAnchor* p_car)
{
    float score=0.0f;
    if (p_car->IsNosEngaged()) score=p_car->GetNosPercentageLeft()*0.25f+0.5f;
    return score;
}

static float ReplayJumpScore(ICEAnchor* p_car)
{
    float score=0.0f;
    if (p_car->GetGeometryOrientation()->v2.z<0.0f) score=1.0f;
    return score*5.0f;
}

static float ReplaySpeedScore(ICEAnchor* p_car)
{
    float result=0.0f;
    const float speed=p_car->GetVelocityMagnitude();
    if (speed>10.0f)
    {
        result=speed/p_car->GetTopSpeed()*0.699999988079071f+0.30000001192092896f;
        if (!(result>0.0f)) result=0.0f;
        else if (1.0f<result) result=1.0f;
    }
    return result;
}

float ReplayCornerScore(ICEAnchor* p_car )
{
    return 0.0f;
}

static float ReplayBurnoutScore(ICEAnchor* p_car)
{
    const float speed=p_car->GetVelocityMagnitude();
    float clamped;
    if (speed>-10.0f) clamped=20.0f<speed ? 20.0f : speed;
    else clamped=-10.0f;
    if (clamped!=speed) return 0.0f;
    float result=p_car->GetForwardSlip()*0.10000000149011612f-1.0f;
    if (!(result>0.0f)) result=0.0f;
    else if (1.0f<result) result=1.0f;
    if (speed>-1.0f) clamped=1.0f<speed ? 1.0f : speed;
    else clamped=-1.0f;
    if (clamped==speed && p_car->GetRPM()>3000.0f)
        result+=10.99998950958252f;
    return result;
}

static float ReplayPowerSlideScore(ICEAnchor* p_car)
{
    float result=0.0f;
    if (p_car->GetVelocityMagnitude()>4.0f)
    {
        float slip=p_car->GetSlipAngle();
        if (slip<0.0f) slip=-slip;
        const float amount=(slip*360.0f-5.0f)*0.02500000037252903f;
        if (amount>0.0f)
        {
            result=amount+0.10000000149011612f;
            if (!(result>0.0f)) result=0.0f;
            else if (1.0f<result) result=1.0f;
        }
    }
    return result;
}

bool ReplayNosMirror(ICEAnchor* p_car)
{
    return false;
}

bool ReplayJumpMirror(ICEAnchor* p_car)
{
    return false;
}

bool ReplaySpeedMirror(ICEAnchor* p_car)
{
    return false;
}

bool ReplayCornerMirror(ICEAnchor* p_car)
{
    return false;
}

bool ReplayBurnoutMirror(ICEAnchor* p_car)
{
    return false;
}

bool ReplayPowerSlideMirror(ICEAnchor* p_car)
{
    return p_car->GetSlipAngle()<0.0f;
}

ICEReplayCategory ICE::ReplayCategoryTable[6]={
    ICEReplayCategory(const_cast<char*>("NOS"),const_cast<char*>("ReplaySpeed"),ReplayNosScore,ReplayNosMirror),
    ICEReplayCategory(const_cast<char*>("Jump"),const_cast<char*>("ReplaySpeed"),ReplayJumpScore,ReplayJumpMirror),
    ICEReplayCategory(const_cast<char*>("Speed"),const_cast<char*>("ReplaySpeed"),ReplaySpeedScore,ReplaySpeedMirror),
    ICEReplayCategory(const_cast<char*>("Corner"),const_cast<char*>("ReplayCorner"),ReplayCornerScore,ReplayCornerMirror),
    ICEReplayCategory(const_cast<char*>("Burnout"),const_cast<char*>("ReplayBurnout"),ReplayBurnoutScore,ReplayBurnoutMirror),
    ICEReplayCategory(const_cast<char*>("PowerSlide"),const_cast<char*>("ReplaySlide"),ReplayPowerSlideScore,ReplayPowerSlideMirror)
};

int ICE::GetReplayCategoryNumElements()
{
    return 6;
}

unsigned int ICE::GetReplayCategoryHash(int category)
{
    return ReplayCategoryTable[category].nCategoryHash;
}

char* ICE::GetReplayCategoryName(unsigned int category_hash)
{
    for (int i=0;i<6;++i) if (ReplayCategoryTable[i].nCategoryHash==category_hash) return ReplayCategoryTable[i].pCategoryName;
    return const_cast<char*>("Uknown");
}

ICEReplayCategory* ICE::GetReplayCategory(unsigned int category_hash)
{
    for (int i=0;i<6;++i) if (ReplayCategoryTable[i].nCategoryHash==category_hash) return &ReplayCategoryTable[i];
    return 0;
}

static Camera* GetCurrentCamera()
{
    eView* view=eGetView(EVIEW_PLAYER1,false);
    return view?view->GetCamera():0;
}

bool ICEReplay::CameraCutIsGood(ICEData* data,float param,ICEAnchor* p_car)
{
    Camera* camera=GetCurrentCamera();
    if(!camera) return false;
    const ICE::Matrix4& orientation=*p_car->GetGeometryOrientation();
    const ICE::Vector3& position=*p_car->GetGeometryPosition();
    bMatrix4 world;
    struct VectorCopy { static void copy(bVector4& to,const ICE::Vector4& from) {
        to.x=from.x;to.y=from.y;to.z=from.z;to.w=from.w;
    } };
    VectorCopy::copy(world.v0,orientation.v0);VectorCopy::copy(world.v1,orientation.v1);VectorCopy::copy(world.v2,orientation.v2);
    { const bVector4 row = {position.x,position.y,position.z,1.0f}; world.v3 = row; }
    bMatrix4 inverse;
    eInvertTransformationMatrix(&inverse,&world);
    bVector3 currentEye,currentLook,currentDirection,currentVelocity;
    eMulVector(&currentEye,&inverse,camera->GetPosition());
    eMulVector(&currentLook,&inverse,camera->GetTarget());
    { const bVector3 viewDirection(currentLook.x-currentEye.x, currentLook.y-currentEye.y, currentLook.z-currentEye.z, 0.0f);currentDirection=viewDirection; }
    PcNormalizeVector3(&currentDirection,&currentDirection);
    eMulVector(&currentVelocity,&inverse,camera->GetVelocityPosition());
    PcNormalizeVector3(&currentVelocity,&currentVelocity);
    ICE::Vector3 eye,look,nextEye;
    data->GetEye(0,&eye);
    data->GetLook(0,&look);
    bVector3 direction(look.x-eye.x, look.y-eye.y, look.z-eye.z, 0.0f);
    PcNormalizeVector3(&direction,&direction);
    data->GetEye(1,&nextEye);
    bVector3 pathDirection(nextEye.x-eye.x, nextEye.y-eye.y, nextEye.z-eye.z, 0.0f);
    PcNormalizeVector3(&pathDirection,&pathDirection);
    bVector3 newEye(eye.x, eye.y, eye.z, 0.0f),worldEye;
    eMulVector(&worldEye,&world,&newEye);
    const float vertical=static_cast<float>(currentDirection.y)*direction.y;
    if(!(vertical>=0.0f)) return false;
    const float alignment=(static_cast<float>(currentDirection.x)*direction.x+
        static_cast<float>(currentDirection.z)*direction.z)+vertical;
    const float pathAlignment=(pathDirection.z*currentVelocity.z+pathDirection.y*currentVelocity.y)+
        pathDirection.x*currentVelocity.x;
    if(!(alignment>-0.5f)) return false;
    if(alignment<0.8659999966621399f) return alignment<=0.0f || pathAlignment>0.0f;
    const unsigned short halfFov=static_cast<unsigned short>(camera->GetFieldOfView()>>1);
    const float oldTangent=CameraAngleTangent(halfFov);
    const float oldDistanceSquared=(currentEye.z*currentEye.z+currentEye.y*currentEye.y)+currentEye.x*currentEye.x;
    const unsigned short lensAngle=static_cast<unsigned short>(bATan(data->fLens[0],15.960000991821289f)&CAMERA_LENS_ANGLE_MASK);
    const float tangent=CameraAngleTangent(lensAngle);
    const float oldScale=static_cast<float>(1.0f/(std::sqrt(static_cast<float>(oldDistanceSquared))*oldTangent));
    const float newScale=static_cast<float>(1.0f/(std::sqrt(
        (static_cast<float>(newEye.z)*newEye.z+static_cast<float>(newEye.y)*newEye.y)+
        static_cast<float>(newEye.x)*newEye.x)*tangent));
    const float larger=oldScale>newScale?oldScale:newScale;
    return std::fabs(static_cast<float>(newScale)-oldScale)/larger>0.5f && pathAlignment>0.0f;
}

ICETrack* ICEReplay::ChooseGoodCamera(ICEAnchor* p_car,ICEGroup* p_replay_cameras,int num_replay_cameras)
{
    if(!p_car) return 0;
    struct Scores {
        float* data;
        explicit Scores(int n):data(new float[n]) {}
        ~Scores() { delete[] data; }
        float& operator[](int i) { return data[i]; }
    private:
        Scores(const Scores& scores);
        Scores& operator=(const Scores& other);
    } scores(num_replay_cameras);
    float total=0.0f;
    for(int group=0;group<num_replay_cameras;++group) {
        ICEReplayCategory* category=ICE::GetReplayCategory(p_replay_cameras[group].GetHandle());
        float score=category->GetScore(p_car);
        if(Tweak_ForceICEReplay) score+=0.1f;
        if(score>=0.1f) { scores[group]=score;total+=score; }
        else scores[group]=0.0f;
    }
    if(!(total>0.0f)) return 0;
    int capacity=0;
    for(int group=0;group<num_replay_cameras;++group)
        if(scores[group]>0.0f) capacity+=p_replay_cameras[group].GetNumTracks();
    if(capacity<=0) return 0;
    struct Candidate { ICETrack* track;float weight;bool mirror; };
    struct Candidates {
        Candidate* data;
        explicit Candidates(int n):data(new Candidate[n]) {}
        ~Candidates() { delete[] data; }
        Candidate& operator[](int i) { return data[i]; }
    private:
        Candidates(const Candidates& candidates);
        Candidates& operator=(const Candidates& other);
    } candidates(capacity);
    int count=0;
    for(int group=0;group<num_replay_cameras;++group) {
        const float score=scores[group];
        if(!(score>0.0f)) continue;
        const int start=count;
        for(int trackIndex=0;trackIndex<p_replay_cameras[group].GetNumTracks();++trackIndex) {
            ICETrack* track=p_replay_cameras[group].GetTrack(trackIndex);
            if(track->GetNumKeys()<1) continue;
            ICEData* first=track->GetKey(0);
            if(!first || !first->nType) continue;
            ICEReplayCategory* category=ICE::GetReplayCategory(p_replay_cameras[group].GetHandle());
            bMirrorICEData=category->GetMirror(p_car);
            if(score>=10.0f || (CameraCutIsGood(first,0.0f,p_car) && !WasRecentlyUsed(track)))
                { const Candidate pick={track,score,bMirrorICEData};candidates[count++]=pick; }
            bMirrorICEData=false;
        }
        const int added=count-start;
        if(added>0) {
            const float inverse=1.0f/static_cast<float>(added);
            for(int i=start;i<count;++i) candidates[i].weight*=inverse;
        }
    }
    if(count<=0) return 0;
    long double choice=bRandom(total);
    int selected=0;
    for(int i=0;i<count;++i) {
        if(choice<candidates[i].weight) { selected=i;break; }
        choice-=candidates[i].weight;
    }
    if(!candidates[selected].track) selected=0;
    bMirrorICEData=candidates[selected].mirror;
    return candidates[selected].track;
}
