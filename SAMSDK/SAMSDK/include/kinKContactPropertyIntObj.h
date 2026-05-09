/* -*- mode: c++ -*- */
#ifndef kinKContactPropertyIntObj_h
#define kinKContactPropertyIntObj_h


// Includes


// Begin Local Includes
#include <kinKMechanicalIPIntObj.h>
#include <basShortcut.h>


// Forward declarations
class kinCContactProperty;
class kinCTangentialBehavior;
class kinCNormalBehavior;
class kinCGeometricProperties;
class kinCDamping;
class kinCThermalConductance;
class kinCHeatGeneration;
class kinCRadiation;
class kinCCohesiveBehavior;
class kinCDamage;
class kinCFractureCriterion;
//class kinCElectricalConductance;


// Shortcut
/*  todo
basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCTangentialBehavior,
                         kinKTangentialBehaviorInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCNormalBehavior,
                         kinKNormalBehaviorInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCGeometricProperties,
                         kinKGeometricPropertiesInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCDamping,
                         kinKDampingInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCThermalConductance,
                         kinKThermalConductanceInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCHeatGeneration,
                         kinKHeatGenerationInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCRadiation,
                         kinKRadiationInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCCohesiveBehavior,
                         kinKCohesiveBehaviorInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCDamage,
                         kinKDamageInInteractionPropertyShortcut);

basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCFractureCriterion,
                         kinKFractureCriterionInInteractionPropertyShortcut);
*/


/*
basMEMBER_SHORTCUT_DECL(kinCInteractionProperty,
                         kinCElectricalConductance,
                         kinKElectricalConductanceInInteractionPropertyShortcut);
*/


// Contact property interface object class definition
class kinKContactPropertyIntObj: public kinKMechanicalIPIntObj
{
  public:

    kinKContactPropertyIntObj(const kinKInteractionPropertyShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();
    
    virtual void DeleteMember(const QString&) const;

    // Methods

    omuPrimitive* TangentialBehavior(omuArguments&);
    omuPrimitive* NormalBehavior(omuArguments&);
    omuPrimitive* Damping(omuArguments&);
    omuPrimitive* ThermalConductance(omuArguments&);
    omuPrimitive* HeatGeneration(omuArguments&);
    omuPrimitive* Radiation(omuArguments&);
//    omuPrimitive* ElectricalConductance(omuArguments&);
    omuPrimitive* GeometricProperties(omuArguments&);
    omuPrimitive* CohesiveBehavior(omuArguments&);
    omuPrimitive* Damage(omuArguments&);
    omuPrimitive* FractureCriterion(omuArguments&);

    // Members

    omuPrimitive* GetTangentialBehavior() const;
    omuPrimitive* GetNormalBehavior() const;
    omuPrimitive* GetDamping() const;
    omuPrimitive* GetThermalConductance() const;
    omuPrimitive* GetHeatGeneration() const;
    omuPrimitive* GetRadiation() const;
//    omuPrimitive* GetElectricalConductance() const;
    omuPrimitive* GetGeometricProperties() const;
    omuPrimitive* GetCohesiveBehavior() const;
    omuPrimitive* GetDamage() const;
    omuPrimitive* GetFractureCriterion() const;

  private:

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif
