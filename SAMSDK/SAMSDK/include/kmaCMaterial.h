#ifndef kmaCMaterial_h
#define kmaCMaterial_h
///////////////////////////////////////////////////////////////////////////////
// kmaCMaterial
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include

// Begin local includes
#include <kmaCMaterialOption.h>
#include <kmaCElastic.h>
#include <kmaCAcousticMedium.h>
#include <kmaCPlastic.h>
/*
#include <kmaCLowDensityFoam.h>
#include <kmaCTransShearElastic.h>
#include <kmaCConductivity.h>
#include <kmaCConcrete.h>
#include <kmaCPorousElastic.h>
#include <kmaCPorousBulkModuli.h>
#include <kmaCHypoelastic.h>
#include <kmaCMullinsEffect.h>
#include <kmaCSwelling.h>
#include <kmaCPlastic.h>
#include <kmaCUserOutputVariables.h>
#include <kmaCJouleHeatFraction.h>
#include <kmaCHyperelastic.h>
#include <kmaCDamageInitiation.h>
#include <kmaCDeformationPlasticity.h>
#include <kmaCSolubility.h>
#include <kmaCViscosity.h>
#include <kmaCPermeability.h>
#include <kmaCEos.h>
#include <kmaCElectricalConductivity.h>
#include <kmaCPorousMetalPlasticity.h>
#include <kmaCGapFlow.h>
#include <kmaCClayPlasticity.h>
#include <kmaCMohrCoulomb.h>
#include <kmaCViscous.h>
#include <kmaCDruckerPrager.h>
#include <kmaCGel.h>
#include <kmaCPiezoelectric.h>
#include <kmaCShear.h>
#include <kmaCConcreteDmgPlas.h>
#include <kmaCFluidLeakoff.h>
#include <kmaCRegularization.h>
#include <kmaCBrittleCracking.h>
#include <kmaCDielectric.h>
#include <kmaCSpecificHeat.h>
#include <kmaCMembraneElastic.h>
#include <kmaCDiffusivity.h>
#include <kmaCSorption.h>
#include <kmaCPoreFluidExpansion.h>
#include <kmaCExpansion.h>
#include <kmaCCastIronPlasticity.h>
*/
#include <kmaCDensity.h>
#include <kmaCDamping.h>
/*
#include <kmaCMoistureSwelling.h>
#include <kmaCViscoelastic.h>
#include <kmaCCreep.h>
#include <kmaCHeatGeneration.h>
#include <kmaCUserDefinedField.h>
#include <kmaCLatentHeat.h>
*/
#include <kmaCUserMaterial.h>
/*
#include <kmaCCapPlasticity.h>
#include <kmaCFoam.h>
*/
#include <kmaCDepvar.h>
/*
#include <kmaCThicknessBehavior.h>
#include <kmaCInelasticHeatFraction.h>
#include <kmaCHyperfoam.h>
*/
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsUid.h>

#include <cowArrayCOW.h>
#include <QString>

class kmaCMaterial
{
public:
    kmaCMaterial();
    // Methods
    virtual void AssertValid() const;
    static const char* materialRepositoryCmd();

    // Default methods
    // command string methods
    static const char* acousticMediumCmd();
    static const char* brittleCrackingCmd();
    static const char* capPlasticityCmd();
    static const char* castIronPlasticityCmd();
    static const char* clayPlasticityCmd();
    static const char* concreteCmd();
    static const char* concreteDamagedPlasticityCmd();
    static const char* conductivityCmd();
    static const char* creepCmd();
    static const char* foamCmd();
    static const char* ductileDamageInitiationCmd();
    static const char* fldDamageInitiationCmd();
    static const char* flsdDamageInitiationCmd();
    static const char* johnsonCookDamageInitiationCmd();
    static const char* maxeDamageInitiationCmd();
    static const char* maxsDamageInitiationCmd();
    static const char* maxpeDamageInitiationCmd();
    static const char* maxpsDamageInitiationCmd();
    static const char* mkDamageInitiationCmd();
    static const char* msfldDamageInitiationCmd();
    static const char* quadeDamageInitiationCmd();
    static const char* quadsDamageInitiationCmd();
    static const char* shearDamageInitiationCmd();
    static const char* hashinDamageInitiationCmd();
    static const char* dampingCmd();
    static const char* deformationPlasticityCmd();
    static const char* densityCmd();
    static const char* depvarCmd();
    static const char* dielectricCmd();
    static const char* diffusivityCmd();
    static const char* druckerPragerCmd();
    static const char* elasticCmd();
    static const char* electricalConductivityCmd();
    static const char* eosCmd();
    static const char* expansionCmd();
    static const char* fluidLeakoffCmd();
    static const char* gapFlowCmd();
    static const char* thicknessBehaviorCmd();
    static const char* transShearElasticCmd();
    static const char* membraneElasticCmd();
    static const char* gelCmd();
    static const char* heatGenerationCmd();
    static const char* hyperelasticCmd();
    static const char* hyperfoamCmd();
    static const char* hypoelasticCmd();
    static const char* inelasticHeatFractionCmd();
    static const char* jouleHeatFractionCmd();
    static const char* latentHeatCmd();
    static const char* lowDensityFoamCmd();
    static const char* mohrCoulombCmd();
    static const char* moistureSwellingCmd();
    static const char* mullinsEffectCmd();
    static const char* permeabilityCmd();
    static const char* piezoelectricCmd();
    static const char* plasticCmd();
    static const char* poreFluidExpansionCmd();
    static const char* porousBulkModuliCmd();
    static const char* porousElasticCmd();
    static const char* porousMetalPlasticityCmd();
    static const char* regularizationCmd();
    static const char* shearCmd();
    static const char* solubilityCmd();
    static const char* sorptionCmd();
    static const char* specificHeatCmd();
    static const char* swellingCmd();
    static const char* userDefinedFieldCmd();
    static const char* userMaterialCmd();
    static const char* userOutputVariablesCmd();
    static const char* viscoelasticCmd();
    static const char* viscosityCmd();
    static const char* viscousCmd();
    static const char* descriptionCmd();
    static const char* materialIdentifierCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();
    static const char* nameCmd();

