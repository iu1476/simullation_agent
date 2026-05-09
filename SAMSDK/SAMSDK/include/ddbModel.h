/* -*- mode: c++ -*- */
#ifndef ddbModel_h
#define ddbModel_h
//
// Includes
//

//
// Begin local includes
//
#include <cowListInt.h>
#include <cowListDouble.h>
#include <ddbStateVariableEnums.h>
#include <odiKModel.h>
#include <odiKModelShortcut.h>
#include <ddrModelShortcut.h>
#include <kcnCSymConst.h>
/*todo
#include <ddbFilmConditionProp.h>
#include <ddbAcousticImpedanceProp.h>
*/
#include <ddbPartContainer.h>
#include <ddbDatumCsys.h>
#include <ddbDatumContainer.h>
#include <ddbSet.h>
#include <ddbComponentArg.h>
#include <gslDot.h>
#include <gslModelSegment.h>
/* todo
#include <ddbFieldOutputRequest.h>
#include <ddbHistoryOutputRequest.h>
#include <ddbStdContactControls.h>
#include <ddbExpContactControls.h>
#include <ddbStdInitialization.h>
*/

#include <kamCAmplitudeShortcut.h>
#include <kbpCBeamProfileContainerSC.h>
#include <kmaCMaterialShortcut.h>
#include <kmaCMaterialContainerShortcut.h>
#include <kseCSectionShortcut.h>

// Hack -- should be ddb type
#include <bdoTypes.h>

//
// Forward Declarations
//
class ddbContactControls;
class ddbContactInitialization;
class ddbNodeData;
class ddbNodeArg;
class ddbDdbStep;
class ddbPart;
class ddbPartInstance;
class ddbAssembly;
class ddbAssemblyContainer;
class ddbMesh;
class ddbNode;
class ddbDdbStepContainer;
class ddbModelSectorDefinition;
class ddbConstraint;
class ddbRigidBody;
class ddbTie;
class ddbCoupling;
class ddbShellSolidCoupling;
class ddbDisplayBody;
class ddbConstraintContainer;
class ddbScalarLoad;
class ddbDistributedLoad;
class ddbTraction;
class ddbVectorLoad;
typedef ddbScalarLoad ddbBodyCharge;
typedef ddbScalarLoad ddbBodyCurrent;
class ddbBodyForce;
typedef ddbDistributedLoad ddbBodyConcentrationFlux;
typedef ddbDistributedLoad ddbBodyHeatFlux;
class ddbBoltLoad;
typedef ddbScalarLoad ddbConcentratedCharge;
typedef ddbScalarLoad ddbConcentratedConcentrationFlux;
typedef ddbScalarLoad ddbConcentratedCurrent;
class ddbConcentratedForce;
class ddbConcentratedHeatFlux;
typedef ddbScalarLoad ddbConcentratedPoreFluid;
typedef ddbVectorLoad ddbPEGLoad;
typedef ddbVectorLoad ddbGravity;
typedef ddbScalarLoad ddbHydroFluidFlow;
typedef ddbScalarLoad ddbInwardVolAccel;
class ddbLineLoad;
class ddbMoment;
class ddbPipePressure;
class ddbPressure;
typedef ddbTraction ddbSurfaceTraction;
class ddbConnectorLoad;
typedef ddbScalarLoad ddbSurfaceCharge;
typedef ddbScalarLoad ddbSurfaceCurrent;
typedef ddbScalarLoad ddbSurfaceConcentrationFlux;
typedef ddbDistributedLoad ddbSurfaceHeatFlux;
typedef ddbDistributedLoad ddbSurfacePoreFluid;
class ddbRotationalBodyForce;
class ddbConnectorForce;
class ddbConnectorMoment;
class ddbInertiaRelief;
class ddbLoadContainer;
class ddbLoad;
//class ddbExpContactControls;
//class ddbStdContactControls;
class ddbContactControlsContainer;
class ddbContactInitContainer;

class ddbDistributedBC;
class ddbAcousticPressureBC;
typedef ddbDistributedBC ddbConcentrationBC;
class ddbDisplacementBC;
class ddbVelocityBC;
class ddbAccelerationBC;
class ddbElectricPotentialBC;
typedef ddbDistributedBC ddbMassFlowBC;
typedef ddbDistributedBC ddbPorePressureBC;
typedef ddbDistributedBC ddbFluidCavityPressureBC;
class ddbTemperatureBC;
class ddbTypeBC;
class ddbConnectorBC;
class ddbConnDisplacementBC;
typedef ddbConnectorBC ddbConnAccelerationBC;
typedef ddbConnectorBC ddbConnVelocityBC;
class ddbSubmodelBC;
class ddbBC;
class ddbBCContainer;
class ddbDispAdptMeshCons;
class ddbAdptMeshCons;
class ddbAdptMeshConsCont;
struct ddbEquationTerm;
COWLIST_DECL(ddbEquationTerm, ddbEquationTermList);
struct ddbRegionPairStruct;
COWLIST_DECL(ddbRegionPairStruct, ddbRegionPairList);
struct ddbContactPropertyAssignmentStruct;
COWLIST_DECL(ddbContactPropertyAssignmentStruct, ddbContactPropertyAssignmentList);
struct ddbSurfaceThicknessAssignmentStruct;
COWLIST_DECL(ddbSurfaceThicknessAssignmentStruct, ddbSurfaceThicknessAssignmentList);
class ddbEquation;
class ddbElementArg;
template <class A> class cowList;
typedef cowList<ddbElementArg> ddbElementArgList;
class omuPrimEnumBase;
class kcoCDdbDisplayBody;
class kloCLoad;
class kloCPressure;
class kloCSurfaceTraction;
class kloCPipePressure;
class kloCLineLoad;
class kloCBoltLoad;
class kbcCBC;
class kprCAdptMeshCons;
class kamCAmplitude;
class kamCPsdDefinition;
class kamCSpectrum;
class kinCContactControls;
class kinCExpContactControls;
class kinCStdContactControls;
class kinCContactInitialization;
class kinCStdInitialization;

