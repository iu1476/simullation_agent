/*   -*- mode: c++ -*-   */
#ifndef inpKeywordExpansionVisitor_h
#define inpKeywordExpansionVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpKeywordExpansionVisitor.h
//
// Description:  
//

// Includes

// Forward declarations

// Begin local includes

#include <inpVisitor.h>
#include <inpKeyword.h>
#include <inpMInstancePartNameMap.h>
#include <cowListString.h>
#include <cowMapString2String.h>

// Class definition

class inpKeywordExpansionVisitor : public inpVisitor
{
public:

    inpKeywordExpansionVisitor();
    bool FeatureEnhanced() const { return featureEnhanced; }
    cowListString& getErrorList() { return errors; }
    bool IsExplicitJob() const { return isExplicitJob; }
    bool HasRigidSurfaceKeyword() const { return hasRigidSurfaceKeyword; }
    bool HasNmapBlended() const { return hasNmapBlended; }
    bool IsElementFileParameter() const { return elementFileParameter; }
    const cowListString& GetIncludedFiles() const { return includedFiles; }
    const cowListString& GetMissingIncludedFiles() const { return m_missingIncludeFiles; }

    void SetIncludePath(const QString& path) { includePath = path; }
    void SetNumberRestartSteps(int nsteps) { numberRestartSteps = nsteps; }
    const inpMInstancePartNameMap& ConstGetInstancePartNames() const {
        return instancePartNames;
    }
    const cowMapString2String& ConstGetInstancePartNameMap() const {
        return _instancePartMap;
    }

    bool IsParameterized() const { return isParameterized; }

    virtual void Visit(inpKeyword&);
    virtual void DefaultAction(inpKeyword&);

    // export static function
    static int inpExpandEnum(QString& val, const char* const* enums, QString v);

    // Functions for completing parameters/enums/data in specific keywords