    virtual kmaCMaterial* Copy() const;
    
    // ODB database interface
    kmaCMaterial(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data members
   
    kmaCAcousticMediumCOW acousticMedium;
    /*
    kmaCBrittleCrackingCOW brittleCracking;
    kmaCCapPlasticityCOW capPlasticity;
    kmaCCastIronPlasticityCOW castIronPlasticity;
    kmaCClayPlasticityCOW clayPlasticity;
    kmaCConcreteCOW concrete;
    kmaCConcreteDamagedPlasticityCOW concreteDamagedPlasticity;
    kmaCConductivityCOW conductivity;
    kmaCCreepCOW creep;
    kmaCFoamCOW foam;
    kmaCDamageInitiationCOW ductileDamageInitiation;
    kmaCDamageInitiationCOW fldDamageInitiation;
    kmaCDamageInitiationCOW flsdDamageInitiation;
    kmaCDamageInitiationCOW johnsonCookDamageInitiation;
    kmaCDamageInitiationCOW maxeDamageInitiation;
    kmaCDamageInitiationCOW maxsDamageInitiation;
    kmaCDamageInitiationCOW maxpeDamageInitiation;
    kmaCDamageInitiationCOW maxpsDamageInitiation;
    kmaCDamageInitiationCOW mkDamageInitiation;
    kmaCDamageInitiationCOW msfldDamageInitiation;
    kmaCDamageInitiationCOW quadeDamageInitiation;
    kmaCDamageInitiationCOW quadsDamageInitiation;
    kmaCDamageInitiationCOW shearDamageInitiation;
    kmaCDamageInitiationCOW hashinDamageInitiation;
    */
    kmaCDampingCOW damping;
    /*
    kmaCDeformationPlasticityCOW deformationPlasticity;
    */
    kmaCDensityCOW density;
    kmaCDepvarCOW depvar;
    /*
    kmaCDielectricCOW dielectric;
    kmaCDiffusivityCOW diffusivity;
    kmaCDruckerPragerCOW druckerPrager;
    */
    kmaCElasticCOW elastic;
    /*
    kmaCElectricalConductivityCOW electricalConductivity;
    kmaCEosCOW eos;
    kmaCExpansionCOW expansion;
    kmaCFluidLeakoffCOW fluidLeakoff;
    kmaCGapFlowCOW gapFlow;
    kmaCThicknessBehaviorCOW thicknessBehavior;
    kmaCTransShearElasticCOW transShearElastic;
    kmaCMembraneElasticCOW membraneElastic;
    kmaCGelCOW gel;
    kmaCHeatGenerationCOW heatGeneration;
    kmaCHyperelasticCOW hyperelastic;
    kmaCHyperfoamCOW hyperfoam;
    kmaCHypoelasticCOW hypoelastic;
    kmaCInelasticHeatFractionCOW inelasticHeatFraction;
    kmaCJouleHeatFractionCOW jouleHeatFraction;
    kmaCLatentHeatCOW latentHeat;
    kmaCLowDensityFoamCOW lowDensityFoam;
    kmaCMohrCoulombCOW mohrCoulomb;
    kmaCMoistureSwellingCOW moistureSwelling;
    kmaCMullinsEffectCOW mullinsEffect;
    kmaCPermeabilityCOW permeability;
    kmaCPiezoelectricCOW piezoelectric;
	*/
    kmaCPlasticCOW plastic;
	/*
    kmaCPoreFluidExpansionCOW poreFluidExpansion;
    kmaCPorousBulkModuliCOW porousBulkModuli;
    kmaCPorousElasticCOW porousElastic;
    kmaCPorousMetalPlasticityCOW porousMetalPlasticity;
    kmaCRegularizationCOW regularization;
    kmaCShearCOW shear;
    kmaCSolubilityCOW solubility;
    kmaCSorptionCOW sorption;
    kmaCSpecificHeatCOW specificHeat;
    kmaCSwellingCOW swelling;
    kmaCUserDefinedFieldCOW userDefinedField;
    */
    kmaCUserMaterialCOW userMaterial;
    /*
    kmaCUserOutputVariablesCOW userOutputVariables;
    kmaCViscoelasticCOW viscoelastic;
    kmaCViscosityCOW viscosity;
    kmaCViscousCOW viscous;*/
    QString description;
    QString materialIdentifier;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kmaCMaterial, cowVirtual);

// Default methods implementation
#endif // kmaCMaterial_h
