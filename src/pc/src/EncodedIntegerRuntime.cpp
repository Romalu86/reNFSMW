#include "EncodedIntegerRuntime.h"
#include "../../indep/libs/support/utility/UStandard.h"
#include <cstdint>
#include <new>

unsigned int EncodeInteger(const EncodedIntegerParameters* parameters,
                           unsigned int value)
{
    const unsigned int mask = parameters->mask;
    const unsigned int lowerMultiplier = parameters->lowerMultiplier;
    const unsigned int lowerOffset = parameters->lowerOffset;
    const unsigned int lowerSecondMultiplier = parameters->lowerSecondMultiplier;
    const unsigned int lowerSecondOffset = parameters->lowerSecondOffset;
    const unsigned int upperOffset = parameters->upperOffset;
    const unsigned int upperMultiplier = parameters->upperMultiplier;
    const unsigned int upperSecondOffset = parameters->upperSecondOffset;
    const unsigned int upperSecondMultiplier = parameters->upperSecondMultiplier;
    const unsigned int lower = value & ~mask;
    const unsigned int mixed = value ^ ((lower ^
        ((lower + lowerOffset) * lowerMultiplier) ^
        ((lower + lowerSecondOffset) * lowerSecondMultiplier)) & mask);
    const unsigned int upper = mixed & mask;
    return mixed ^ ((upper ^ ((upper + upperOffset) * upperMultiplier) ^
        ((upper + upperSecondOffset) * upperSecondMultiplier)) & ~mask);
}

unsigned int DecodeInteger(const EncodedIntegerParameters* parameters,
                           unsigned int value)
{
    const unsigned int mask = parameters->mask;
    const unsigned int lowerMultiplier = parameters->lowerMultiplier;
    const unsigned int lowerOffset = parameters->lowerOffset;
    const unsigned int lowerSecondMultiplier = parameters->lowerSecondMultiplier;
    const unsigned int lowerSecondOffset = parameters->lowerSecondOffset;
    const unsigned int upperOffset = parameters->upperOffset;
    const unsigned int upperMultiplier = parameters->upperMultiplier;
    const unsigned int upperSecondOffset = parameters->upperSecondOffset;
    const unsigned int upperSecondMultiplier = parameters->upperSecondMultiplier;
    const unsigned int upper = value & mask;
    const unsigned int mixed = value ^ ((upper ^
        ((upper + upperOffset) * upperMultiplier) ^
        ((upper + upperSecondOffset) * upperSecondMultiplier)) & ~mask);
    const unsigned int lower = mixed & ~mask;
    return mixed ^ ((lower ^ ((lower + lowerOffset) * lowerMultiplier) ^
        ((lower + lowerSecondOffset) * lowerSecondMultiplier)) & mask);
}

namespace
{
typedef std::pair<const unsigned int, EncodedIntegerMutation*> MutationEntry;
typedef UTL::Std::NativeTree<unsigned int, MutationEntry,
    UTL::Std::PairTreeKey<unsigned int, EncodedIntegerMutation*>,
    std::less<unsigned int>, UTL::Std::StlAllocator<MutationEntry> > MutationMap;
typedef std::pair<const unsigned int, unsigned int> IdentifierEntry;
typedef UTL::Std::NativeTree<unsigned int, IdentifierEntry,
    UTL::Std::PairTreeKey<unsigned int, unsigned int>,
    std::less<unsigned int>, UTL::Std::StlAllocator<IdentifierEntry> > IdentifierMap;
typedef UTL::Std::NativeSet<unsigned int> CompletedSet;

MutationMap& GetIntegerMutations()
{
    static MutationMap mutations;
    return mutations;
}

IdentifierMap& GetIntegerSuppressionIdentifiers()
{
    static IdentifierMap identifiers;
    return identifiers;
}

IdentifierMap& GetIntegerResetIdentifiers()
{
    static IdentifierMap identifiers;
    return identifiers;
}

CompletedSet& GetCompletedIntegerMutations()
{
    static CompletedSet completed;
    return completed;
}

struct RegisterIntegerMutation
{
    void operator()(EncodedIntegerRegistration* registration);
};

struct FinishIntegerMutation
{
    void operator()(unsigned int identifier);
};

struct ApplyIntegerMutation
{
    void operator()(unsigned int identifier);
};

struct SuppressIntegerMutation
{
    void operator()(unsigned int identifier);
};

struct ResetIntegerMutation
{
    void operator()(unsigned int identifier);
};

void RegisterIntegerMutation::operator()(EncodedIntegerRegistration* registration)
{
    EncodedIntegerMutation* definition = registration->definition;
    CompletedSet::iterator completed = GetCompletedIntegerMutations().find(
        definition->identifier);
    if (completed == GetCompletedIntegerMutations().end())
    {
        unsigned int** allocation = registration->allocation;
        *allocation = new unsigned int[definition->allocationCount];
        (*allocation)[definition->elementIndex] = definition->initialValue;
        definition->destination = *allocation + definition->elementIndex;
        GetIntegerMutations().insert(MutationEntry(definition->identifier,
                                                   definition));
        GetIntegerResetIdentifiers().insert(IdentifierEntry(
            definition->resetIdentifier, definition->identifier));
        GetIntegerSuppressionIdentifiers().insert(IdentifierEntry(
            definition->suppressIdentifier, definition->identifier));
    }
}

void FinishIntegerMutation::operator()(unsigned int identifier)
{
    GetCompletedIntegerMutations().insert(identifier);
}

void ApplyIntegerMutation::operator()(unsigned int identifier)
{
    CompletedSet::iterator completed = GetCompletedIntegerMutations().find(identifier);
    if (completed != GetCompletedIntegerMutations().end())
        return;
    MutationMap::iterator found = GetIntegerMutations().find(identifier);
    if (found == GetIntegerMutations().end())
        return;
    MutationEntry entry = *found;
    EncodedIntegerMutation* definition = entry.second;
    if (!definition->applied)
    {
        switch (definition->updateMode)
        {
        case 0:
            *definition->destination = definition->updateValue;
            break;
        case 1:
            *definition->destination += definition->updateValue;
            break;
        case 2:
            *definition->destination -= definition->updateValue;
            break;
        }
        definition->applied = 1;
    }
    else
    {
        FinishIntegerMutation()(identifier);
    }
}

void SuppressIntegerMutation::operator()(unsigned int identifier)
{
    IdentifierMap::iterator suppression = GetIntegerSuppressionIdentifiers().find(identifier);
    if (suppression == GetIntegerSuppressionIdentifiers().end())
        return;
    const unsigned int mutationIdentifier = suppression->second;
    MutationMap::iterator found = GetIntegerMutations().find(mutationIdentifier);
    if (found == GetIntegerMutations().end())
        return;
    MutationEntry entry = *found;
    entry.second->applied = 1;
}

void ResetIntegerMutation::operator()(unsigned int identifier)
{
    IdentifierMap::iterator reset = GetIntegerResetIdentifiers().find(identifier);
    if (reset == GetIntegerResetIdentifiers().end())
        return;
    const unsigned int mutationIdentifier = reset->second;
    MutationMap::iterator found = GetIntegerMutations().find(mutationIdentifier);
    if (found == GetIntegerMutations().end())
        return;
    MutationEntry entry = *found;
    entry.second->applied = 0;
}
}

unsigned int CompleteEncodedOperation(unsigned int valueType ,
                                     unsigned int operation,
                                     unsigned int left, unsigned int right,
                                     unsigned int result)
{
    if (operation == 22)
    {
        switch (left)
        {
        case 2:
            RegisterIntegerMutation()(reinterpret_cast<EncodedIntegerRegistration*>(
                static_cast<std::uintptr_t>(right)));
            break;
        case 3:
            FinishIntegerMutation()(right);
            break;
        case 4:
            ApplyIntegerMutation()(right);
            break;
        case 5:
            SuppressIntegerMutation()(right);
            break;
        case 6:
            ResetIntegerMutation()(right);
            break;
        }
    }
    return result;
}