class ddbAcousticImpedance;
class ddbActuatorSensor;
class ddbActuatorSensorProp;
class ddbCavityRadiation;
class ddbContactProperty;
class ddbIncidentWave;
class ddbIncidentWaveProperty;
class ddbElasticFoundation;
class ddbFilmCondition;
class ddbRadiationToAmbient;
class ddbConcRadiation;
class ddbSelfContactExp;
class ddbSelfContact;
typedef ddbSelfContact ddbSelfContactStd;
class ddbSurfaceToSurfaceContactExp;
class ddbSurfaceToSurfaceContactStd;
class ddbContactExp;
class ddbInteraction;
class ddbInteractionProperty;
class ddbInteractionContainer;
class ddbIPContainer;
class ddbFieldOutputRequestContainer;
class ddbHistoryOutputRequestContainer;

class ddbGeneralFieldBase;
typedef ddbGeneralFieldBase ddbTemperature;
class ddbPredefinedFieldContainer;
class ddbPredefinedField;
class ddbVelocity;

class ddbAdaptiveMeshControl;
class ddbAdaptiveMeshControlCont;
class ddbTimePoint;
class ddbTimePointCont;

class kprCAnalysisStep;
class kprCStepContainer;

class shpArsDataHolder;

//
// Class definition
//

class ddbModel
{
public:
	ddbModel(const odiKModelShortcut& shortcut,
		const ddrModelShortcut& msc);

	ddbAssembly  rootAssembly() const;
	ddbAssembly  assembly(const QString& assemblyName) const;
	ddbPart      part(const QString& partName) const;
	ddbMesh      mesh(int  meshIndex) const;

	// HACK: should use ddb enums
	ddbPart Part(const QString& name,
		bdoSpace space = bdo_3D_Space,
		bdoAnalysis type = bdo_DeformableBody_Analysis);

	odiKModelShortcut  ModelShortcut() const { return  shortcut; }

	ddbPartInstance  PartInstanceFromNodesAndElements(
		const QString& newPartInstanceName,
		ddbNodeArg& nodes,
		ddbElementArgList& elements,
		cowListFloat  transform = cowListFloat(),
		bdoSpace space = bdo_3D_Space,
		bdoAnalysis type = bdo_DeformableBody_Analysis);

	ddbPartInstance  PartInstanceFromPart(
		const QString& existingPartName,
		const QString& newPartInstanceName,
		int  newMeshIndex,
		cowListFloat  transform = cowListFloat());

	ddbPartInstance  PartInstanceFromPart(
		const QString& existingPartName,
		const QString& newPartInstanceName,
		ddbNodeArg& nodes,
		ddbElementArgList& elements,
		cowListFloat  transform = cowListFloat());

	ddbPart  PartFromNodesAndElements(
		const QString& newPartName,
		ddbNodeArg& nodes,
		ddbElementArgList& elements,
		int& newMeshIndex,
		bdoSpace space = bdo_3D_Space,
		bdoAnalysis type = bdo_DeformableBody_Analysis);

	ddbPartInstance partInstance(const QString& partInstanceName) const;

	ddbDdbStep step(const QString&) const;
	ddbDdbStepContainer step() const;

	// Create a DdbStep, either general or perturbation, depending
	// on the procedureType.
	ddbDdbStep Step(
		int stepId,
		const QString& stepName,
		const QString& description,
		ddbProcedureTypeEnumeration procedureType,
		float stepTime,
		bool nlgeom = false,
		const QString& previousStep = "");

	ddbDdbStep SubstructureGenerateStep(
		int stepId,
		const QString& stepName,
		const QString& description,
		float stepTime,
		const QString& previousStep = "");

	ddbDdbStep GeneralStep(
		int stepId,
		const QString& stepName,
		const QString& description,
		ddbProcedureTypeEnumeration procedureType,
		float stepTime,
		bool nlgeom = false,
		const QString& previousStep = "");

	ddbDdbStep PerturbationStep(
		int stepId,
		const QString& stepName,
		const QString& description,
		ddbProcedureTypeEnumeration procedureType,
		float stepTime = 0.0,
		const QString& previousStep = "");

	// This constructor used by ABAQUS for Catia (AFC)
	ddbDdbStep Step(int stepId,
		const QString& stepName,
		const QString& description,
		kprCAnalysisStep& stp,
		const QString& previousStep = "");

	QString initialStepName() const;

	// Based on odiKModel data members these could provide misleading values
	int numAssembly() const;
	int numAssemblyInstances() const;
	int numPartInstances() const;
	int numParts() const;
	int numMeshes() const;
	int numMaterials() const;
	int numSections() const;
	int numBeamProfiles() const;
	int numSteps() const;
	int numConnectors() const;

