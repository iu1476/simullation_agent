/*   -*- mode: c++ -*-   */
#ifndef kinCOtherIP_h
#define kinCOtherIP_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinCOtherIP.h
//
// Description:  Other interaction property base class definition.
//

// Includes

// Begin local includes

#include <kinCInteractionProperty.h>
#include <typTypeTag.h>

#include <clsxpListInt.h>
#include <clsxpListDouble.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition

class kinCOtherIP : public kinCInteractionProperty
{
public:
    kinCOtherIP();

    // Enums
    enum TypeEnm 
    {
        ACTUATOR_SENSOR,
        ACOUSTIC_IMPEDANCE,
        INCIDENT_WAVE,
        FLUID_CAVITY,
        FLUID_EXCHANGE,
        MFLUID
    };

    // Services

    virtual CategoryEnm Category() const;
    virtual TypeEnm Type() const = 0;

    // Static data members

    static const char* typeCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kinCOtherIP(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

// Map to symbolic constant
typedef omuPrimEnum<kinCOtherIP::TypeEnm, 1> kinCOtherIPTypeConst;


// Class definition

class kinCActuatorSensorProp : public kinCOtherIP
{
public:
    kinCActuatorSensorProp();
    ~kinCActuatorSensorProp();

    virtual kinCInteractionProperty* Copy() const;

    // Enums

    // Services

    virtual TypeEnm Type() const;     // Other iteraction property type
    virtual void AssertValid() const; // Consistency checking

    // Data members

    clsxpListDouble realProperties;
    clsxpListInt integerProperties;

    // Static data members

    static const char* constructorCmd();
    static const char* setParametersCmd();
    static const char* realPropertiesCmd();
    static const char* integerPropertiesCmd();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();



    // DDB persistence
    kinCActuatorSensorProp(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

// Map to symbolic constant
#endif