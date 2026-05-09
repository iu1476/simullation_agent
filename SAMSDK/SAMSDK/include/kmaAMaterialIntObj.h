#ifndef kmaAMaterialIntObj_h
#define kmaAMaterialIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaAMaterialIntObj
//

// Begin local includes
#include <omuInterfaceObj.h>
#include <kmaCMaterialShortcut.h>
#include <kmaCMaterial.h>

class kmaAMaterialIntObj : public omuInterfaceObj
{
public:
    kmaAMaterialIntObj(const kmaCMaterialShortcut& shortcut);
    virtual ~kmaAMaterialIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* AcousticMedium(omuArguments&);
    omuPrimitive* BrittleCracking(omuArguments&);
    omuPrimitive* CapPlasticity(omuArguments&);
    omuPrimitive* CastIronPlasticity(omuArguments&);
    omuPrimitive* ClayPlasticity(omuArguments&);
    omuPrimitive* Concrete(omuArguments&);
    omuPrimitive* ConcreteDamagedPlasticity(omuArguments&);
    omuPrimitive* Conductivity(omuArguments&);
    omuPrimitive* Creep(omuArguments&);
    omuPrimitive* CrushableFoam(omuArguments&);
    omuPrimitive* DuctileDamageInitiation(omuArguments&);
    omuPrimitive* FldDamageInitiation(omuArguments&);
    omuPrimitive* FlsdDamageInitiation(omuArguments&);
    omuPrimitive* JohnsonCookDamageInitiation(omuArguments&);
    omuPrimitive* MaxeDamageInitiation(omuArguments&);
    omuPrimitive* MaxsDamageInitiation(omuArguments&);
    omuPrimitive* MaxpeDamageInitiation(omuArguments&);
    omuPrimitive* MaxpsDamageInitiation(omuArguments&);
    omuPrimitive* MkDamageInitiation(omuArguments&);
    omuPrimitive* MsfldDamageInitiation(omuArguments&);
    omuPrimitive* QuadeDamageInitiation(omuArguments&);
    omuPrimitive* QuadsDamageInitiation(omuArguments&);
    omuPrimitive* ShearDamageInitiation(omuArguments&);
    omuPrimitive* HashinDamageInitiation(omuArguments&);
    omuPrimitive* Damping(omuArguments&);
    omuPrimitive* DeformationPlasticity(omuArguments&);
    omuPrimitive* Density(omuArguments&);
    omuPrimitive* Depvar(omuArguments&);
    omuPrimitive* Dielectric(omuArguments&);
    omuPrimitive* Diffusivity(omuArguments&);
    omuPrimitive* DruckerPrager(omuArguments&);
    omuPrimitive* Elastic(omuArguments&);
    omuPrimitive* ElectricalConductivity(omuArguments&);
    omuPrimitive* Eos(omuArguments&);
    omuPrimitive* Expansion(omuArguments&);
    omuPrimitive* FluidLeakoff(omuArguments&);
    omuPrimitive* GapFlow(omuArguments&);
    omuPrimitive* GasketThicknessBehavior(omuArguments&);
    omuPrimitive* GasketTransverseShearElastic(omuArguments&);
    omuPrimitive* GasketMembraneElastic(omuArguments&);
    omuPrimitive* Gel(omuArguments&);
    omuPrimitive* HeatGeneration(omuArguments&);
    omuPrimitive* Hyperelastic(omuArguments&);
    omuPrimitive* Hyperfoam(omuArguments&);
    omuPrimitive* Hypoelastic(omuArguments&);
    omuPrimitive* InelasticHeatFraction(omuArguments&);
    omuPrimitive* JouleHeatFraction(omuArguments&);
    omuPrimitive* LatentHeat(omuArguments&);
    omuPrimitive* LowDensityFoam(omuArguments&);
    omuPrimitive* MohrCoulombPlasticity(omuArguments&);
    omuPrimitive* MoistureSwelling(omuArguments&);
    omuPrimitive* MullinsEffect(omuArguments&);
    omuPrimitive* Permeability(omuArguments&);
    omuPrimitive* Piezoelectric(omuArguments&);
    omuPrimitive* Plastic(omuArguments&);
    omuPrimitive* PoreFluidExpansion(omuArguments&);
    omuPrimitive* PorousBulkModuli(omuArguments&);
    omuPrimitive* PorousElastic(omuArguments&);
    omuPrimitive* PorousMetalPlasticity(omuArguments&);
    omuPrimitive* Regularization(omuArguments&);
    omuPrimitive* Shear(omuArguments&);
    omuPrimitive* Solubility(omuArguments&);
    omuPrimitive* Sorption(omuArguments&);
    omuPrimitive* SpecificHeat(omuArguments&);
    omuPrimitive* Swelling(omuArguments&);
    omuPrimitive* UserDefinedField(omuArguments&);
    omuPrimitive* UserMaterial(omuArguments&);
    omuPrimitive* UserOutputVariables(omuArguments&);
    omuPrimitive* Viscoelastic(omuArguments&);
    omuPrimitive* Viscosity(omuArguments&);
    omuPrimitive* Viscous(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetAcousticMedium() const;
    omuPrimitive* GetBrittleCracking() const;
    omuPrimitive* GetCapPlasticity() const;
    omuPrimitive* GetCastIronPlasticity() const;
    omuPrimitive* GetClayPlasticity() const;
    omuPrimitive* GetConcrete() const;
    omuPrimitive* GetConcreteDamagedPlasticity() const;
    omuPrimitive* GetConductivity() const;
    omuPrimitive* GetCreep() const;
    omuPrimitive* GetCrushableFoam() const;
    omuPrimitive* GetDuctileDamageInitiation() const;
    omuPrimitive* GetFldDamageInitiation() const;
    omuPrimitive* GetFlsdDamageInitiation() const;
    omuPrimitive* GetJohnsonCookDamageInitiation() const;
    omuPrimitive* GetMaxeDamageInitiation() const;
    omuPrimitive* GetMaxsDamageInitiation() const;
    omuPrimitive* GetMaxpeDamageInitiation() const;
    omuPrimitive* GetMaxpsDamageInitiation() const;
    omuPrimitive* GetMkDamageInitiation() const;
    omuPrimitive* GetMsfldDamageInitiation() const;
    omuPrimitive* GetQuadeDamageInitiation() const;
    omuPrimitive* GetQuadsDamageInitiation() const;
    omuPrimitive* GetShearDamageInitiation() const;
    omuPrimitive* GetHashinDamageInitiation() const;
    omuPrimitive* GetDamping() const;
    omuPrimitive* GetDeformationPlasticity() const;
    omuPrimitive* GetDensity() const;
    omuPrimitive* GetDepvar() const;
    omuPrimitive* GetDielectric() const;
    omuPrimitive* GetDiffusivity() const;
    omuPrimitive* GetDruckerPrager() const;
    omuPrimitive* GetElastic() const;
    omuPrimitive* GetElectricalConductivity() const;
    omuPrimitive* GetEos() const;
    omuPrimitive* GetExpansion() const;
    omuPrimitive* GetFluidLeakoff() const;
    omuPrimitive* GetGapFlow() const;
    omuPrimitive* GetGasketThicknessBehavior() const;
    omuPrimitive* GetGasketTransverseShearElastic() const;
    omuPrimitive* GetGasketMembraneElastic() const;
    omuPrimitive* GetGel() const;
    omuPrimitive* GetHeatGeneration() const;
    omuPrimitive* GetHyperelastic() const;
    omuPrimitive* GetHyperfoam() const;
    omuPrimitive* GetHypoelastic() const;
    omuPrimitive* GetInelasticHeatFraction() const;
    omuPrimitive* GetJouleHeatFraction() const;
    omuPrimitive* GetLatentHeat() const;
    omuPrimitive* GetLowDensityFoam() const;
    omuPrimitive* GetMohrCoulombPlasticity() const;
    omuPrimitive* GetMoistureSwelling() const;
    omuPrimitive* GetMullinsEffect() const;
    omuPrimitive* GetPermeability() const;
    omuPrimitive* GetPiezoelectric() const;
    omuPrimitive* GetPlastic() const;
    omuPrimitive* GetPoreFluidExpansion() const;
    omuPrimitive* GetPorousBulkModuli() const;
    omuPrimitive* GetPorousElastic() const;
    omuPrimitive* GetPorousMetalPlasticity() const;
    omuPrimitive* GetRegularization() const;
    omuPrimitive* GetShear() const;
    omuPrimitive* GetSolubility() const;
    omuPrimitive* GetSorption() const;
    omuPrimitive* GetSpecificHeat() const;
    omuPrimitive* GetSwelling() const;
    omuPrimitive* GetUserDefinedField() const;
    omuPrimitive* GetUserMaterial() const;
    omuPrimitive* GetUserOutputVariables() const;
    omuPrimitive* GetViscoelastic() const;
    omuPrimitive* GetViscosity() const;
    omuPrimitive* GetViscous() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetMaterialIdentifier() const;

    void DeleteMember(const QString&) const;
    omuPrimitive* GetName() const;
    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    const kmaCMaterialShortcut& Shortcut() const { return shortcut; }
    static kmaCMaterial* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:
    kmaCMaterialShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[73];
    static omuInterfaceObj::memberTable members[75];
};

#endif // kmaAMaterialIntObj_h