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
    AnimTypeId(unsigned short);
    AnimTypeId(Type);
    AnimTypeId(unsigned char,unsigned char);
    // PC0048D4D0 and0048E4B7: copy/full-word type, no low-byte mask.
    AnimTypeId(const AnimTypeId& other) : mId(other.mId) {}
    // User-provided empty destructor retains the original nontrivial return ABI.
    ~AnimTypeId() {}
    Type GetType() const { return static_cast<Type>(mId); }
    AnimTypeId& operator=(const AnimTypeId&);
    AnimTypeId& operator=(const Type&);
    bool operator==(const AnimTypeId&) const;
    bool operator!=(const AnimTypeId&) const;
    bool operator==(const Type&) const;
    bool operator!=(const Type&) const;
    bool operator==(unsigned int) const;
    bool operator!=(unsigned int) const;
private:
    unsigned short mId;
};
}
