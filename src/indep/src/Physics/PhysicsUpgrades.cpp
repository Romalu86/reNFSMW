#include "../Identifiers/Vehicles.hpp"
#define MW_INLINE_REFSPEC 1
#include "../physics/PhysicsUpgrades.hpp"
#include "../physics/PhysicsInfo.hpp"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../generated/attribsys/classes/presetride.h"
#include "../generated/attribsys/classes/junkman.h"
#include "../misc/mwattribusertypes.h"
#include "../../bware/inc/bMath.hpp"
#include "../../libs/support/utility/UMath.h"

void bBreak();

struct tPartMap
{
    Physics::Upgrades::Type type;
    const char* name;
    unsigned int key, countkey, currentkey, junkkey, presetkey;
};
tPartMap put_maps[8] = {
    { Physics::Upgrades::PUT_TIRES, "tires", PART_UPGRADE_KEY_TIRES, PART_UPGRADE_KEY_TIRES_UPGRADES, PART_UPGRADE_KEY_TIRES_CURRENT, PART_UPGRADE_KEY_TIRES_PACKAGE, PART_UPGRADE_KEY_TIRES },
    { Physics::Upgrades::PUT_BRAKES, "brakes", PART_UPGRADE_KEY_BRAKES, PART_UPGRADE_KEY_BRAKES_UPGRADES, PART_UPGRADE_KEY_BRAKES_CURRENT, PART_UPGRADE_KEY_BRAKES_PACKAGE, PART_UPGRADE_KEY_BRAKES },
    { Physics::Upgrades::PUT_CHASSIS, "chassis", PART_UPGRADE_KEY_CHASSIS, PART_UPGRADE_KEY_CHASSIS_UPGRADES, PART_UPGRADE_KEY_CHASSIS_CURRENT, PART_UPGRADE_KEY_CHASSIS_PACKAGE, PART_UPGRADE_KEY_CHASSIS },
    { Physics::Upgrades::PUT_TRANSMISSION, "transmission", PART_UPGRADE_KEY_TRANSMISSION, PART_UPGRADE_KEY_TRANSMISSION_UPGRADES, PART_UPGRADE_KEY_TRANSMISSION_CURRENT, PART_UPGRADE_KEY_TRANSMISSION_PACKAGE, PART_UPGRADE_KEY_TRANSMISSION },
    { Physics::Upgrades::PUT_ENGINE, "engine", PART_UPGRADE_KEY_ENGINE, PART_UPGRADE_KEY_ENGINE_UPGRADES, PART_UPGRADE_KEY_ENGINE_CURRENT, PART_UPGRADE_KEY_ENGINE_PACKAGE, PART_UPGRADE_KEY_ENGINE },
    { Physics::Upgrades::PUT_INDUCTION, "induction", PART_UPGRADE_KEY_INDUCTION, PART_UPGRADE_KEY_INDUCTION_UPGRADES, PART_UPGRADE_KEY_INDUCTION_CURRENT, PART_UPGRADE_KEY_INDUCTION_PACKAGE, PART_UPGRADE_KEY_INDUCTION },
    { Physics::Upgrades::PUT_NOS, "nos", PART_UPGRADE_KEY_NOS, PART_UPGRADE_KEY_NOS_UPGRADES, PART_UPGRADE_KEY_NOS_CURRENT, PART_UPGRADE_KEY_NOS_PACKAGE, PART_UPGRADE_KEY_NOS },
    { Physics::Upgrades::PUT_MAX, 0, PART_UPGRADE_KEY_NO_UPGRADE, PART_UPGRADE_KEY_NO_UPGRADE, PART_UPGRADE_KEY_NO_UPGRADE, PART_UPGRADE_KEY_NO_UPGRADE, PART_UPGRADE_KEY_NO_UPGRADE }
};

static void DownGradeInternal(Attrib::Gen::pvehicle& vehicle, Physics::Upgrades::Type type);
static bool UpgradeInternal(Attrib::Gen::pvehicle& vehicle, Physics::Upgrades::Type type, int level, float weight);

tPartMap* FindPartMap(Physics::Upgrades::Type type)
{
    for (tPartMap* map = put_maps; map->key; ++map)
        if (map->type == type) return map;
    return 0;
}

