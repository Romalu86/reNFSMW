#pragma once
namespace EAGL4Anim {
class AnimTypeId {
public:
    enum Type { ANIM_INVALID=-1, ANIM_RAWPOSE=0, ANIM_RAWEVENT, ANIM_RAWLINEAR,
        ANIM_CYCLE, ANIM_EVENTBLENDER, ANIM_GRAFT, ANIM_POSEBLENDER, ANIM_POSEMIRROR,
        ANIM_RUNBLENDER, ANIM_TURNBLENDER, ANIM_DELTALERP, ANIM_DELTAQUAT,
        ANIM_KEYLERP, ANIM_KEYQUAT, ANIM_PHASE, ANIM_COMPOUND, ANIM_RAWSTATE,
        ANIM_DELTAQ, ANIM_DELTAQFAST, ANIM_DELTASINGLEQ, ANIM_DELTAF3, ANIM_DELTAF1,
        ANIM_STATELESSQ, ANIM_STATELESSF3, ANIM_CSISEVENT, ANIM_POSEANIM, ANIM_MAX };
    AnimTypeId();
    AnimTypeId(unsigned short typeId);
    AnimTypeId(Type type);
    AnimTypeId(unsigned char typeGroup,unsigned char typeIndex);

    AnimTypeId(const AnimTypeId& other) : mId(other.mId) {}

    ~AnimTypeId() {}
    Type GetType() const { return static_cast<Type>(mId); }
    AnimTypeId& operator=(const AnimTypeId& other);
    AnimTypeId& operator=(const Type& other);
    bool operator==(const AnimTypeId& other) const;
    bool operator!=(const AnimTypeId& other) const;
    bool operator==(const Type& other) const;
    bool operator!=(const Type& other) const;
    bool operator==(unsigned int other) const;
    bool operator!=(unsigned int other) const;
private:
    unsigned short mId;
};
}
