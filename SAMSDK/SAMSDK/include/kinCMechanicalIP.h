/*   -*- mode: c++ -*-   */
#ifndef kinCMechanicalIP_h
#define kinCMechanicalIP_h


// Includes
#include <float.h>


// Begin local includes
#include <kinCInteractionProperty.h>
/*
#include <kinCCohesiveBehavior.h>
#include <kinCDamping.h>
#include <kinCDamage.h>
#include <kinCElectricalConductance.h>
#include <kinCGeometricProperties.h>
#include <kinCHeatGeneration.h>
#include <kinCNormalBehavior.h>
#include <kinCRadiation.h>
#include <kinCTangentialBehavior.h>
#include <kinCThermalConductance.h>
#include <kinCFractureCriterion.h>
*/
#include <typTypeTag.h>
#include <cowListDouble.h>
#include <cow2DArrayDouble.h>


// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


// Class definition
class kinCMechanicalIP: public kinCInteractionProperty
{
  public:

    kinCMechanicalIP();

    // Enums

    enum TypeEnm { CONTACT, SPOT_WELD_CONTACT, CRACK_GROWTH };

    // Services

    virtual CategoryEnm Category() const;
    virtual TypeEnm Type() const = 0;

    // Static data members

    static const char* typeCmd();

    static inline double shearStressLimitDef();

    static inline double frictionCoefficientNone();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();



    kinCMechanicalIP *             DeepCopy() const
    { return (kinCMechanicalIP*)(this->kinCInteractionProperty::DeepCopy()); }


    // DDB persistence
    kinCMechanicalIP( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

  private:
    clsUid m_ClsUid;
};

// Map to symbolic constant

typedef omuPrimEnum<kinCMechanicalIP::TypeEnm,1> kinCMechanicalIPTypeConst;



// Class definition

class kinCContactProperty: public kinCMechanicalIP
{
  public:

    kinCContactProperty();
   ~kinCContactProperty();

    virtual kinCInteractionProperty* Copy() const;

    // Enums

    // Services
    virtual TypeEnm Type() const;     // Mechanical iteraction property type
    virtual void AssertValid() const; // Consistency checking

    static void SortAndRemoveDuplicateRows(cow2DArrayDouble &);
    static bool StrictMonotonicity(const cow2DArrayDouble &);

    bool IsCompatible(const kinCContactProperty& otherCP) const;

    // Data members
    /*
    kinCTangentialBehaviorCOW    tangentialBehavior;
    kinCNormalBehaviorCOW        normalBehavior;
    kinCDampingCOW               damping;
    kinCThermalConductanceCOW    thermalConductance;
    kinCHeatGenerationCOW        heatGeneration;
    kinCRadiationCOW             radiation;
    kinCElectricalConductanceCOW electricalConductance;
    kinCGeometricPropertiesCOW   geometricProperties;
    kinCCohesiveBehaviorCOW      cohesiveBehavior;
    kinCDamageCOW                damage;
		kinCFractureCriterionCOW     fractureCriterion;
        */

    // Static data members
    static const char* constructorCmd();
    static const char* setParametersCmd();
    static const char* tangentialBehaviorCmd();
    static const char* normalBehaviorCmd();
    static const char* dampingCmd();
    static const char* thermalConductanceCmd();
    static const char* heatGenerationCmd();
    static const char* radiationCmd();
    static const char* electricalConductanceCmd();
    static const char* geometricPropertiesCmd();
    static const char* cohesiveBehaviorCmd();
    static const char* damageCmd();
    static const char* fractureCriterionCmd();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    kinCContactProperty *             DeepCopy() const
    { return (kinCContactProperty*)(this->kinCMechanicalIP::DeepCopy()); }


    // DDB persistence
    kinCContactProperty( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

  private:
    clsUid m_ClsUid;
};

// Map to symbolic constant


// Inline methods for default values
inline double kinCMechanicalIP::shearStressLimitDef()
{
    return DBL_MAX;
}

inline double kinCMechanicalIP::frictionCoefficientNone()
{
    return DBL_MAX;
}

#endif