static void DownGradeInternal(Attrib::Gen::pvehicle& vehicle, Physics::Upgrades::Type type)
{
    if (!(vehicle.mFlags & 1u))
        return;
    tPartMap* t = FindPartMap(type);
    if (!t)
        return;
    vehicle.Remove(t->key);
    vehicle.Remove(t->currentkey);
    const unsigned int mask = 1u << type;
    int junkman_current = vehicle.junkman_current();
    if (static_cast<unsigned int>(junkman_current) & mask)
    {
        vehicle.Remove(PART_UPGRADE_KEY_JUNKMAN_CURRENT);
        junkman_current &= static_cast<int>(~mask);
        vehicle.Set(PART_UPGRADE_KEY_JUNKMAN_CURRENT, &junkman_current, 1);
    }
}

template<class T>
void BlendParts(const Attrib::Attribute& start_attribute, const Attrib::Attribute& end_attribute,
                unsigned int index, float weight, Attrib::Attribute& new_attrib)
{
    T start_data = 0;
    T end_data = 0;
    start_attribute.Get(index, start_data);
    end_attribute.Get(index, end_data);
    const T new_data = static_cast<T>((1.0f - weight) * start_data +
                                     end_data * weight);
    new_attrib.Set(index, new_data);
}

template<>
void BlendParts<AxlePair>(const Attrib::Attribute& start_attribute, const Attrib::Attribute& end_attribute,
                          unsigned int index, float weight, Attrib::Attribute& new_attrib)
{
    AxlePair start_data = {0.0f, 0.0f};
    AxlePair end_data = {0.0f, 0.0f};
    start_attribute.Get(index, start_data);
    end_attribute.Get(index, end_data);
    AxlePair new_data;
    new_data.Front = (1.0f - weight) * start_data.Front + end_data.Front * weight;
    new_data.Rear = (1.0f - weight) * start_data.Rear + end_data.Rear * weight;
    new_attrib.Set(index, new_data);
}

template<class T>
void ScalePart(Attrib::Attribute& attrib, unsigned int index, float scale)
{
    T start_data = 0;
    attrib.Get(index, start_data);
    const T new_data = static_cast<T>(static_cast<long double>(start_data) * scale);
    attrib.Set(index, new_data);
}

template<>
void ScalePart<AxlePair>(Attrib::Attribute& attrib, unsigned int index, float scale)
{
    AxlePair start_data = {0.0f, 0.0f};
    attrib.Get(index, start_data);
    AxlePair new_data;
    new_data.Front = static_cast<float>(static_cast<long double>(start_data.Front) * scale);
    new_data.Rear = static_cast<float>(static_cast<long double>(start_data.Rear) * scale);
    attrib.Set(index, new_data);
}

class PUJunkNode : public Attrib::Instance
{
public:
    PUJunkNode(const Attrib::RefSpec& collection, const Attrib::Gen::junkman& junkman,
               unsigned int junkkey);
};

class PUPartNode : public Attrib::Instance
{
public:
    PUPartNode(const Attrib::RefSpec& collection0, const Attrib::RefSpec& collection1,
               float weight);
};

PUJunkNode::PUJunkNode(const Attrib::RefSpec& collection, const Attrib::Gen::junkman& junkman,
                       unsigned int junkkey)
    : Attrib::Instance(collection, 0, 0)
{
    Attrib::Attribute junk_attribute;
    if (junkman.Lookup(junkkey, junk_attribute))
    {
        Modify(GenerateUniqueKey("junk_upgrade", false), 0);
        const unsigned int junk_count = junk_attribute.GetLength();
        for (unsigned int junk_index = 0; junk_index < junk_count; ++junk_index)
        {
            JunkmanMod modifire;
            if (junk_attribute.Get(junk_index, modifire))
            {
                Attrib::Attribute start_attribute = Get(modifire.DefinitionKey);
                const unsigned int count = start_attribute.GetLength();
                if (count > 0u)
                {
                    Add(modifire.DefinitionKey, count);
                    Attrib::Attribute attribute = Get(modifire.DefinitionKey);
                    const unsigned int type = attribute.GetType();
                    for (unsigned int index = 0; index < count; ++index)
                    {
                        switch (type)
                        {
                        case UPGRADE_ATTRIBUTE_TYPE_FLOAT_VALUE: ScalePart<float>(attribute, index, modifire.Scale); break;
                        case UPGRADE_ATTRIBUTE_TYPE_AXLE_PAIR: ScalePart<AxlePair>(attribute, index, modifire.Scale); break;
                        case UPGRADE_ATTRIBUTE_TYPE_INTEGER_VALUE: ScalePart<int>(attribute, index, modifire.Scale); break;
                        default: bBreak(); break;
                        }
                    }
                }
            }
        }
    }
}

