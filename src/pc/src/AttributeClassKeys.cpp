#include "../../indep/src/Main/AttribSupport.h"
#include "../../indep/src/generated/attribsys/classes/pvehicle.h"
#include "../../indep/src/generated/attribsys/classes/chopperspecs.h"
#include "../../indep/src/generated/attribsys/classes/damagespecs.h"
#include "../../indep/src/generated/attribsys/classes/tires.h"
#include "../../indep/src/generated/attribsys/classes/chassis.h"
#include "../../indep/src/generated/attribsys/classes/brakes.h"
#include "../../indep/src/generated/attribsys/classes/engine.h"
#include "../../indep/src/generated/attribsys/classes/transmission.h"
#include "../../indep/src/generated/attribsys/classes/induction.h"
#include "../../indep/src/generated/attribsys/classes/nos.h"

template<> unsigned int AttributeStructPtr<Attrib::Gen::pvehicle>::mAttributeClass =
    Attrib::StringToKey("pvehicle");
template<> unsigned int AttributeStructPtr<Attrib::Gen::chopperspecs>::mAttributeClass =
    Attrib::StringToKey("chopperspecs");
template<> unsigned int AttributeStructPtr<Attrib::Gen::damagespecs>::mAttributeClass =
    Attrib::StringToKey("damagespecs");
template<> unsigned int AttributeStructPtr<Attrib::Gen::tires>::mAttributeClass =
    Attrib::StringToKey("tires");
template<> unsigned int AttributeStructPtr<Attrib::Gen::chassis>::mAttributeClass =
    Attrib::StringToKey("chassis");
template<> unsigned int AttributeStructPtr<Attrib::Gen::brakes>::mAttributeClass =
    Attrib::StringToKey("brakes");
template<> unsigned int AttributeStructPtr<Attrib::Gen::engine>::mAttributeClass =
    Attrib::StringToKey("engine");
template<> unsigned int AttributeStructPtr<Attrib::Gen::transmission>::mAttributeClass =
    Attrib::StringToKey("transmission");
template<> unsigned int AttributeStructPtr<Attrib::Gen::induction>::mAttributeClass =
    Attrib::StringToKey("induction");
template<> unsigned int AttributeStructPtr<Attrib::Gen::nos>::mAttributeClass =
    Attrib::StringToKey("nos");