	double averageElementLength() const;
	void setAverageElementLength(double& AvElLn);

	void getdofVector(cowListInt& DOfVec);
	void setdofVector(cowListInt& DOfVec);

	ddbAssemblyContainer  assembly() const;
	ddbPartContainer part() const;
	kmaCMaterialContainerShortcut material() const;
	kbpCBeamProfileContainerShortcut beamProfile() const;

	const ddbModelSectorDefinition modelSectorDefinition() const;
	const ddbModelSectorDefinition modelSectorForCyclicSymmetry() const;

	void DefineCyclicSymmetry(calCSymmetryTypeEnm symType,
		const g3dVector& ptA,
		const g3dVector& ptB,
		int numSectors);

	void DefineCyclicSymmetry(const cowListFloat& ptA,
		const cowListFloat& ptB,
		int numSectors);

	void setCyclicSymmTieConstraints(const cowListString& tieConstraintNames);

	bool hasCyclicSymmetry(const QString& tieConstraintName) const;

	bool HasSectorDefinition() const;

	kmaCMaterialShortcut Material(const QString&);
	kmaCMaterialShortcut material(const QString&) const;

	ddbDatumCsys DatumCsys(const QString& name,
		const gslVector& xAxis,
		const gslVector& yAxis,
		const gslVector& zAxix,
		dtuDatumCsysType type = dtu_CARTESIAN,
		const gslPoint& origin = gslPoint());

	ddbDatumCsys DatumCsys(const QString& name,
		const ddbDatumCsys& objectToCopy);
	void DeleteDatumCsys(const QString& name);

	ddbDatumCsys DatumCsys3Nodes(const QString& name,
		int instance1,
		int instance2,
		int instance3,
		int node1,
		int node2,
		int node3,
		dtuDatumCsysType type,
		bool nodesOnCircle);

	ddbDatumCsys DatumCsys6dofNode(const QString& name,
		int instanceID,
		int nodeLabel,
		dtuDatumCsysType);

	ddbDatumCsys DatumCsys(const QString&,
		int, float, // additional rotation
		float, float, float, // origin
		float, float, float, // records 4-6 from sldb vol3
		float, float, float, // records 7-9 from sldb vol3
		dtuDatumCsysType type = dtu_CARTESIAN,
		bool zrect = false);

	ddbDatumCsys DatumCsys(const QString&,
		float, float, float, // coordinates for origin
		float, float, float, // records 4-6 from sldb vol3
		float, float, float, // records 7-9 from sldb vol3
		dtuDatumCsysType type = dtu_CARTESIAN,
		bool zrect = false);

	ddbDatum datum(const int&) const;
	ddbDatum datum(const QString&) const;
	ddbDatumContainer datum() const;
	QString datumNameFromID(const int& datumId) const;

	kseCSectionShortcut section(const QString&) const;

	ddbEquation Equation(const QString& name,
		const ddbEquationTermList& terms);

	ddbRigidBody RigidBody(const QString& name,
		ddbSet refPointRegion,
		ddbSet bodyRegion = ddbSet(),
		ddbSet tieRegion = ddbSet(),
		ddbSet pinRegion = ddbSet(),
		ddbSet surfaceRegion = ddbSet(),
		bool refPointAtCOM = false,
		bool isothermal = false);

	ddbDisplayBody DisplayBody(const QString& name,
		const QString& instanceName,
		int node1Label = -1,
		const QString& node1InstanceName = QString(),
		int node2Label = -1,
		const QString& node2InstanceName = QString(),
		int node3Label = -1,
		const QString& node3InstanceName = QString());

	ddbTie Tie(const QString& name,
		ddbSet master,
		ddbSet slave,
		bool adjust,
		const QString& ptMethodEnmValue,
		//kcoCPosToleranceEnm ptmethod = kcoCPOSTOLERANCE_COMPUTED,
		double positionTolerance,
		bool tieRotations,
		const QString& crmethodEnmValue,
		//kcoCConstraintRatioEnm crmethod,
		double constraintRatio,
		const QString& constraintEnforcement,
		bool thickness,
		ddbSet tiedNset,
		bool cyclicSymmetry,
		int numPairings,
		int lengthTable,
		cowListInt& jPairOffsets,
		cowListInt& jPairNodesAndPart);

	ddbCoupling Coupling(const QString& name,
		const ddbSet& surface,
		const ddbSet& refPoint,
		const QString& ctypeEnmValue,
		//kcoCCouplingTypeEnm ctype,
		double influenceRadius,
		dtmCDatumRef localCsysRef,
		bool u1,
		bool u2,
		bool u3,
		bool ur1,
		bool ur2,
		bool ur3,
		const QString& wmEnmValue,
		//kcoCWeightingMethodEnm wm = kcoCUNIFORM,
		ddbSet couplingNodes);

	ddbShellSolidCoupling ShellSolidCoupling(const QString& name,
		const ddbSet& solidSurface,
		const ddbSet& shellSurface,
		double rInflDist,
		double rPosTol,
		int numPairings,
		int lengthTable,
		cowListInt& jPairOffsets,
		cowListInt& jPairNodesAndPart);

	ddbConstraint constraints(const QString& name) const;
	ddbConstraintContainer constraints() const;
	int numConstraints() const;

	QString modelTitle() const;
	void setModelTitle(const QString& modelTitle);

