#pragma once
namespace AnimationRuntime { struct Bindings; }
#include "AnimTypeId.h"
#include "Attribute.h"
namespace EAGL4Anim {
class AnimMemoryMap;
class AnimStat;
class BoneMask;
struct MatchPhaseInput;
struct PhaseValue;
class EventHandler;
struct State {};
class PosePaletteBank;
struct StateTest { virtual bool Pass(const State* state) const; };
struct PhaseChan;
class AttributeBlock;
class AttributeId;
struct FnAnimSuper {

    FnAnimSuper() {}
    virtual ~FnAnimSuper() {}
};
class FnAnim : private FnAnimSuper {
    friend struct AnimationRuntime::Bindings;
public:
    FnAnim() : mStat(0) {}
    virtual ~FnAnim() {}
    AnimTypeId::Type GetType() const { return mType; }
    static bool IsReverseDeltaSumEnabled() { return gReverseDeltaSumEnabled; }
    virtual unsigned short GetTargetCheckSum() const { return 0; }
    virtual void UseFPS(bool u) {}
    virtual void Eval(float previousTime,float currentTime,float* dofs) {}
    virtual bool GetLength(float& timeLength) const { return false; }
    virtual bool FindMatchTime(const MatchPhaseInput& input,float& timeValue) const { return false; }
    virtual bool EvalSQT(float currentTime,float* sqt,const BoneMask* boneMask) { return false; }
    virtual bool EvalPhase(float currentTime,PhaseValue& phase) { return false; }
    virtual bool EvalVel2D(float currentTime,float* velocity) { return false; }
    virtual bool EvalEvent(float previousTime,float currentTime,EventHandler** eventHandlers,void* extraData) { return false; }
    virtual bool EvalWeights(float currentTime,float* weights) { return false; }
    virtual bool EvalState(float currentTime,State* s) { return false; }
    virtual bool EvalPose(float currentTime,const PosePaletteBank* paletteBank,float* sqt) { return false; }
    virtual bool FindTime(const StateTest& test,float startTime,float& resultTime) { return false; }
    virtual const PhaseChan* GetPhaseChan() { return 0; }
    virtual const AttributeBlock* GetAttributes() const;
    bool GetAttribute(AttributeId id,unsigned char& result) const
    {
        const AttributeBlock* attribBlock=GetAttributes();
        if(attribBlock) return attribBlock->GetAttribute(id,result);
        return false;
    }
    AnimStat* mStat;
protected:
    static bool gReverseDeltaSumEnabled;
    AnimTypeId::Type mType;
};

class FnAnimMemoryMap : public FnAnim {
public:
    FnAnimMemoryMap();
    virtual ~FnAnimMemoryMap();
    virtual void SetAnimMemoryMap(AnimMemoryMap* anim);
    virtual AnimMemoryMap* GetAnimMemoryMap();
    virtual const AnimMemoryMap* GetAnimMemoryMap() const;
    virtual unsigned short GetTargetCheckSum() const;
protected:
    AnimMemoryMap* mpAnim;
};
}
