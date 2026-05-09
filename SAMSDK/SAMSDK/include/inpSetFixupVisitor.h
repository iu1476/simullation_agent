/*   -*- mode: c++ -*-   */
#ifndef inpSetFixupVisitor_h
#define inpSetFixupVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpSetFixupVisitor
//
// Description:  Correct set names and numbers.  This is a base class for the
//               two types of set fixup visitors: 1) convert old style input
//               files to part instance scoped sets, 2) convert part instance
//               scoped sets to internal global numbers.
//

// Includes

// Forward declarations
class inpModelParameters;

// Begin local includes

#include <inpVisitor.h>
#include <inpMIdMap.h>
#include <inpKeyword.h>
#include <inpMSetMap.h>
#include <cowListInt.h>

// Class definition

enum inpSetType { ELSET, NSET, NONE };

class inpSetFixupVisitor : public inpVisitor
{
public:

    inpSetFixupVisitor(const inpMSetMap& nsets,
        const inpMSetMap& elsets,
        const inpMIdMap& nodeMap,
        const inpMIdMap& elemMap,
        const inpModelParameters& modelParams);
    virtual ~inpSetFixupVisitor();

protected:

    virtual void DefaultAction(inpKeyword&); // Do nothing

    // Pure virtual functions for correcting sets

    virtual QString FixupIdOrSet(const inpKeyword&,
        const QString& data,
        const inpMSetMap&,
        const inpMIdMap&,
        const QString& assemblyName,
        const QString& instanceName,
        const QString& partName,
        inpSetType = NONE) = 0;// 4248

    // Utility functions for converting data and parameter values

    virtual void ReplaceNodeOrNsetData(
        inpKeyword&,
        const cowListInt& columns,
        int rowIncrement = 1);// 4256
    virtual void ReplaceNodeOrNsetAllData(inpKeyword&);// 4264
    virtual void ReplaceElementOrElsetData(
        inpKeyword&,
        const cowListInt& columns,
        int rowIncrement = 1);// 4272
    virtual void ReplaceElementOrElsetAllData(inpKeyword&);// 4280
    virtual void ReplaceNodeOrNsetParameter(
        inpKeyword&,
        const QString& parameterName);// 4288
    virtual void ReplaceElementOrElsetParameter(
        inpKeyword&,
        const QString& parameterName); // 4296
    virtual void ReplaceIdSingleDatum(
        inpKeyword&,
        int i, int j,
        const inpMSetMap&,
        const inpMIdMap&);// 4304
    virtual void ReplaceIdOrSetSingleDatum(
        inpKeyword&,
        int i, int j,
        const inpMSetMap&,
        const inpMIdMap&);// 4312
    virtual void ReplaceIdOrSetData(
        inpKeyword&,
        const cowListInt&,
        const inpMSetMap&,
        const inpMIdMap&,
        int rowIncrement,
        inpSetType type = NONE);// 4320
    virtual void ReplaceIdOrSetAllData(
        inpKeyword&,
        const inpMSetMap&,
        const inpMIdMap&);// 4328
    virtual void ReplaceIdOrSetParameter(
        inpKeyword&,
        const QString& parameterName,
        const inpMSetMap&,
        const inpMIdMap&);// 4336

    virtual QString ReplaceNodeOrNset(const inpKeyword&,
        const QString&);// 4344
    virtual QString ReplaceElementOrElset(const inpKeyword&,
        const QString&);

    QString SetTypeEnm2String(inpSetType type);

    // The following keywords need to have their sets fixed up.