	double absoluteZero() const;
	void setAbsoluteZero(double az);

	double stefanBoltzmann() const;
	void setStefanBoltzmann(double sb);

	QString waveFormulation() const;
	void setWaveFormulation(const QString& wf);

	const QString& restartJob() const;
	void setRestartJob(const QString& rj);

	const QString& restartStep() const;
	void setRestartStep(const QString& rs);

	int restartIncrement() const;
	void setRestartIncrement(int ri);

	bool endRestartStep() const;
	void setEndRestartStep(bool ers);

	const QString& globalJob() const;
	void setGlobalJob(const QString& gj);

	bool shellToSolid() const;
	void setShellToSolid(bool sts);

	void setSolverInput(const QString& solverInput);
	QString solverInput() const;

	//Used by AFC to stream out warnings/errors to the input file before
	//the Heading keyword, so that the input file will not run
	void setTopLevelSolverInput(const QString& topLevelSolverInput);
	QString topLevelSolverInput() const;
	//

	void Print() const;

	bool operator== (ddbModel& rhs) const;
	bool operator!= (ddbModel& rhs) const;

	ddbBodyCharge BodyCharge(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbBodyConcentrationFlux BodyConcentrationFlux(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum dtype = kloCLoad::UNIFORM,
		const QString& amplName);

	ddbBodyCurrent BodyCurrent(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbBodyForce BodyForce(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum dtype = kloCLoad::UNIFORM,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName);

	ddbBodyHeatFlux BodyHeatFlux(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum dtype = kloCLoad::UNIFORM,
		const QString& amplName);

	ddbBoltLoad BoltLoad(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const ddbDatum& datumAxis,
		const QString& boltMethodEnmValue,
		//kloCBoltLoadMethodEnm boltMethod = kloCAPPLY_FORCE,
		const QString& amplName);

	ddbConcentratedCharge ConcentratedCharge(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbConcentratedConcentrationFlux ConcentratedConcentrationFlux(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbConcentratedCurrent ConcentratedCurrent(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbConcentratedForce ConcentratedForce(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName,
		bool follower = false,
		ddbDatumCsys lcsys = ddbDatumCsys());

	ddbConcentratedHeatFlux ConcentratedHeatFlux(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName,
		int dof = 11);

	ddbConcentratedPoreFluid ConcentratedPoreFluid(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbConnectorForce ConnectorForce(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName);

	ddbConnectorMoment ConnectorMoment(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName);

	ddbPEGLoad PEGLoad(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName);

	ddbGravity Gravity(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName);

	ddbHydroFluidFlow HydroFluidFlow(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbInertiaRelief InertiaRelief(const QString& name,
		const QString& createStepName,
		bool u1 = true,
		bool u2 = true,
		bool u3 = true,
		bool ur1 = true,
		bool ur2 = true,
		bool ur3 = true,
		cowListFloat refPoint = cowListFloat(),
		ddbDatumCsys lcsys = ddbDatumCsys());

	ddbInwardVolAccel InwardVolAccel(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbLineLoad LineLoad(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum distrib = kloCLoad::UNIFORM,
		const QString& systemEnmValue);
	//kloCLineLoad::SystemTypeEnum system = kloCLineLoad::GLOBAL);

	ddbMoment Moment(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg c1,
		ddbComponentArg c2,
		ddbComponentArg c3,
		const QString& amplName,
		bool follower,
		ddbDatumCsys  lcsys = ddbDatumCsys());

	ddbPipePressure PipePressure(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		double diameter,
		const QString& amplName,
		const QString& distEnmValue,
		//kloCPressure::PressureTypeEnum distribution = kloCPressure::UNIFORM,
		const QString& pipePressureSideEnmValue,
		//kloCPipePressure::PipePressureSideEnum side = kloCPipePressure::INTERNAL,
		const QString& pipeEndConditionEnmValue);
	//kloCPipePressure::PipeEndConditionEnum end = kloCPipePressure::CLOSED);

	ddbPipePressure PipePressure(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		double diameter,
		double hZero,
		double hReference,
		const QString& amplName,
		const QString& pipePressureSideEnmValue,
		//kloCPipePressure::PipePressureSideEnum side = kloCPipePressure::INTERNAL,
		const QString& pipeEndConditionEnmValue);
	//kloCPipePressure::PipeEndConditionEnum end = kloCPipePressure::CLOSED);

	ddbPressure Pressure(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName,
		const QString& dtypeEnmValue);
	//kloCPressure::PressureTypeEnum distribution = kloCPressure::UNIFORM);

	ddbPressure Pressure(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		double hZero,
		double hReference,
		const QString& dtypeEnmValue,
		const QString& amplName);

	ddbSurfaceTraction SurfaceTraction(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& dtypeEnmValue,
		const QString& surfTracEnmValue,
		const QString& amplName,
		gslModelSegment directionVector = gslModelSegment(gslDot(0.0, 0.0, 0.0), gslDot(0.0, 0.0, 0.0)));

	ddbRotationalBodyForce RotationalBodyForce(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName,
		bool centrifugal = false,
		bool rotaryAcceleration = false,
		gslPoint point1 = gslPoint(0.0, 0.0, 0.0),
		gslPoint point2 = gslPoint(0.0, 0.0, 0.0));

	ddbSurfaceCharge SurfaceCharge(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbSurfaceCurrent SurfaceCurrent(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& amplName);

	ddbSurfaceConcentrationFlux SurfaceConcentrationFlux(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum dtype = kloCLoad::UNIFORM,
		const QString& amplName);

	ddbSurfaceHeatFlux SurfaceHeatFlux(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum dist = kloCLoad::UNIFORM,
		const QString& amplName);

	ddbSurfacePoreFluid SurfacePoreFluid(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const ddbComponentArg& magnitude,
		const QString& dtypeEnmValue,
		//kloCLoad::DistribTypeEnum dist = kloCLoad::UNIFORM,
		const QString& amplName);

	//    ddbConnectorForce ConnectorForce( const QString& name,
	//				       const QString& createStepName,
	//				       const ddbSet& region,
	//				       double cf1 = DBL_MIN,
	//				       double cf2 = DBL_MIN,
	//				       double cf3 = DBL_MIN,
	//				       const QString& amplName = QString() );

	//    ddbConnectorForce ConnectorForce( const QString& name,
	//				       const QString& createStepName,
	//				       const ddbSet& region,
	//				       omi_complex cf1 = omi_complex(),
	//				       omi_complex cf2 = omi_complex(),
	//				       omi_complex cf3 = omi_complex(),
	//				       const QString& amplName = QString() );

	//    ddbConnectorMoment ConnectorMoment( const QString& name,
	//					 const QString& createStepName,
	//					 const ddbSet& region,
	//					 double cm1 = DBL_MIN,
	//					 double cm2 = DBL_MIN,
	//					 double cm3 = DBL_MIN,
	//					 const QString& amplName = QString() );

	//    ddbConnectorMoment ConnectorMoment( const QString& name,
	//					 const QString& createStepName,
	//					 const ddbSet& region,
	//					 omi_complex cm1 = omi_complex(),
	//					 omi_complex cm2 = omi_complex(),
	//					 omi_complex cm3 = omi_complex(),
	//					 const QString& amplName = QString() );

	ddbLoad load(const QString& name) const;
	ddbLoadContainer loads() const;
	int numLoads() const;

	kamCAmplitudeShortcut DecayAmplitude(const QString& name,
		double initial,
		double maximum,
		double start,
		double decayTime,
		const QString& timeEnmValue);
	//kamCAmplitude::TimeEnm timeSpan = kamCAmplitude::STEP );

	kamCAmplitudeShortcut ModulatedAmplitude(const QString& name,
		double initial,
		double magnitude,
		double start,
		double frequency1,
		double frequency2,
		const QString& timeEnmValue);
	//kamCAmplitude::TimeEnm timeSpan = kamCAmplitude::STEP );

	kamCAmplitudeShortcut TabularAmplitude(const QString& name,
		const cow2DArrayDouble& data,
		double smooth,
		const QString& timeEnmValue);
	//kamCAmplitude::TimeEnm timeSpan = kamCAmplitude::STEP );

	kamCAmplitudeShortcut PsdDefinition(const QString& name,
		const QString& typeEnmValue,
		//kamCPsdDefinition::PsdTypeEnm type = kamCPsdDefinition::FORCE,
		double g,
		double dbReference,
		bool user,
		cow2DArrayDouble data);

	kamCAmplitudeShortcut Spectrum(const QString& name,
		const QString& typeEnmValue,
		cow2DArrayDouble data,
		double g);

	kamCAmplitudeShortcut amplitude(const QString& name) const;
	kamCAmplitudeContainerShortcut amplitudes() const;
	int numAmplitude() const;
	/* todo
	ddbExpContactControls ExpContactControls(
		const QString& name,
		const QString& choiceEnmValue,
		int inc = INT_MAX,
		bool fastLocalTracking = true,
		double penaltyStiffness = 1.0,
		int warpCheckPeriod = 20,
		double warpCutOff = 20.0);

	ddbStdContactControls StdContactControls(
		const QString& name,
		const QString& tolEnmValue,
		const QString& onsetEnmValue,
		const QString& slideEnmValue,
		const QString& stblzEnmValue,
		const QString& zdampEnmValue,
		const QString& enfWithLagrMult,
		double absPenTol = DBL_MAX,
		double relPenTol = 0.001,
		bool autoTol = true,
		int maxchp = 0,
		double perrmx = 0.0,
		double slide = 0.0,
		double stiffness = 1.0,
		double uerrmx = 0.0,
		double dampFactor = 1.0,
		double dampCoef = 0.0,
		double tangFraction = 1.0,
		double eosFraction = 0.0,
		double zeroDamping = 0.0);

	ddbContactControls contactControl(const QString& name) const;
	ddbContactControlsContainer contactControls() const;
	int numContactControl() const;

	ddbStdInitialization StdInitialization(
		const QString& name,
		bool useInterferenceFit = false,
		double openingTolerance = DBL_MAX,
		double overclosureTolerance = DBL_MAX);

	ddbContactInitialization contactInitialization(const QString& name) const;
	ddbContactInitContainer contactInitializations() const;
	int numContactInitialization() const;
	*/
	ddbAcousticPressureBC AcousticPressureBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed);

	ddbConcentrationBC ConcentrationBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed);


	ddbDisplacementBC DisplacementBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg u1,
		ddbComponentArg u2,
		ddbComponentArg u3,
		ddbComponentArg ur1,
		ddbComponentArg ur2,
		ddbComponentArg ur3,
		bool fixed,
		const QString& amplName,
		const QString& dtypeEnmValue,
		int csys,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbVelocityBC VelocityBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg v1,
		ddbComponentArg v2,
		ddbComponentArg v3,
		ddbComponentArg vr1,
		ddbComponentArg vr2,
		ddbComponentArg vr3,
		const QString& amplName,
		const QString& dtypeEnmValue,
		int csys);

	ddbAccelerationBC AccelerationBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg a1,
		ddbComponentArg a2,
		ddbComponentArg a3,
		ddbComponentArg ar1,
		ddbComponentArg ar2,
		ddbComponentArg ar3,
		const QString& amplName,
		const QString& dtypeEnmValue,
		int csys);

	ddbDispAdptMeshCons DispAdptMeshCons(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg u1,
		ddbComponentArg u2,
		ddbComponentArg u3,
		ddbComponentArg ur1,
		ddbComponentArg ur2,
		ddbComponentArg ur3,
		bool fixed,
		const QString& amplName,
		const QString& mtypeEnmValue,
		int csys,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );


	ddbElectricPotentialBC ElectricPotentialBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed);



	ddbFluidCavityPressureBC FluidCavityPressureBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed);

	ddbPorePressureBC PorePressureBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed);

	ddbMassFlowBC MassFlowBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed);


	ddbTemperatureBC TemperatureBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg magnitude,
		//int dof,
		const QString& dtypeEnmValue,
		//kbcCBC::DistribTypeEnum dtype = kbcCBC::UNIFORM,
		const QString& amplName,
		bool fixed,
		cowListInt dofs = cowListInt());


