#ifndef kseABeamSectionIntObj_h
#define kseABeamSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseABeamSectionIntObj
//

// Begin local includes
#include <odaSectionIntObj.h>
#include <kseCBeamSection.h>

class kseABeamSectionIntObj : public odaSectionIntObj
{
public:
    kseABeamSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseABeamSectionIntObj();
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
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    static kseCBeamSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);

private:
    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[27];
};

#endif // kseABeamSectionIntObj_h