PUPartNode::PUPartNode(const Attrib::RefSpec& collection0, const Attrib::RefSpec& collection1,
                       float weight)
    : Attrib::Instance(collection0, 0, 0)
{
    if (weight >= 1.0f)
    {
        ChangeWithDefault(collection1);
        return;
    }
    if (weight > 0.0f)
    {
        ChangeWithDefault(collection0);
        Modify(GenerateUniqueKey("part_upgrade", false), 0);
        Attrib::Instance end_instance(collection1, 0, 0);
        Attrib::Instance start_instance(collection0, 0, 0);
        Attrib::AttributeIterator iter = end_instance.Iterator();
        if (iter.Valid())
            do
            {
                const unsigned int key = iter.GetKey();
                Attrib::Attribute end_attribute = end_instance.Get(key);
                Attrib::Attribute start_attribute = start_instance.Get(key);
                unsigned int count = start_attribute.GetLength();
                const unsigned int end_count = end_attribute.GetLength();
                if (end_count > count)
                    count = end_count;
                const unsigned int start_type = start_attribute.GetType();
                if (end_attribute.GetType() == start_type && count > 0)
                {
                    Add(key, count);
                    Attrib::Attribute new_attrib = Get(key);
                    const unsigned int type = start_attribute.GetType();
                    for (unsigned int index = 0; index < count; ++index)
                    {
                        switch (type)
                        {
                        case UPGRADE_ATTRIBUTE_TYPE_FLOAT_VALUE: BlendParts<float>(start_attribute, end_attribute, index, weight, new_attrib); break;
                        case UPGRADE_ATTRIBUTE_TYPE_AXLE_PAIR: BlendParts<AxlePair>(start_attribute, end_attribute, index, weight, new_attrib); break;
                        case UPGRADE_ATTRIBUTE_TYPE_INTEGER_VALUE: BlendParts<int>(start_attribute, end_attribute, index, weight, new_attrib); break;
                        default: bBreak(); break;
                        }
                    }
                }
            } while (iter.Advance());
    }
}

static bool UpgradeInternal(Attrib::Gen::pvehicle& vehicle, Physics::Upgrades::Type type,
                             int level, float weight)
{
    Attrib::Gen::pvehicle newvehicle(vehicle);
    if (weight <= 0.0f)
    {
        Physics::Upgrades::RemovePart(vehicle, type);
        return true;
    }
    if (Physics::Upgrades::GetMaxLevel(newvehicle, type) <= 0 || weight > 1.0f)
        return false;
    tPartMap* p = FindPartMap(type);
    if (!p)
        return false;
    const unsigned int part_key = p->key;
    if (!part_key)
        return false;
    const bool had_junkman = Physics::Upgrades::GetJunkman(vehicle, type);
    DownGradeInternal(newvehicle, type);
    Attrib::Attribute part_attribute;
    if (!newvehicle.Lookup(part_key, part_attribute))
        return false;
    if (part_attribute.GetType() != UPGRADE_ATTRIBUTE_TYPE_REFERENCE_SPEC)
        return false;
    if (part_attribute.GetLength() < 2)
        return false;
    unsigned int base_index = 0;
    unsigned int top_index = 1;
    if (part_attribute.GetLength() == 3)
    {
        base_index = 1;
        top_index = 2;
    }
    Attrib::RefSpec basepart(part_attribute.Get<Attrib::RefSpec>(base_index));
    Attrib::RefSpec endpart(part_attribute.Get<Attrib::RefSpec>(top_index));
    if (!basepart.GetClassKey() || !endpart.GetClassKey() ||
        !basepart.mCollectionKey || !endpart.mCollectionKey)
        return false;
    PUPartNode node(basepart, endpart, weight);
    if (!node.mCollection)
        return false;
    Attrib::RefSpec newref;
    newref.SetCollection(node.GetConstCollection());
    if (!(newref == basepart))
    {
        if (!(newvehicle.mFlags & 1u))
            newvehicle.Modify(newvehicle.GenerateUniqueKey(newvehicle.CollectionName(), false), 0);
        if (!newvehicle.Set(part_key, &newref, 1))
            return false;
        if (!newvehicle.Set(p->currentkey, &level, 1))
            return false;
        if (had_junkman)
        {
            if (!Physics::Upgrades::SetJunkman(newvehicle, type))
                return false;
        }
        vehicle = static_cast<const Attrib::Instance&>(newvehicle);
    }
    return true;
}