	ddbTypeBC EncastreBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC PinnedBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC XsymmBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC YsymmBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC ZsymmBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC XasymmBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC YasymmBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );

	ddbTypeBC ZasymmBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE );


	ddbConnAccelerationBC ConnAccelerationBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg a1,
		ddbComponentArg a2,
		ddbComponentArg a3,
		ddbComponentArg ar1,
		ddbComponentArg ar2,
		ddbComponentArg ar3,
		const QString& amplName);

	ddbConnVelocityBC ConnVelocityBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg v1,
		ddbComponentArg v2,
		ddbComponentArg v3,
		ddbComponentArg vr1,
		ddbComponentArg vr2,
		ddbComponentArg vr3,
		const QString& amplName);

	ddbConnDisplacementBC ConnDisplacementBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		ddbComponentArg u1,
		ddbComponentArg u2,
		ddbComponentArg u3,
		ddbComponentArg ur1,
		ddbComponentArg ur2,
		ddbComponentArg ur3,
		bool fixed,
		const QString& amplName,
		const QString& buckleCaseEnmValue);
	//kbcCBucklingCaseEnm buckleCase = kbcCNOT_APPLICABLE);

	ddbSubmodelBC SubmodelBC(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		QString globalDrivingRegion = QString(),
		double shellThickness = 0.0,
		double absoluteExteriorTolerance = 0.0,
		double exteriorTolerance = 0.05,
		ddbDatumCsys localCsys = ddbDatumCsys(),
		cowListInt dof = cowListInt(),
		QString globalStep = QString(),
		int globalIncrement = 0,
		double centerZoneSize = 0.0,
		bool timeScale = false);

	ddbBC boundaryCondition(const QString& name) const;
	ddbBCContainer boundaryConditions() const;
	int numBoundaryCondition() const;

	ddbAdptMeshCons adaptiveMeshConstraint(const QString& name) const;
	ddbAdptMeshConsCont adaptiveMeshConstraints() const;
	int numAdaptiveMeshConstraints() const;
	/* todo
	ddbAcousticImpedance AcousticImpedance(const QString& name,
		const QString& createStepName, const ddbSet& surface,
		ddbAcousticImpedanceProp intProp,
		const QString& definition = "TABULAR",
		const QString& nonreflectingType = "PLANAR",
		double radius = 1.0, double semimajorAxis = 1.0,
		double eccentricity = 0.0,
		gslDot centerCoordinates = gslDot(0.0, 0.0, 0.0),
		gslModelSegment directionCosine =
		gslModelSegment(gslDot(0.0, 0.0, 0.0), gslDot(0.0, 0.0, 1.0)));

	ddbAcousticImpedanceProp AcousticImpedanceProp(const QString& name,
		QString tableType = "IMPEDANCE", bool frequencyDependency = false,
		const cow2DArrayDouble& table = cow2DArrayDouble(0, 0));
		*/
	ddbIncidentWave IncidentWave(const QString& name,
		const QString& createStepName, const ddbSet& sourcePoint,
		const ddbSet& standoffPoint, const ddbSet& surface,
		ddbIncidentWaveProperty intProp, const QString& amplitude,
		double referenceMagnitude = DBL_MAX,
		const QString& definition = "PRESSURE",
		gslModelSegment surfaceNormal =
		gslModelSegment(gslDot(0.0, 0.0, 0.0), gslDot(0.0, 0.0, 0.0)),
		double initialDepth = DBL_MAX);

	ddbIncidentWaveProperty IncidentWaveProperty(const QString& name,
		double soundSpeed = DBL_MAX, QString definition = "PLANAR",
		double specificHeatRatio = DBL_MAX, double fluidDensity = DBL_MAX,
		double gravity = DBL_MAX, double atmosphericPressure = DBL_MAX,
		bool waveEffects = true, double dragCoefficient = DBL_MAX,
		double dragExponent = 2.0,
		double chargeDensity = DBL_MAX, double chargeMass = DBL_MAX,
		double constantK1 = DBL_MAX, double constantK2 = DBL_MAX,
		double constantA = DBL_MAX, double constantB = DBL_MAX,
		double constantKc = DBL_MAX, double duration = DBL_MAX,
		int maximumSteps = 1500, double relativeStepControl = 1.0E-11,
		double absoluteStepControl = 1.0E-11, double stepControlExponent = 0.2,
		QString propagationModel = "ACOUSTIC", double genDecayA = 0.0,
		double genDecayB = 0.0, double genDecayC = 0.0);

	ddbActuatorSensor ActuatorSensor(const QString& name,
		const QString& createStepName,
		const ddbSet& point,
		const ddbInteractionProperty& intProp,
		int numCoordComponents,
		bool unsymm = false,
		int numSolutionDepVar = 0,
		QString userSubUel = "",
		QString dof = "",
		cowListDouble solutionDepVars = cowListDouble());

	ddbActuatorSensorProp ActuatorSensorProp(const QString& name,
		cowListDouble realProperties = cowListDouble(),
		cowListInt integerProperties = cowListInt());

	ddbCavityRadiation CavityRadiation(const QString& name,
		const QString& createStepName,
		const ddbLocalSetList& surfaces,
		cowListString surfaceEmissivities = cowListString(),
		double ambientTemp = 0.0,
		QString blocking = "BLOCKING_ALL",
		ddbLocalSetList blockingSurface = ddbLocalSetList(),
		double rangeOfView = 0.0,
		bool surfaceReflection = true,
		double viewfactorAccuracyTol = 0.05);

	// ddbContactExp ContactExp(const QString& name,
	// 	const QString& createStepName,
	// 	bool useAllStar = false,
	// 	ddbRegionPairList includedPairs = ddbRegionPairList(),
	// 	ddbRegionPairList excludedPairs = ddbRegionPairList(),
	// 	ddbContactPropertyAssignmentList contactPropertyAssignments = ddbContactPropertyAssignmentList(),
	// 	ddbSurfaceThicknessAssignmentList surfaceThicknessAssignments = ddbSurfaceThicknessAssignmentList());

	ddbContactProperty ContactProperty(const QString& name);

	ddbElasticFoundation ElasticFoundation(const QString& name,
		const QString& stepName,
		const ddbSet& surface,
		double stiffness);
	/* todo
	ddbFilmCondition FilmCondition(const QString& name,
		const QString& createStepName,
		const ddbSet& surface,
		const QString& definition,
		ddbFilmConditionProp intProp,
		double sinkTemperature,
		const QString& sinkAmplitude,
		double filmCoeff,
		const QString& filmCoeffAmp);

	ddbConcRadiation ConcRadiation(const QString& name,
		const QString& createStepName,
		const ddbSet& nodeSet,
		double associatedArea,
		double ambientTemperature,
		double emissivity,
		const QString& ambientTempAmpName);

	ddbFilmConditionProp FilmConditionProp(const QString& name,
		bool temperatureDependency = false,
		int dependencies = 0,
		cow2DArrayDouble property = cow2DArrayDouble(0, 0));

	ddbRadiationToAmbient RadiationToAmbient(const QString& name,
		const QString& createStepName,
		const ddbSet& surface,
		double ambientTemperature,
		const QString& amplName,
		double emissivity,
		const QString& radType);

	ddbSelfContactExp SelfContactExp(const QString& name,
		const QString& createStepName,
		const ddbSet& surface,
		const ddbInteractionProperty& ip,
		QString mechanicalConstraint = "KINEMATIC",
		const ddbExpContactControls& ec = ddbExpContactControls());

	ddbSelfContactStd SelfContactStd(const QString& name,
		const QString& createStepName,
		const ddbSet& surface,
		const ddbInteractionProperty& ip,
		const ddbStdContactControls& sc = ddbStdContactControls());

	ddbSurfaceToSurfaceContactExp SurfaceToSurfaceContactExp(const QString& name,
		const QString& createStepName,
		const ddbSet& master,
		const ddbSet& slave,
		const QString& sliding,
		const ddbInteractionProperty& ip,
		QString mechanicalConstraint = "KINEMATIC",
		QString weightingFactorType = "DEFAULT",
		double weightingFactor = 0.0,
		double initialClearance = DBL_MAX,
		const ddbSet& clearanceRegion = ddbSet(),
		const ddbExpContactControls& ec = ddbExpContactControls());

	ddbSurfaceToSurfaceContactStd SurfaceToSurfaceContactStd(const QString& name,
		const QString& createStepName,
		const ddbSet& master,
		const ddbSet& slave,
		const QString& sliding,
		const ddbInteractionProperty& ip,
		QString interference,
		double overclosure,
		QString directionType,
		cowListFloat direction,
		const QString& amplName,
		double smooth = 0.2,
		bool hcritDefault = true,
		double hcrit = 0.0,
		bool limitSlideLineDistance = false,
		double slideDistance = 0.0,
		double extensionZone = 0.1,
		QString adjustMethod = "NONE",
		double adjustTolerance = 0.0,
		ddbSet adjustSet = ddbSet(),
		QString enforcement = "NODE_TO_SURFACE",
		bool thickness = false,
		double initialClearance = DBL_MAX,
		const ddbSet& clearanceRegion = ddbSet(),
		const ddbStdContactControls& sc = ddbStdContactControls(),
		bool tied = false,
		const QString& geometricCorrection = QString());


	ddbInteraction interaction(const QString& name) const;
	ddbInteractionContainer interactions() const;
	int numInteractions() const;

	ddbInteractionProperty interactionProperty(const QString& name) const;
	ddbIPContainer interactionProperties() const;
	int numInteractionProperties() const;

	ddbFieldOutputRequest FieldOutputRequest(const QString& name,
		const QString& stepName,
		ddbSet region = ddbSet(),
		cowListString variables = cowListString(),
		cowListString interactions = cowListString(),
		QString boltLoad = QString(),
		QString frequencyType = QString(),
		int freq = 1,
		cowListInt modes = cowListInt(),
		double timeInterval = DBL_MIN,
		int numIntervals = 20,
		bool timeMarks = false,
		cowListInt sectionPoints = cowListInt(),
		QString rebar = QString(),
		bool directions = true);

	ddbFieldOutputRequest fieldOutputRequest(const QString& name) const;
	ddbFieldOutputRequestContainer fieldOutputRequests() const;
	int numFieldOutputRequests() const;

	ddbHistoryOutputRequest HistoryOutputRequest(const QString& name,
		const QString& createStepName,
		ddbSet region = ddbSet(),
		cowListString variables = cowListString(),
		cowListString interactions = cowListString(),
		cowListString connectors = cowListString(),
		QString boltLoad = QString(),
		QString contourIntegral = QString(),
		cowListString springs = cowListString(),
		QString frequencyType = QString(),
		int freq = 1,
		cowListInt modes = cowListInt(),
		double timeInterval = DBL_MIN,
		int numIntervals = 20,
		cowListInt sectionPoints = cowListInt(),
		const QString rebar = QString(),
		const int numberOfContours = 0,
		const QString contourType = QString(),
		const QString kFactorDirection = QString());

	ddbHistoryOutputRequest historyOutputRequest(const QString& name) const;
	ddbHistoryOutputRequestContainer historyOutputRequests() const;
	int numHistoryOutputRequests() const;
	*/
	ddbTemperature Temperature(const QString& name,
		const QString& createStepName,
		const ddbSet& region,
		QString distribution = "UNIFORM",
		QString crossSectionDistribution = "CONSTANT_OVER_SECTION",
		const QString& amplName = QString(),
		QString fileName = "",
		int beginStep = -2,
		int beginIncrement = -2,
		int endStep = -1,
		int endIncrement = -1,
		bool midside = true,
		cowListDouble magnitudes = cowListDouble());

	ddbVelocity Velocity(const QString& name,
		const QString& initialStepName,
		const ddbSet& region,
		double velocity1 = 0.0,
		double velocity2 = 0.0,
		double velocity3 = 0.0,
		double omega = 0.0,
		const gslPoint& axisBegin = gslPoint(),
		const gslPoint& axisEnd = gslPoint());

	ddbPredefinedField field(const QString& name) const;
	ddbPredefinedFieldContainer fields() const;
	int numFields() const;

	ddbAdaptiveMeshControl AdaptiveMeshControl(const QString& name,
		QString remapping = "SECOND_ORDER_ADVECTION",
		QString smoothingAlgorithm = "GEOMETRY_ENHANCED",
		QString smoothingPriority = "UNIFORM",
		double initialFeatureAngle = 30.0,
		double transitionFeatureAngle = 30.0,
		QString momentumAdvection = "ELEMENT_CENTER_PROJECTION",
		QString meshingPredictor = "CURRENT",
		double curvatureRefinement = 1.0,
		double volumetricSmoothingWeight = 1.0,
		double laplacianSmoothingWeight = 0.0,
		double equipotentialSmoothingWeight = 0.0,
		double meshConstraintAngle = 60.0);

	ddbAdaptiveMeshControl adaptiveMeshControl(const QString& name) const;
	ddbAdaptiveMeshControlCont adaptiveMeshControls() const;
	int numAdaptiveMeshControls() const;

	ddbTimePoint TimePoint(const QString& name,
		cow2DArrayDouble data);

	ddbTimePoint timePoint(const QString& name) const;
	ddbTimePointCont timePoints() const;
	int numTimePoints() const;

	const kcoCDdbDisplayBody* partInstanceIsDisplayBody(const QString& partInstName) const;
	int numberAnalysisNodes() const; // For student edition model size limit

	shpArsDataHolder getArsDataHolder(int meshIndex, int classIndex, int elemIndex) const;
	bool isAnalyticSurfaceExtrudeType(int meshIndex, int classIndex, int elemIndex) const;

	bool operator== (odiKModel& rhs) const;
	bool operator!= (odiKModel& rhs) const;

	odiKModelShortcut Shortcut() const { return shortcut; }
	ddrModelShortcut DdrShortcut() const { return msc; }

private:
	void SetEnum(const QString& enumName,
		omuPrimEnumBase& enm,
		const QString& typeFound);
	void SetInitialStep(kprCStepContainer& stepContainer);
	odiKModelShortcut shortcut; // 0, 0
	ddrModelShortcut msc; // 32, 4
};

// Define class handler
COWCOW_DECL(ddbModel);

#endif // ddbModel_h