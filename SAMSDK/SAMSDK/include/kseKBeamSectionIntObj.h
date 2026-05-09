#ifndef kseKBeamSectionIntObj_h
#define kseKBeamSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKBeamSectionIntObj
//

// Begin local includes
#include <kseCBeamSection.h>
#include <kseKSectionIntObj.h>
#include <kseCTypeTable.h>
#include <basShortcut.h>
#include <kseCTransverseShearBeam.h>


// Shortcut declarations
basMEMBER_SHORTCUT_DECL_ADD(kseCSection, kseCTransverseShearBeam, 151313, kseKTransverseShearBeamInBeamSectionShortcut);


class kseKBeamSectionIntObj: public kseKSectionIntObj
{
  public:
    kseKBeamSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKBeamSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* BeamTransverseShear(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetIntegration() const;
    omuPrimitive* GetPoissonRatio() const;
    omuPrimitive* GetThermalExpansion() const;
    omuPrimitive* GetTemperatureDependency() const;
    omuPrimitive* GetDependencies() const;
    omuPrimitive* GetDensity() const;
    omuPrimitive* GetReferenceTemperature() const;
    omuPrimitive* GetTemperatureVar() const;
    omuPrimitive* GetAlphaDamping() const;
    omuPrimitive* GetBetaDamping() const;
    omuPrimitive* GetCompositeDamping() const;
    omuPrimitive* GetUseFluidInertia() const;
    omuPrimitive* GetSubmerged() const;
    omuPrimitive* GetFluidMassDensity() const;
    omuPrimitive* GetCrossSectionRadius() const;
    omuPrimitive* GetLateralMassCoef() const;
    omuPrimitive* GetAxialMassCoef() const;
    omuPrimitive* GetMassOffsetX() const;
    omuPrimitive* GetMassOffsetY() const;
    omuPrimitive* GetProfile() const;
    omuPrimitive* GetMaterial() const;
    omuPrimitive* GetTable() const;
    omuPrimitive* GetOutputPts() const;
    omuPrimitive* GetBeamTransverseShear() const;
    omuPrimitive* GetCentroid() const;
    omuPrimitive* GetShearCenter() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCBeamSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


  private:
    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[27];
};

#endif // kseK_BeamSectionIntObj_h