bool Physics::Upgrades::SetJunkman(Attrib::Gen::pvehicle& vehicle, Type type)
{
    Attrib::Gen::pvehicle newvehicle(vehicle);
    const unsigned int mask = 1u << type;
    if (static_cast<unsigned int>(vehicle.junkman_current()) & mask)
        return true;
    if (!CanInstallJunkman(vehicle, type))
        return false;
    tPartMap* p = FindPartMap(type);
    if (!p)
        return false;
    const unsigned int part_key = p->key;
    const unsigned int junk_key = p->junkkey;
    if (!part_key || !junk_key)
        return false;
    int junkman_current = vehicle.junkman_current();
    if (newvehicle.IsDynamic())
        newvehicle.Remove(PART_UPGRADE_KEY_JUNKMAN_CURRENT);
    Attrib::Attribute part_attribute;
    if (!newvehicle.Lookup(part_key, part_attribute) || part_attribute.GetType() != UPGRADE_ATTRIBUTE_TYPE_REFERENCE_SPEC)
        return false;
    Attrib::RefSpec basepart(part_attribute.Get<Attrib::RefSpec>(0));
    Attrib::Gen::junkman junkman(newvehicle.junkman(), 0, 0);
    PUJunkNode node(basepart, junkman, junk_key);
    if (!node.IsValid())
        return false;
    Attrib::RefSpec newref;
    newref.SetCollection(node.GetConstCollection());
    if (newref != basepart)
    {
        if (!newvehicle.IsDynamic())
            newvehicle.Modify(newvehicle.GenerateUniqueKey(newvehicle.CollectionName(), false), 0);
        else
            newvehicle.Remove(part_key);
        if (!newvehicle.Set(part_key, &newref, 1))
            return false;
    }
    junkman_current |= static_cast<int>(mask);
    if (!newvehicle.Set(PART_UPGRADE_KEY_JUNKMAN_CURRENT, &junkman_current, 1))
        return false;
    vehicle = static_cast<const Attrib::Instance&>(newvehicle);
    return true;
}

bool Physics::Upgrades::MatchPerformance(Attrib::Gen::pvehicle& vehicle,
                                        const Physics::Info::Performance& matched_performance)
{
    Attrib::Gen::pvehicle newvehicle(vehicle);
    if (newvehicle.IsDynamic())
        newvehicle.Unmodify();
    Physics::Info::Performance stock_performance;
    Physics::Info::Performance upgraded_performance;
    if (!Physics::Info::GetStockPerformance(newvehicle, stock_performance) ||
        !Physics::Info::GetMaximumPerformance(newvehicle, upgraded_performance))
        return false;
    Physics::Info::Performance match_line;
    match_line.Acceleration = PcClampedRangeFraction(matched_performance.Acceleration,
                                                    stock_performance.Acceleration,
                                                    upgraded_performance.Acceleration);
    match_line.TopSpeed = PcClampedRangeFraction(matched_performance.TopSpeed,
                                                stock_performance.TopSpeed,
                                                upgraded_performance.TopSpeed);
    match_line.Handling = PcClampedRangeFraction(matched_performance.Handling,
                                                stock_performance.Handling,
                                                upgraded_performance.Handling);
    for (int i = 0; i < PUT_MAX; ++i)
    {
        long double unroundedWeight;
        switch (static_cast<Type>(i))
        {
        case PUT_TIRES:
        case PUT_CHASSIS:
            unroundedWeight = (static_cast<long double>(match_line.Handling) + match_line.TopSpeed) * 0.5L;
            break;
        case PUT_BRAKES:
            unroundedWeight = match_line.Handling;
            break;
        case PUT_TRANSMISSION:
        case PUT_ENGINE:
            unroundedWeight = (static_cast<long double>(match_line.TopSpeed) + match_line.Acceleration) * 0.5L;
            break;
        case PUT_INDUCTION:
        case PUT_NOS:
            unroundedWeight = match_line.Acceleration;
            break;
        default:
            unroundedWeight = ((static_cast<long double>(match_line.Handling) + match_line.TopSpeed) +
                               match_line.Acceleration) * 0.3333333432674408f;
            break;
        }
        if (!(unroundedWeight < 1.0L))
            unroundedWeight = 1.0L;
        const float weight = static_cast<float>(unroundedWeight);
        if (unroundedWeight < 0.0L || !(weight > 0.0f))
            continue;
        const int max_level = GetMaxLevel(vehicle, static_cast<Type>(i));
        if (max_level > 0)
        {
            const float scaled_level = static_cast<float>(static_cast<long double>(max_level) * weight);
            const int level = static_cast<int>(UMath::Ceil(scaled_level));
            if (!UpgradeInternal(newvehicle, static_cast<Type>(i), level, weight))
                return false;
        }
    }
    vehicle = static_cast<const Attrib::Instance&>(newvehicle);
    return true;
}

const char* Physics::Upgrades::GetPartName(Type t)
{
    tPartMap* map = FindPartMap(t);
    return map ? map->name : "<unknown>";
}

int Physics::Upgrades::GetLevel(const Attrib::Gen::pvehicle& vehicle, Type type)
{
    Attrib::Attribute attribute;
    tPartMap* map = FindPartMap(type);
    if (!map || !vehicle.Lookup(map->currentkey, attribute)) return 0;
    return attribute.Get<int>(0);
}

int Physics::Upgrades::GetMaxLevel(const Attrib::Gen::pvehicle& vehicle, Type type)
{
    Attrib::Attribute attribute;
    tPartMap* map = FindPartMap(type);
    if (!map || !vehicle.Lookup(map->countkey, attribute)) return 0;
    return attribute.Get<int>(0);
}

bool Physics::Upgrades::GetJunkman(const Attrib::Gen::pvehicle& vehicle, Type type)
{
    return static_cast<bool>((vehicle.junkman_current() & (1u << type)));
}

void Physics::Upgrades::GetPackage(const Attrib::Gen::pvehicle& vehicle, Package& package)
{
    package.Default();
    for (int i = 0; i < PUT_MAX; ++i)
    {
        Type type = static_cast<Type>(i);
        package.Part[i] = GetLevel(vehicle, type);
        if (GetJunkman(vehicle, type)) package.Junkman |= 1u << i;
    }
}

float Physics::Upgrades::GetPercent(const Attrib::Gen::pvehicle& vehicle, Type type)
{
    int maximum = GetMaxLevel(vehicle, type);
    if (!maximum) return 0.0f;
    int current = GetLevel(vehicle, type);
    if (current == maximum) return 1.0f;
    return static_cast<float>(current) / maximum;
}

void Physics::Upgrades::Clear(Attrib::Gen::pvehicle& vehicle)
{
    if (vehicle.mFlags & 1u) vehicle.Unmodify();
}

bool Physics::Upgrades::CanInstallJunkman(const Attrib::Gen::pvehicle& vehicle, Type type)
{
    tPartMap* map = FindPartMap(type);
    if (!map || !map->junkkey) return false;
    if (type == PUT_NOS && !Physics::Info::HasNos(vehicle)) return false;
    if (type == PUT_INDUCTION && Physics::Info::InductionType(vehicle) == Physics::Info::INDUCTION_NONE) return false;
    Attrib::Gen::junkman junk(vehicle.junkman(), 0, 0);
    Attrib::Attribute attribute;
    return junk.Lookup(map->junkkey, attribute) && attribute.GetType() == PART_UPGRADE_KEY_JUNKMAN_MOD && attribute.GetLength() != 0;
}

void Physics::Upgrades::RemovePart(Attrib::Gen::pvehicle& vehicle, Type type)
{
    if (!(vehicle.mFlags & 1u) || !GetLevel(vehicle, type)) return;
    tPartMap* t = FindPartMap(type);
    if (!t || !t->key) return;
    bool had_junkman = GetJunkman(vehicle, type);
    DownGradeInternal(vehicle, type);
    if (had_junkman) SetJunkman(vehicle, type);
}

