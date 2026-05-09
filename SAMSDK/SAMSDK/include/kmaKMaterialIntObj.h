#ifndef kmaKMaterialIntObj_h
#define kmaKMaterialIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKMaterialIntObj
//

// Begin local includes
#include <kmaCMaterial.h>
#include <omuMemberIntObj.h>
/* todo
#include <kmaCTypeTable.h>
*/
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kmaCMaterial, kmaKMaterialShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 32532, kmaKAcousticMediumInMaterialShortcut);
/* todo
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 18526, kmaK_BrittleCrackingInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 77316, kmaK_CapPlasticityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 74562, kmaK_CastIronPlasticityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 37061, kmaK_ClayPlasticityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 44080, kmaK_ConcreteInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 17035, kmaK_ConcreteDamagedPlasticityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 74296, kmaK_ConductivityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 85684, kmaK_CreepInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 56082, kmaK_CrushableFoamInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 42366, kmaK_DuctileDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 19991, kmaK_FldDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 47096, kmaK_FlsdDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 24236, kmaK_JohnsonCookDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 37331, kmaK_MaxeDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 21396, kmaK_MaxsDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 26098, kmaK_MaxpeDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 110154, kmaK_MaxpsDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 58805, kmaK_MkDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 105204, kmaK_MsfldDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 110688, kmaK_QuadeDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 94753, kmaK_QuadsDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 76374, kmaK_ShearDamageInitiationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 29873, kmaK_HashinDamageInitiationInMaterialShortcut);
*/
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 51116, kmaKDampingInMaterialShortcut);
/*
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 27055, kmaK_DeformationPlasticityInMaterialShortcut);
*/
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 63770, kmaKDensityInMaterialShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 96446, kmaKDepvarInMaterialShortcut);
/* todo
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 28053, kmaK_DielectricInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 78884, kmaK_DiffusivityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 67810, kmaK_DruckerPragerInMaterialShortcut);
*/
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 22219, kmaKElasticInMaterialShortcut);
/*
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 88925, kmaK_ElectricalConductivityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 54453, kmaK_EosInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 45339, kmaK_ExpansionInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 41738, kmaK_FluidLeakoffInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 43470, kmaK_GapFlowInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 67042, kmaK_GasketThicknessBehaviorInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 30418, kmaK_GasketTransverseShearElasticInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 37219, kmaK_GasketMembraneElasticInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 56418, kmaK_GelInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 33325, kmaK_HeatGenerationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 40117, kmaK_HyperelasticInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 44792, kmaK_HyperfoamInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 41905, kmaK_HypoelasticInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 35722, kmaK_InelasticHeatFractionInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 18418, kmaK_JouleHeatFractionInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 94258, kmaK_LatentHeatInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 70679, kmaK_LowDensityFoamInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 63986, kmaK_MohrCoulombPlasticityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 108788, kmaK_MoistureSwellingInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 63556, kmaK_MullinsEffectInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 80203, kmaK_PermeabilityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 43965, kmaK_PiezoelectricInMaterialShortcut);
*/
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 100282, kmaKPlasticInMaterialShortcut);
/*
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 51406, kmaK_PoreFluidExpansionInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 84025, kmaK_PorousBulkModuliInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 75193, kmaK_PorousElasticInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 25412, kmaK_PorousMetalPlasticityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 20884, kmaK_RegularizationInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 75776, kmaK_ShearInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 98475, kmaK_SolubilityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 101875, kmaK_SorptionInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 106426, kmaK_SpecificHeatInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 75562, kmaK_SwellingInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 58696, kmaK_UserDefinedFieldInMaterialShortcut);
*/
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterial, kmaCMaterialOption, 112677, kmaKUserMaterialInMaterialShortcut);
/*
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 88770, kmaK_UserOutputVariablesInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 67346, kmaK_ViscoelasticInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 20156, kmaK_ViscosityInMaterialShortcut);
bas_MEMBER_SHORTCUT_DECL_ADD(kmaC_Material, kmaC_MaterialOption, 64446, kmaK_ViscousInMaterialShortcut);
*/

class kmaKMaterialIntObj : public omuMemberIntObj
{
public:
    kmaKMaterialIntObj(const kmaKMaterialShortcut& shortcut);
    virtual ~kmaKMaterialIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    
    omuPrimitive* AcousticMedium(omuArguments&);
    /* todo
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
    */
    omuPrimitive* Damping(omuArguments&);
    /*
    omuPrimitive* DeformationPlasticity(omuArguments&);
    */
    omuPrimitive* Density(omuArguments&);
    omuPrimitive* Depvar(omuArguments&);
    /* todo
    omuPrimitive* Dielectric(omuArguments&);
    omuPrimitive* Diffusivity(omuArguments&);
    omuPrimitive* DruckerPrager(omuArguments&);
    */
    omuPrimitive* Elastic(omuArguments&);
    /* todo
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
	*/
    omuPrimitive* Plastic(omuArguments&);
    /*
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
    */
    omuPrimitive* UserMaterial(omuArguments&);
     /*
    omuPrimitive* UserOutputVariables(omuArguments&);
    omuPrimitive* Viscoelastic(omuArguments&);
    omuPrimitive* Viscosity(omuArguments&);
    omuPrimitive* Viscous(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);
    */
    omuPrimitive* SetValues(omuArguments&);
    omuPrimitive* GetAcousticMedium() const;
    /* todo
    // Member functions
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
    */
    omuPrimitive* GetDamping() const;
    /*
    omuPrimitive* GetDeformationPlasticity() const;
    */
    omuPrimitive* GetDensity() const;
    omuPrimitive* GetDepvar() const;
    /* todo
    omuPrimitive* GetDielectric() const;
    omuPrimitive* GetDiffusivity() const;
    omuPrimitive* GetDruckerPrager() const;
    */
    omuPrimitive* GetElastic() const;
    /* todo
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
	*/
    omuPrimitive* GetPlastic() const;
    /*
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
    */
    omuPrimitive* GetUserMaterial() const;
    omuPrimitive* GetDescription() const;
    /*
    omuPrimitive* GetUserOutputVariables() const;
    omuPrimitive* GetViscoelastic() const;
    omuPrimitive* GetViscosity() const;
    omuPrimitive* GetViscous() const;
    omuPrimitive* GetMaterialIdentifier() const;
    */
    void DeleteMember(const QString&) const;
    static const char* TypeName();
    const omuShortcut& BaseShortcut() const { return shortcut; }
    const kmaKMaterialShortcut& Shortcut() const { return shortcut; }
    virtual QString Repr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCMaterial* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:
    kmaKMaterialShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[73];
    static omuInterfaceObj::memberTable members[74];
};

#endif // kmaK_MaterialIntObj_h