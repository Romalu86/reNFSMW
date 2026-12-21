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
struct StateTest { virtual bool Pass(const State*) const; };
struct PhaseChan;
class AttributeBlock;
class AttributeId;
struct FnAnimSuper {
    // Compiler base construction; derived native constructors only retain
    // their final vptr. No independent SDK source-body credit.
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
    virtual void UseFPS(bool) {}
    virtual void Eval(float,float,float*) {}
    virtual bool GetLength(float&) const { return false; }
    virtual bool FindMatchTime(const MatchPhaseInput&,float&) const { return false; }
    virtual bool EvalSQT(float,float*,const BoneMask*) { return false; }
    virtual bool EvalPhase(float,PhaseValue&) { return false; }
    virtual bool EvalVel2D(float,float*) { return false; }
    virtual bool EvalEvent(float,float,EventHandler**,void*) { return false; }
    virtual bool EvalWeights(float,float*) { return false; }
    virtual bool EvalState(float,State*) { return false; }
    virtual bool EvalPose(float,const PosePaletteBank*,float*) { return false; }
    virtual bool FindTime(const StateTest&,float,float&) { return false; }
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
// Original derived interface retained for the manager's typed return value.
class FnAnimMemoryMap : public FnAnim {
public:
    FnAnimMemoryMap();
    virtual ~FnAnimMemoryMap();
    virtual void SetAnimMemoryMap(AnimMemoryMap*);
    virtual AnimMemoryMap* GetAnimMemoryMap();
    virtual const AnimMemoryMap* GetAnimMemoryMap() const;
    virtual unsigned short GetTargetCheckSum() const;
protected:
    AnimMemoryMap* mpAnim;
};
}