    virtual void VisitAcousticFlowVelocity(inpKeyword&);
    virtual void VisitAdaptiveMesh(inpKeyword&);
    virtual void VisitAdaptiveMeshConstraint(inpKeyword&);
    virtual void VisitBeamGeneralSection(inpKeyword&);
    virtual void VisitBeamSection(inpKeyword&);
    virtual void VisitBond(inpKeyword&);
    virtual void VisitBoundary(inpKeyword&);
    virtual void VisitCAddedMass(inpKeyword&);
    virtual void VisitCecharge(inpKeyword&);
    virtual void VisitCecurrent(inpKeyword&);
    virtual void VisitCfilm(inpKeyword&);
    virtual void VisitCflow(inpKeyword&);
    virtual void VisitCflux(inpKeyword&);
    virtual void VisitChangeFriction(inpKeyword&);
    virtual void VisitClearance(inpKeyword&);
    virtual void VisitCload(inpKeyword&);
    virtual void VisitCohesiveSection(inpKeyword&);
    virtual void VisitConnectorSection(inpKeyword&);
    virtual void VisitConnectorLoad(inpKeyword&);
    virtual void VisitConnectorMotion(inpKeyword&);
    virtual void VisitContactClearance(inpKeyword&);
    virtual void VisitContactControls(inpKeyword&);
    virtual void VisitContactFile(inpKeyword&);
    virtual void VisitContactInterference(inpKeyword&);
    virtual void VisitContactOutput(inpKeyword&);
    virtual void VisitContactPair(inpKeyword&);
    virtual void VisitContactPrint(inpKeyword&);
    virtual void VisitContactResponse(inpKeyword&);
    virtual void VisitContourIntegral(inpKeyword&);
    virtual void VisitCoSimulationRegion(inpKeyword&);
    virtual void VisitCoupling(inpKeyword&);
    virtual void VisitCradiate(inpKeyword&);
    virtual void VisitCreepStrainRateControl(inpKeyword&);
    virtual void VisitDAddedMass(inpKeyword&);
    virtual void VisitDashpot(inpKeyword&);
    virtual void VisitDecharge(inpKeyword&);
    virtual void VisitDecurrent(inpKeyword&);
    virtual void VisitDesignShapeVariation(inpKeyword&);
    virtual void VisitDflow(inpKeyword&);
    virtual void VisitDflux(inpKeyword&);
    virtual void VisitDistributingCoupling(inpKeyword&);
    virtual void VisitDistribution(inpKeyword&);
    virtual void VisitDload(inpKeyword&);
    virtual void VisitDsload(inpKeyword&);
    virtual void VisitDragChain(inpKeyword&);
    virtual void VisitElementMatrixOutput(inpKeyword&);
    virtual void VisitElementOutput(inpKeyword&);
    virtual void VisitElementResponse(inpKeyword&);
    virtual void VisitElFile(inpKeyword&);
    virtual void VisitElHistory(inpKeyword&);
    virtual void VisitElPrint(inpKeyword&);
    virtual void VisitEmbeddedElement(inpKeyword&);
    virtual void VisitEnergyFile(inpKeyword&);
    virtual void VisitEnergyHistory(inpKeyword&);
    virtual void VisitEnergyOutput(inpKeyword&);
    virtual void VisitEnergyPrint(inpKeyword&);
    virtual void VisitEnrichment(inpKeyword&);
    virtual void VisitEnrichmentActivation(inpKeyword&);
    virtual void VisitEpjoint(inpKeyword&);
    virtual void VisitEquation(inpKeyword&);
    virtual void VisitEulerianMeshMotion(inpKeyword&);
    virtual void VisitEulerianSection(inpKeyword&);
    virtual void VisitExtremeElementValue(inpKeyword&);
    virtual void VisitExtremeNodeValue(inpKeyword&);
    virtual void VisitFailureCriteria(inpKeyword&);
    virtual void VisitFastener(inpKeyword&);
    virtual void VisitField(inpKeyword&);
    virtual void VisitFilm(inpKeyword&);
    virtual void VisitFixedMassScaling(inpKeyword&);
    virtual void VisitFlow(inpKeyword&);
    virtual void VisitFluidCavity(inpKeyword&);
    virtual void VisitFluidExchange(inpKeyword&);
    virtual void VisitFluidFlux(inpKeyword&);
    virtual void VisitFluidInflator(inpKeyword&);
    virtual void VisitFluidLink(inpKeyword&);
    virtual void VisitFluidProperty(inpKeyword&);
    virtual void VisitFoundation(inpKeyword&);
    virtual void VisitFractureCriterion(inpKeyword&);
    virtual void VisitFrameSection(inpKeyword&);
    virtual void VisitFrequency(inpKeyword&);
    virtual void VisitGap(inpKeyword&);
    virtual void VisitGasketSection(inpKeyword&);
    virtual void VisitHeatCap(inpKeyword&);
    virtual void VisitImpedance(inpKeyword&);
    virtual void VisitImperfection(inpKeyword&);
    virtual void VisitImport(inpKeyword&);
    virtual void VisitImportElset(inpKeyword&);
    virtual void VisitImportNset(inpKeyword&);
    virtual void VisitIncidentWaveInteraction(inpKeyword&);
    virtual void VisitInitialConditions(inpKeyword&);
    virtual void VisitIntegratedOutputSection(inpKeyword&);
    virtual void VisitIntegratedOutput(inpKeyword&);
    virtual void VisitInterface(inpKeyword&);
    virtual void VisitIts(inpKeyword&);
    virtual void VisitJoint(inpKeyword&);
    virtual void VisitKinematicCoupling(inpKeyword&);
    virtual void VisitMass(inpKeyword&);
    virtual void VisitMassFlowRate(inpKeyword&);
    virtual void VisitMatrixInput(inpKeyword&);
    virtual void VisitMembraneSection(inpKeyword&);
    virtual void VisitModelChange(inpKeyword&);
    virtual void VisitMonitor(inpKeyword&);
    virtual void VisitMotion(inpKeyword&);
    virtual void VisitMpc(inpKeyword&);
    virtual void VisitNodalThickness(inpKeyword&);
    virtual void VisitNodalEnergyRate(inpKeyword&);
    virtual void VisitNodeFile(inpKeyword&);
    virtual void VisitNodeHistory(inpKeyword&);
    virtual void VisitNodeOutput(inpKeyword&);
    virtual void VisitNodePrint(inpKeyword&);
    virtual void VisitNodeResponse(inpKeyword&);
    virtual void VisitNonStructuralMass(inpKeyword&);
    virtual void VisitNormal(inpKeyword&);
    virtual void VisitOrientation(inpKeyword&);
    virtual void VisitParameterShapeVariation(inpKeyword&);
    virtual void VisitPipeSoilInteraction(inpKeyword&);
    virtual void VisitPreTensionSection(inpKeyword&);
    virtual void VisitPressurePenetration(inpKeyword&);
    virtual void VisitPressureStress(inpKeyword&);
    virtual void VisitPrestressHold(inpKeyword&);
    virtual void VisitRadiate(inpKeyword&);
    virtual void VisitRadiationFile(inpKeyword&);
    virtual void VisitRadiationOutput(inpKeyword&);
    virtual void VisitRadiationPrint(inpKeyword&);
    virtual void VisitRadiationViewfactor(inpKeyword&);
    virtual void VisitRebar(inpKeyword&);
    virtual void VisitRelease(inpKeyword&);
    virtual void VisitRetainedNodalDofs(inpKeyword&);
    virtual void VisitRigidBody(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
    virtual void VisitRotaryInertia(inpKeyword&);
    virtual void VisitSectionFile(inpKeyword&);
    virtual void VisitSectionPrint(inpKeyword&);
    virtual void VisitShellGeneralSection(inpKeyword&);
    virtual void VisitShellSection(inpKeyword&);
    virtual void VisitSlideLine(inpKeyword&);
    virtual void VisitSlidePlane(inpKeyword&);
    virtual void VisitSload(inpKeyword&);
    virtual void VisitSolidSection(inpKeyword&);
    virtual void VisitSorProperties(inpKeyword&);
    virtual void VisitSpatialDistribution(inpKeyword&);
    virtual void VisitSpotWeld(inpKeyword&);
    virtual void VisitSpring(inpKeyword&);
    virtual void VisitStatic(inpKeyword&);
    virtual void VisitSteadyStateCriteria(inpKeyword&);
    virtual void VisitSteadyStateDetection(inpKeyword&);
    virtual void VisitSubcycling(inpKeyword&);
    virtual void VisitSubmodel(inpKeyword&);
    virtual void VisitSuperProperty(inpKeyword&);
    virtual void VisitSurface(inpKeyword&);
    virtual void VisitSurfaceDefinition(inpKeyword&);
    virtual void VisitSurfaceFlaw(inpKeyword&);
    virtual void VisitSurfaceSection(inpKeyword&);
    virtual void VisitTie(inpKeyword&);
    virtual void VisitTemperature(inpKeyword&);
    virtual void VisitTracerParticle(inpKeyword&);
    virtual void VisitTransform(inpKeyword&);
    virtual void VisitTransportVelocity(inpKeyword&);
    virtual void VisitUelProperty(inpKeyword&);
    virtual void VisitVariableMassScaling(inpKeyword&);

    // Members

    inpMSetMap nsets; // 176, 22
    inpMSetMap elsets; // 224, 28
    inpMIdMap  nodeMap; // 272, 34
    inpMIdMap  elemMap; // 312, 39

    const inpModelParameters& _modelParams;// 360, 45
};

#endif /* inpVisitor_h */