    virtual void VisitAcousticBEM(inpKeyword&);
    virtual void VisitAcousticFlowVelocity(inpKeyword&);
    virtual void VisitAcousticWaveFormulation(inpKeyword&);
    virtual void VisitAcousticMedium(inpKeyword&);
    virtual void VisitAdaptiveMesh(inpKeyword&);
    virtual void VisitAdaptiveMeshConstraint(inpKeyword&);
    virtual void VisitAdaptiveMeshControls(inpKeyword&);
    virtual void VisitAmplitude(inpKeyword&);
    virtual void VisitAnisotropicHyperelastic(inpKeyword&);
    virtual void VisitAnneal(inpKeyword&);
    virtual void VisitAnnealTemperature(inpKeyword&);
    virtual void VisitAqua(inpKeyword&);
    virtual void VisitAssembly(inpKeyword&);
    virtual void VisitAsymmetricAxisymmetric(inpKeyword&);
    virtual void VisitAxial(inpKeyword&);
    virtual void VisitBaseMotion(inpKeyword&);
    virtual void VisitBeamAddedInertia(inpKeyword&);
    virtual void VisitBeamFluidInertia(inpKeyword&);
    virtual void VisitBeamGeneralSection(inpKeyword&);
    virtual void VisitBeamSection(inpKeyword&);
    virtual void VisitBeamSectionGenerate(inpKeyword&);
    virtual void VisitBemSection(inpKeyword&);
    virtual void VisitBiaxial(inpKeyword&);
    virtual void VisitBiaxialTestData(inpKeyword&);
    virtual void VisitBlockage(inpKeyword&);
    virtual void VisitBoundary(inpKeyword&);
    virtual void VisitBoundaryCondition(inpKeyword&);
    virtual void VisitBrittleCracking(inpKeyword&);
    virtual void VisitBrittleFailure(inpKeyword&);
    virtual void VisitBrittleShear(inpKeyword&);
    virtual void VisitBuckle(inpKeyword&);
    virtual void VisitBucklingReductionFactors(inpKeyword&);
    virtual void VisitCapacity(inpKeyword&);
    virtual void VisitCapCreep(inpKeyword&);
    virtual void VisitCapHardening(inpKeyword&);
    virtual void VisitCapPlasticity(inpKeyword&);
    virtual void VisitCastIronCompressionHardening(inpKeyword&);
    virtual void VisitCastIronPlasticity(inpKeyword&);
    virtual void VisitCastIronTensionHardening(inpKeyword&);
    virtual void VisitCavityDefinition(inpKeyword&);
    virtual void VisitCecharge(inpKeyword&);
    virtual void VisitCecurrent(inpKeyword&);
    virtual void VisitCfd(inpKeyword&);
    virtual void VisitCfilm(inpKeyword&);
    virtual void VisitCflow(inpKeyword&);
    virtual void VisitCflux(inpKeyword&);
    virtual void VisitChangeFriction(inpKeyword&);
    virtual void VisitChief(inpKeyword&);
    virtual void VisitClayHardening(inpKeyword&);
    virtual void VisitClayPlasticity(inpKeyword&);
    virtual void VisitClearance(inpKeyword&);
    virtual void VisitCload(inpKeyword&);
    virtual void VisitCohesiveBehavior(inpKeyword&);
    virtual void VisitCohesiveContactArea(inpKeyword&);
    virtual void VisitCohesiveSection(inpKeyword&);
    virtual void VisitCombinedTestData(inpKeyword&);
    virtual void VisitComplexFrequency(inpKeyword&);
    virtual void VisitConcrete(inpKeyword&);
    virtual void VisitConcreteCompressionDamage(inpKeyword&);
    virtual void VisitConcreteCompressionHardening(inpKeyword&);
    virtual void VisitConcreteDamagedPlasticity(inpKeyword&);
    virtual void VisitConcreteTensionDamage(inpKeyword&);
    virtual void VisitConcreteTensionStiffening(inpKeyword&);
    virtual void VisitConductionEquationSolver(inpKeyword&);
    virtual void VisitConductivity(inpKeyword&);
    virtual void VisitConflicts(inpKeyword&);
    virtual void VisitConnectorSection(inpKeyword&);
    virtual void VisitConnectorBehavior(inpKeyword&);
    virtual void VisitConnectorContactForce(inpKeyword&);
    virtual void VisitConnectorDamageEvolution(inpKeyword&);
    virtual void VisitConnectorDamageInitiation(inpKeyword&);
    virtual void VisitConnectorDamping(inpKeyword&);
    virtual void VisitConnectorConstitutiveReference(inpKeyword&);
    virtual void VisitConnectorDerivedComponent(inpKeyword&);
    virtual void VisitConnectorElasticity(inpKeyword&);
    virtual void VisitConnectorFailure(inpKeyword&);
    virtual void VisitConnectorFriction(inpKeyword&);
    virtual void VisitConnectorHardening(inpKeyword&);
    virtual void VisitConnectorLoad(inpKeyword&);
    virtual void VisitConnectorLock(inpKeyword&);
    virtual void VisitConnectorMotion(inpKeyword&);
    virtual void VisitConnectorPlasticity(inpKeyword&);
    virtual void VisitConnectorPotential(inpKeyword&);
    virtual void VisitConnectorStop(inpKeyword&);
    virtual void VisitConnectorUniaxialBehavior(inpKeyword&);
    virtual void VisitConstraintControls(inpKeyword&);
    virtual void VisitContact(inpKeyword&);
    virtual void VisitContactClearance(inpKeyword&);
    virtual void VisitContactControls(inpKeyword&);
    virtual void VisitContactControlsAssignment(inpKeyword&);
    virtual void VisitContactDamping(inpKeyword&);
    virtual void VisitContactFile(inpKeyword&);
    virtual void VisitContactFormulation(inpKeyword&);
    virtual void VisitContactInclusions(inpKeyword&);
    virtual void VisitContactInitializationData(inpKeyword&);
    virtual void VisitContactInterference(inpKeyword&);
    virtual void VisitContactOutput(inpKeyword&);
    virtual void VisitContactPair(inpKeyword&);
    virtual void VisitContactPrint(inpKeyword&);
    virtual void VisitContactResponse(inpKeyword&);
    virtual void VisitContactStabilization(inpKeyword&);
    virtual void VisitContourIntegral(inpKeyword&);
    virtual void VisitControls(inpKeyword&);
    virtual void VisitConwepChargeProperty(inpKeyword&);
    virtual void VisitCorrelation(inpKeyword&);
    virtual void VisitCoSimulation(inpKeyword&);
    virtual void VisitCoSimulationControls(inpKeyword&);
    virtual void VisitCoSimulationRegion(inpKeyword&);
    virtual void VisitCoupling(inpKeyword&);
    virtual void VisitCoupledTemperatureDisplacement(inpKeyword&);
    virtual void VisitCoupledThermalElectrical(inpKeyword&);
    virtual void VisitCradiate(inpKeyword&);
    virtual void VisitCreep(inpKeyword&);
    virtual void VisitCreepStrainRateControl(inpKeyword&);
    virtual void VisitCrushableFoam(inpKeyword&);
    virtual void VisitCrushableFoamHardening(inpKeyword&);
    virtual void VisitCyclic(inpKeyword&);
    virtual void VisitCyclicHardening(inpKeyword&);
    virtual void VisitCyclicSymmetryModel(inpKeyword&);
    virtual void VisitDamageEvolution(inpKeyword&);
    virtual void VisitDamageInitiation(inpKeyword&);
    virtual void VisitDamping(inpKeyword&);
    virtual void VisitDampingControls(inpKeyword&);
    virtual void VisitDashpot(inpKeyword&);
    virtual void VisitDebond(inpKeyword&);
    virtual void VisitDecharge(inpKeyword&);
    virtual void VisitDecurrent(inpKeyword&);
    virtual void VisitDensity(inpKeyword&);
    virtual void VisitDepvar(inpKeyword&);
    virtual void VisitDesignResponse(inpKeyword&);
    virtual void VisitDesignShapeVariation(inpKeyword&);
    virtual void VisitDesignValue(inpKeyword&);
    virtual void VisitDesignVariation(inpKeyword&);
    virtual void VisitDflow(inpKeyword&);
    virtual void VisitDflux(inpKeyword&);
    virtual void VisitDiagnostics(inpKeyword&);
    virtual void VisitDielectric(inpKeyword&);
    virtual void VisitDiffusivity(inpKeyword&);
    virtual void VisitDirectCyclic(inpKeyword&);
    virtual void VisitDisplayBody(inpKeyword&);
    virtual void VisitDistributing(inpKeyword&);
    virtual void VisitDistributingCoupling(inpKeyword&);
    virtual void VisitDistribution(inpKeyword&);
    virtual void VisitDistributionTable(inpKeyword&);
    virtual void VisitDload(inpKeyword&);
    virtual void VisitDragChain(inpKeyword&);
    virtual void VisitDruckerPrager(inpKeyword&);
    virtual void VisitDruckerPragerCreep(inpKeyword&);
    virtual void VisitDruckerPragerHardening(inpKeyword&);
    virtual void VisitDsaControls(inpKeyword&);
    virtual void VisitDsecharge(inpKeyword&);
    virtual void VisitDsecurrent(inpKeyword&);
    virtual void VisitDsflow(inpKeyword&);
    virtual void VisitDsflux(inpKeyword&);
    virtual void VisitDsload(inpKeyword&);
    virtual void VisitDynamic(inpKeyword&);
    virtual void VisitDynamicTemperatureDisplacement(inpKeyword&);
    virtual void VisitElastic(inpKeyword&);
    virtual void VisitElcopy(inpKeyword&);
    virtual void VisitElectricalConductivity(inpKeyword&);
    virtual void VisitElement(inpKeyword&);
    virtual void VisitElementMatrixOutput(inpKeyword&);
    virtual void VisitElementOutput(inpKeyword&);
    virtual void VisitElementRecoveryMatrix(inpKeyword&);
    virtual void VisitElementResponse(inpKeyword&);
    virtual void VisitElFile(inpKeyword&);
    virtual void VisitElgen(inpKeyword&);
    virtual void VisitElPrint(inpKeyword&);
    virtual void VisitElset(inpKeyword&);
    virtual void VisitEmbeddedElement(inpKeyword&);
    virtual void VisitEmissivity(inpKeyword&);
    virtual void VisitEndLoadCase(inpKeyword&);
    virtual void VisitEnergyFile(inpKeyword&);
    virtual void VisitEnergyOutput(inpKeyword&);
    virtual void VisitEnergyPrint(inpKeyword&);
    virtual void VisitEnrichment(inpKeyword&);
    virtual void VisitEnrichmentActivation(inpKeyword&);
    virtual void VisitEos(inpKeyword&);
    virtual void VisitEosShear(inpKeyword&);
    virtual void VisitEpjoint(inpKeyword&);
    virtual void VisitEquation(inpKeyword&);
    virtual void VisitEulerianBoundary(inpKeyword&);
    virtual void VisitEulerianInflatorMixture(inpKeyword&);
    virtual void VisitEulerianInflatorProperty(inpKeyword&);
    virtual void VisitEulerianMeshMotion(inpKeyword&);
    virtual void VisitEulerianSection(inpKeyword&);
    virtual void VisitExpansion(inpKeyword&);
    virtual void VisitExtremeElementValue(inpKeyword&);
    virtual void VisitExtremeNodeValue(inpKeyword&);
    virtual void VisitExtremeValue(inpKeyword&);
    virtual void VisitFabric(inpKeyword&);
    virtual void VisitFailureRatios(inpKeyword&);
    virtual void VisitFailStrain(inpKeyword&);
    virtual void VisitFailStress(inpKeyword&);
    virtual void VisitFailure(inpKeyword&);
    virtual void VisitFastener(inpKeyword&);
    virtual void VisitFastenerFailure(inpKeyword&);
    virtual void VisitFastenerProperty(inpKeyword&);
    virtual void VisitField(inpKeyword&);
    virtual void VisitFileFormat(inpKeyword&);
    virtual void VisitFileOutput(inpKeyword&);
    virtual void VisitFilm(inpKeyword&);
    virtual void VisitFilmProperty(inpKeyword&);
    virtual void VisitFilter(inpKeyword&);
    virtual void VisitFixedMassScaling(inpKeyword&);
    virtual void VisitFlow(inpKeyword&);
    virtual void VisitFluidBehavior(inpKeyword&);
    virtual void VisitFluidBulkModulus(inpKeyword&);
    virtual void VisitFluidCavity(inpKeyword&);
    virtual void VisitFluidDensity(inpKeyword&);
    virtual void VisitFluidExchange(inpKeyword&);
    virtual void VisitFluidExchangeActivation(inpKeyword&);
    virtual void VisitFluidExchangeInteraction(inpKeyword&);
    virtual void VisitFluidExchangeProperty(inpKeyword&);
    virtual void VisitFluidExpansion(inpKeyword&);
    virtual void VisitFluidFlux(inpKeyword&);
    virtual void VisitFluidInflator(inpKeyword&);
    virtual void VisitFluidInflatorActivation(inpKeyword&);
    virtual void VisitFluidInflatorInteraction(inpKeyword&);
    virtual void VisitFluidInflatorMixture(inpKeyword&);
    virtual void VisitFluidInflatorProperty(inpKeyword&);
    virtual void VisitFluidLeakoff(inpKeyword&);
    virtual void VisitFluidLink(inpKeyword&);
    virtual void VisitFluidProperty(inpKeyword&);
    virtual void VisitFoam(inpKeyword&);
    virtual void VisitFoamHardening(inpKeyword&);
    virtual void VisitFractureCriterion(inpKeyword&);
    virtual void VisitFrameSection(inpKeyword&);
    virtual void VisitFrequency(inpKeyword&);
    virtual void VisitFriction(inpKeyword&);
    virtual void VisitGap(inpKeyword&);
    virtual void VisitGapConductance(inpKeyword&);
    virtual void VisitGapElectricalConductance(inpKeyword&);
    virtual void VisitGapFlow(inpKeyword&);
    virtual void VisitGasketBehavior(inpKeyword&);
    virtual void VisitGasketContactArea(inpKeyword&);
    virtual void VisitGasketElasticity(inpKeyword&);
    virtual void VisitGasketSection(inpKeyword&);
    virtual void VisitGasketThicknessBehavior(inpKeyword&);
    virtual void VisitGasSpecificHeat(inpKeyword&);
    virtual void VisitGeostatic(inpKeyword&);
    virtual void VisitGlobalDamping(inpKeyword&);
    virtual void VisitHeatCap(inpKeyword&);
    virtual void VisitHeatTransfer(inpKeyword&);
    virtual void VisitHyperelastic(inpKeyword&);
    virtual void VisitHyperfoam(inpKeyword&);
    virtual void VisitHypoelastic(inpKeyword&);
    virtual void VisitImpedance(inpKeyword&);
    virtual void VisitImpedanceProperty(inpKeyword&);
    virtual void VisitImperfection(inpKeyword&);
    virtual void VisitImport(inpKeyword&);
    virtual void VisitImportControls(inpKeyword&);
    virtual void VisitIncidentWave(inpKeyword&);
    virtual void VisitIncidentWaveInteraction(inpKeyword&);
    virtual void VisitIncidentWaveInteractionProperty(inpKeyword&);
    virtual void VisitIncidentWaveProperty(inpKeyword&);
    virtual void VisitIncidentWaveReflection(inpKeyword&);
    virtual void VisitIncidentWaveFluidProperty(inpKeyword&);
    virtual void VisitInclude(inpKeyword&);
    virtual void VisitIncrementationOutput(inpKeyword&);
    virtual void VisitInertiaRelief(inpKeyword&);
    virtual void VisitInitialConditions(inpKeyword&);
    virtual void VisitInstance(inpKeyword&);
    virtual void VisitInterface(inpKeyword&);
    virtual void VisitIts(inpKeyword&);
    virtual void VisitJoint(inpKeyword&);
    virtual void VisitJointedMaterial(inpKeyword&);
    virtual void VisitJointElasticity(inpKeyword&);
    virtual void VisitJointPlasticity(inpKeyword&);
    virtual void VisitKappa(inpKeyword&);
    virtual void VisitKinematic(inpKeyword&);
    virtual void VisitKinematicCoupling(inpKeyword&);
    virtual void VisitLatentHeat(inpKeyword&);
    virtual void VisitLicense(inpKeyword&);
    virtual void VisitLoadCase(inpKeyword&);
    virtual void VisitLoadingData(inpKeyword&);
    virtual void VisitLowDensityFoam(inpKeyword&);
    virtual void VisitM1(inpKeyword&);
    virtual void VisitM2(inpKeyword&);
    virtual void VisitMapSolution(inpKeyword&);
    virtual void VisitMass(inpKeyword&);
    virtual void VisitMassDiffusion(inpKeyword&);
    virtual void VisitMassFlowRate(inpKeyword&);
    virtual void VisitMaterial(inpKeyword&);
    virtual void VisitMatrix(inpKeyword&);
    virtual void VisitMatrixAssemble(inpKeyword&);
    virtual void VisitMatrixGenerate(inpKeyword&);
    virtual void VisitMatrixInput(inpKeyword&);
    virtual void VisitMembraneSection(inpKeyword&);
    virtual void VisitModalDamping(inpKeyword&);
    virtual void VisitModalDynamic(inpKeyword&);
    virtual void VisitModalFile(inpKeyword&);
    virtual void VisitModalOutput(inpKeyword&);
    virtual void VisitModelChange(inpKeyword&);
    virtual void VisitMohrCoulomb(inpKeyword&);
    virtual void VisitMohrCoulombHardening(inpKeyword&);
    virtual void VisitMomentumEquationSolver(inpKeyword&);
    virtual void VisitMonitor(inpKeyword&);
    virtual void VisitMotion(inpKeyword&);
    virtual void VisitMpc(inpKeyword&);
    virtual void VisitMullinsEffect(inpKeyword&);
    virtual void VisitNcopy(inpKeyword&);
    virtual void VisitNfill(inpKeyword&);
    virtual void VisitNgen(inpKeyword&);
    virtual void VisitNmap(inpKeyword&);
    virtual void VisitNodalEnergyRate(inpKeyword&);
    virtual void VisitNodalThickness(inpKeyword&);
    virtual void VisitNode(inpKeyword&);
    virtual void VisitNodeFile(inpKeyword&);
    virtual void VisitNodeOutput(inpKeyword&);
    virtual void VisitNodePrint(inpKeyword&);
    virtual void VisitNodeResponse(inpKeyword&);
    virtual void VisitNonStructuralMass(inpKeyword&);
    virtual void VisitNormal(inpKeyword&);
    virtual void VisitNset(inpKeyword&);
    virtual void VisitOrientation(inpKeyword&);
    virtual void VisitOrnl(inpKeyword&);
    virtual void VisitOutput(inpKeyword&);
    virtual void VisitIntegratedOutputSection(inpKeyword&);
    virtual void VisitParameterShapeVariation(inpKeyword&);
    virtual void VisitParameter(inpKeyword&);
    virtual void VisitPart(inpKeyword&);
    virtual void VisitPeriodic(inpKeyword&);
    virtual void VisitPermeability(inpKeyword&);
    virtual void VisitPhysicalConstants(inpKeyword&);
    virtual void VisitPiezoelectric(inpKeyword&);
    virtual void VisitPipeSoilInteraction(inpKeyword&);
    virtual void VisitPipeSoilStiffness(inpKeyword&);
    virtual void VisitPlanarTestData(inpKeyword&);
    virtual void VisitPlastic(inpKeyword&);
    virtual void VisitPorousElastic(inpKeyword&);
    virtual void VisitPorousMetalPlasticity(inpKeyword&);
    virtual void VisitPostOutput(inpKeyword&);
    virtual void VisitPotential(inpKeyword&);
    virtual void VisitPreTensionSection(inpKeyword&);
    virtual void VisitPreprint(inpKeyword&);
    virtual void VisitPressureEquationSolver(inpKeyword&);
    virtual void VisitPressurePenetration(inpKeyword&);
    virtual void VisitPressureStress(inpKeyword&);
    virtual void VisitPrint(inpKeyword&);
    virtual void VisitPsdDefinition(inpKeyword&);
    virtual void VisitRadiate(inpKeyword&);
    virtual void VisitRadiationFile(inpKeyword&);
    virtual void VisitRadiationOutput(inpKeyword&);
    virtual void VisitRadiationPrint(inpKeyword&);
    virtual void VisitRadiationSymmetry(inpKeyword&);
    virtual void VisitRadiationViewfactor(inpKeyword&);
    virtual void VisitRateDependent(inpKeyword&);
    virtual void VisitRatios(inpKeyword&);
    virtual void VisitReactiveAcousticSurface(inpKeyword&);
    virtual void VisitRebar(inpKeyword&);
    virtual void VisitRebarLayer(inpKeyword&);
    virtual void VisitReflection(inpKeyword&);
    virtual void VisitRelease(inpKeyword&);
    virtual void VisitRemeshTrigger(inpKeyword&);
    virtual void VisitResponseSpectrum(inpKeyword&);
    virtual void VisitRestart(inpKeyword&);
    virtual void VisitRetainedEigenModes(inpKeyword&);
    virtual void VisitRetainedNodalDofs(inpKeyword&);
    virtual void VisitRigidBody(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
    virtual void VisitRotaryInertia(inpKeyword&);
    virtual void VisitSectionControls(inpKeyword&);
    virtual void VisitSectionFile(inpKeyword&);
    virtual void VisitSectionOrigin(inpKeyword&);
    virtual void VisitIntegratedOutput(inpKeyword&);
    virtual void VisitSectionPrint(inpKeyword&);
    virtual void VisitSelectCyclicSymmetryModes(inpKeyword&);
    virtual void VisitSelectEigenmodes(inpKeyword&);
    virtual void VisitSfilm(inpKeyword&);
    virtual void VisitSflow(inpKeyword&);
    virtual void VisitShearFailure(inpKeyword&);
    virtual void VisitShearRetention(inpKeyword&);
    virtual void VisitShearTestData(inpKeyword&);
    virtual void VisitShellGeneralSection(inpKeyword&);
    virtual void VisitShellSection(inpKeyword&);
    virtual void VisitShellToSolidCoupling(inpKeyword&);
    virtual void VisitSimpedance(inpKeyword&);
    virtual void VisitSlideLine(inpKeyword&);
    virtual void VisitSload(inpKeyword&);
    virtual void VisitSloadCase(inpKeyword&);
    virtual void VisitSoils(inpKeyword&);
    virtual void VisitSolidSection(inpKeyword&);
    virtual void VisitSolubility(inpKeyword&);
    virtual void VisitSolutionTechnique(inpKeyword&);
    virtual void VisitSolverControls(inpKeyword&);
    virtual void VisitSorption(inpKeyword&);
    virtual void VisitSpatialDistribution(inpKeyword&);
    virtual void VisitSpecificHeat(inpKeyword&);
    virtual void VisitSpectrum(inpKeyword&);
    virtual void VisitSphex(inpKeyword&);
    virtual void VisitSpotWeld(inpKeyword&);
    virtual void VisitSpotWeldInteraction(inpKeyword&);
    virtual void VisitSpotWeldProperty(inpKeyword&);
    virtual void VisitSpring(inpKeyword&);
    virtual void VisitSradiate(inpKeyword&);
    virtual void VisitStatic(inpKeyword&);
    virtual void VisitSteadyStateDetection(inpKeyword&);
    virtual void VisitSteadyStateDynamics(inpKeyword&);
    virtual void VisitSteadyStateTransport(inpKeyword&);
    virtual void VisitStep(inpKeyword&);
    virtual void VisitSubcycling(inpKeyword&);
    virtual void VisitSubmodel(inpKeyword&);
    virtual void VisitSubstructureCopy(inpKeyword&);
    virtual void VisitSubstructureDelete(inpKeyword&);
    virtual void VisitSubstructureDirectory(inpKeyword&);
    virtual void VisitSubstructureGenerate(inpKeyword&);
    virtual void VisitSubstructureLoadCase(inpKeyword&);
    virtual void VisitSubstructureMatrixOutput(inpKeyword&);
    virtual void VisitSubstructurePath(inpKeyword& keyword);
    virtual void VisitSubstructureProperty(inpKeyword& keyword);
    virtual void VisitSurface(inpKeyword&);
    virtual void VisitSurfaceBehavior(inpKeyword&);
    virtual void VisitSurfaceFlaw(inpKeyword&);
    virtual void VisitSurfaceImpedance(inpKeyword&);
    virtual void VisitSurfaceInteraction(inpKeyword&);
    virtual void VisitSurfaceOutput(inpKeyword&);
    virtual void VisitSurfacePermeability(inpKeyword&);
    virtual void VisitSurfaceProperty(inpKeyword&);
    virtual void VisitSurfacePropertyAssignment(inpKeyword&);
    virtual void VisitSurfaceSection(inpKeyword&);
    virtual void VisitSurfaceSmoothing(inpKeyword&);
    virtual void VisitSwelling(inpKeyword&);
    virtual void VisitSymmetricModelGeneration(inpKeyword&);
    virtual void VisitSymmetricResultsTransfer(inpKeyword&);
    virtual void VisitTemperature(inpKeyword&);
    virtual void VisitTensileFailure(inpKeyword&);
    virtual void VisitTensionCutoff(inpKeyword&);
    virtual void VisitTensionStiffening(inpKeyword&);
    virtual void VisitThermalExpansion(inpKeyword&);
    virtual void VisitTie(inpKeyword&);
    virtual void VisitTimePoints(inpKeyword&);
    virtual void VisitTorque(inpKeyword&);
    virtual void VisitTorquePrint(inpKeyword&);
    virtual void VisitTracerParticle(inpKeyword&);
    virtual void VisitTransform(inpKeyword&);
    virtual void VisitTransportEquationSolver(inpKeyword&);
    virtual void VisitTransportVelocity(inpKeyword&);
    virtual void VisitTransverseShear(inpKeyword&);
    virtual void VisitTriaxialTestData(inpKeyword&);
    virtual void VisitTrs(inpKeyword&);
    virtual void VisitTurbulenceModel(inpKeyword&);
    virtual void VisitUelProperty(inpKeyword&);
    virtual void VisitUndexChargeProperty(inpKeyword&);
    virtual void VisitUniaxial(inpKeyword&);
    virtual void VisitUniaxialTestData(inpKeyword&);
    virtual void VisitUnloadingData(inpKeyword&);
    virtual void VisitUserDefinedField(inpKeyword&);
    virtual void VisitUserElement(inpKeyword&);
    virtual void VisitUserGasketBehavior(inpKeyword&);
    virtual void VisitUserMaterial(inpKeyword&);
    virtual void VisitUserSubroutines(inpKeyword&);
    virtual void VisitVariableMassScaling(inpKeyword&);
    virtual void VisitViewfactorOutput(inpKeyword&);
    virtual void VisitVisco(inpKeyword&);
    virtual void VisitViscoelastic(inpKeyword&);
    virtual void VisitViscosity(inpKeyword&);
    virtual void VisitViscous(inpKeyword&);
    virtual void VisitVoidNucleation(inpKeyword&);
    virtual void VisitVolumetricTestData(inpKeyword&);
    virtual void VisitWave(inpKeyword&);
    virtual void VisitWavefrontMinimization(inpKeyword&);
    virtual void VisitXxxautocont(inpKeyword&);

private:

    void TruncateEachDataLineBeyondItemN(inpKeyword&, int);
    void ReadInputParameter(const QString& fileName,
        inpKeyword& keyword);
    void ProcessInputParameter(inpKeyword& keyword);
    void ExpandParameters(inpKeyword& keyword,
        const char* const* parameters);
    void ExpandEnum(inpKeyword& keyword,
        const char* const* enums,
        const QString& parName);
    void ExpandEnumData(inpKeyword& keyword,
        const int row, const int col,
        const char* const* enums);
    void checkRequiredParameter(inpKeyword& keyword,
        QString parameter);
    void checkRequiredDataline(inpKeyword& keyword);
    void checkRequiredParameterValue(inpKeyword& keyword,
        QString parameter);
    cowListString featureEnhancedErrors; // +176, 22
    bool featureEnhanced; // +208
    bool elementFileParameter;  // flag for *ELEMENT, FILE option
    bool isExplicitJob;
    bool hasRigidSurfaceKeyword;
    bool hasNmapBlended;
    bool isParameterized; // +213
    int numberSteps; // 216, 54
    int numberRestartSteps; // 220
    int numberSuperelements; // 224
    int numAssembly; // 224
    QString includePath;// 232
    cowListString PartNames;      // 248 // check duplication of part names
    cowListString InstanceNames;  // 280 // check that instance has a valid part name
    cowListString StepNames;      // check for duplication of step names
    cowListString includedFiles;
    inpMInstancePartNameMap instancePartNames;
    cowMapString2String _instancePartMap;
    cowListString m_missingIncludeFiles; // List of missing included files
};

#endif /* inpKeywordExpansionVisitor_h */