void Physics::Upgrades::RemoveJunkman(Attrib::Gen::pvehicle& vehicle, Type type)
{
    if (!(vehicle.mFlags & 1u)) return;
    tPartMap* t = FindPartMap(type);
    if (!t || !t->key || !GetJunkman(vehicle, type)) return;
    int old_upgrade_level = GetLevel(vehicle, type);
    DownGradeInternal(vehicle, type);
    if (old_upgrade_level > 0) SetLevel(vehicle, type, old_upgrade_level);
}

bool Physics::Upgrades::Validate(const Attrib::Gen::pvehicle& vehicle, Type type)
{
    if (GetJunkman(vehicle, type) && !CanInstallJunkman(vehicle, type)) return false;
    int current = GetLevel(vehicle, type);
    int maximum = GetMaxLevel(vehicle, type);
    if (!current && maximum)
    {
        tPartMap* map = FindPartMap(type);
        if (!map) return false;
        Attrib::Gen::pvehicle original(vehicle);
        Clear(original);
        Attrib::Attribute attribute;
        if (!original.Lookup(map->key, attribute)) return false;
        if (attribute.GetLength() < 2) return false;
    }
    return current <= maximum;
}

bool Physics::Upgrades::SetLevel(Attrib::Gen::pvehicle& vehicle, Type type, int level)
{
    Attrib::Gen::pvehicle upgraded(vehicle);
    if (GetLevel(vehicle, type) == level) return true;
    if (level <= 0)
    {
        RemovePart(vehicle, type);
        return true;
    }
    int maximum = GetMaxLevel(upgraded, type);
    if (maximum <= 0 || level > maximum) return false;
    float fraction = static_cast<float>(level) / maximum;
    if (!UpgradeInternal(upgraded, type, level, fraction)) return false;
    vehicle = static_cast<const Attrib::Instance&>(upgraded);
    return true;
}

bool Physics::Upgrades::ApplyPreset(Attrib::Gen::pvehicle& vehicle, const Attrib::Gen::presetride& preset)
{
    if (!preset.mCollection) return false;
    if (!vehicle.mCollection) return false;
    Attrib::Gen::pvehicle upgraded(vehicle);
    Clear(upgraded);
    for (int i = 0; i < PUT_MAX; ++i)
    {
        Type type = static_cast<Type>(i);
        tPartMap* map = FindPartMap(type);
        if (!map) continue;
        int maximum = GetMaxLevel(vehicle, type);
        if (maximum <= 0) continue;
        Attrib::Attribute attribute;
        if (!preset.Lookup(map->presetkey, attribute)) continue;
        if (attribute.IsValid())
        {
            const int* value = static_cast<const int*>(attribute.mDataPointer);
            if (!value) value = static_cast<const int*>(attribute.GetInternalPointer(0));
            if (value && !SetLevel(upgraded, type, *value < maximum ? *value : maximum)) return false;
        }
    }
    vehicle = static_cast<const Attrib::Instance&>(upgraded);
    return true;
}

bool Physics::Upgrades::SetPackage(Attrib::Gen::pvehicle& vehicle, const Package& package)
{
    Attrib::Gen::pvehicle upgraded(vehicle);
    Clear(upgraded);
    for (int i = 0; i < PUT_MAX; ++i)
        if (!Validate(upgraded, static_cast<Type>(i))) return false;
    for (int i = 0; i < PUT_MAX; ++i)
    {
        Type type = static_cast<Type>(i);
        if (!SetLevel(upgraded, type, package.Part[i])) return false;
        if (package.Junkman & (1u << i))
        {
            if (!SetJunkman(upgraded, type)) return false;
        }
        else RemoveJunkman(upgraded, type);
    }
    for (int i = 0; i < PUT_MAX; ++i)
        if (!Validate(upgraded, static_cast<Type>(i))) return false;
    vehicle = static_cast<const Attrib::Instance&>(upgraded);
    return true;
}

bool Physics::Upgrades::SetMaximum(Attrib::Gen::pvehicle& vehicle)
{
    Package package;
    for (int i = 0; i < PUT_MAX; ++i) package.Part[i] = GetMaxLevel(vehicle, static_cast<Type>(i));
    return SetPackage(vehicle, package);
}
