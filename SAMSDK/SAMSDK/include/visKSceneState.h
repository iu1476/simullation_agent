/* -*- mode: c++ -*- */
#ifndef visKSceneState_h
#define visKSceneState_h

//
// Begin Local includes
//

#include <visCEnums.h>
#include <anmCEnums.h>
#include <odmVariable.h>
#include <bmgCutKey.h>
#include <odpCEnums.h>
#include <ddbStep.h>
#include <odmVectorSetContainer.h>
#include <odmFreeBodyDataMap.h>
#include <omuPrimStrDictionary.h>
#include <odiCEnums.h>
#include <dsrKBeamFeatureData.h>

#include <visKStateVariable.h>
#include <visKSceneManager.h>
#include <utlBtreeString2Ptr.h>
#include <utlBtreeString2Int.h>
#include <gruProfileData.h>

#define visKXFEM_CUT_NAME "Crack_PHILSM"
//
// SECTION: Forward declarations
//
class visCPlotModeCTX;
class visCContourCTX;
class visCSymbolCTX;
class odpCBasicOptionsCTX;
class odpCDeformedMagCTX;
class omuArguments;
class visKSceneControl;
class visKDisplayGroupInstanceCat;
class visKTransformData;
class visKConstraintData;
class odmModel;
class odbOdb;
class dgbKDisplayGroup;
class dtuNodesPackage;
class bmgCutField;
class bmgCut;
class bmeFEMListSet;
class odmBC;
class odmDataSet;
class odmDataSetRange;
class odmScalarSet;
class odmStatusSet;
class odmVectorSetRange;

struct dtuNodesCoordPackage;
struct dtu6dofNodeCoord;

//
// SECTION: Class definition
//

class visKSceneState
{
public:
	visKSceneState(visKSceneControl* ctrl, odmModel* model);
	visKSceneState(visKSceneControl* ctrl, const visKSceneState& state);

	~visKSceneState();

public:
	void Initialize();
	// Inline queries
	const visKSceneControl* Control() const { return m_control; }
	visKSceneControl* GetSceneControl() { return m_control; }
	bool GetDgRefresh() const { return m_dgRefresh; }
	bool CurrentStepFrameUserDefined() const { return m_currentStepFrameUserDefined; }

	const odmVariableRef& PrimaryVariableRef() const { return m_primaryStateVar.ConstRef(); }
	const odmVariableRef& DeformedVariableRef() const { return m_deformedStateVar.ConstRef(); }
	const odmVariableRef& OrientVariableRef() const { return m_orientStateVar.ConstRef(); }
	const odmVariableRef& ConnectorVariableRef() const { return m_connectorStateVar.ConstRef(); }
	const odmVariableRef& NodalForceVariableRef() const { return m_nodalForceStateVar.ConstRef(); }
	const odmVariableRef& StressVariableRef() const { return m_stressStateVar.ConstRef(); }
	const odmVariableRef& HeatFluxVariableRef() const { return m_heatFluxStateVar.ConstRef(); }
	const odmVariableRef& SectionForceVariableRef() const { return m_sectionForceStateVar.ConstRef(); }
	const odmVariableRef& SectionMomentVariableRef() const { return m_sectionMomentStateVar.ConstRef(); }
	const odmVariableRef& ProbeVariableRef() const { return m_probeStateVar.ConstRef(); }
	const odmVariableRef& SymbolVariableRef() const { return m_symbolStateVar.ConstRef(); }
	bool IsIsocutVariableValid(const QString& cutName) const;
	const utlBtreeString2Ptr& CutVarMap() const { return m_cutVarMap; }
	const odmVariableRef& StatusVariableRef() const { return m_statusStateVar.ConstRef(); }
	const odmRegionKeyRef& RegionKeyRef() const { return m_regionKeyRef; }
	const odmVariable& PrimaryVariable() const { return *m_primaryStateVar.ConstRef().ConstVariable(); }
	const odmVariable& DeformedVariable() const { return *m_deformedStateVar.ConstRef().ConstVariable(); }
	const odmVariable& OrientVariable() const { return *m_orientStateVar.ConstRef().ConstVariable(); }
	const odmVariable& ConnectorVariable() const { return *m_connectorStateVar.ConstRef().ConstVariable(); }
	const odmVariable& NodalForceVariable() const { return *m_nodalForceStateVar.ConstRef().ConstVariable(); }
	const odmVariable& StressVariable() const { return *m_stressStateVar.ConstRef().ConstVariable(); }
	const odmVariable& HeatFluxVariable() const { return *m_heatFluxStateVar.ConstRef().ConstVariable(); }
	const odmVariable& SectionForceVariable() const { return *m_sectionForceStateVar.ConstRef().ConstVariable(); }
	const odmVariable& SectionMomentVariable() const { return *m_sectionMomentStateVar.ConstRef().ConstVariable(); }
	const odmVariable& ProbeVariable() const { return *m_probeStateVar.ConstRef().ConstVariable(); }
	const odmVariable& SymbolVariable() const { return *m_symbolStateVar.ConstRef().ConstVariable(); }
	const odmVariable* IsocutVariable(const QString& cutName) const;
	const odmVariable& StatusVariable() const { return *m_statusStateVar.ConstRef().ConstVariable(); }
	void StatusValues(float& min, float& max, bool& inside) const
	{
		m_statusStateVar.GetStatusValues(min, max, inside);
	}

	bool PrimaryVariableAvailable() const { return m_primaryStateVar.IsAvailable(); }
	bool ProbeVariableAvailable() const { return m_primaryStateVar.IsAvailable() && m_probeStateVar.IsAvailable(); }
	bool DeformedVariableAvailable() const { return m_deformedStateVar.IsAvailable(); }
	bool DeformedRequestedButUnset() const { return m_deformedRequestedButUnset; }
	bool OrientVariableAvailable() const { return m_orientStateVar.IsAvailable(); }
	bool ConnectorVariableAvailable() const { return m_connectorStateVar.IsAvailable(); }
	bool NodalForceVariableAvailable() const { return m_nodalForceStateVar.IsAvailable(); }
	bool StressVariableAvailable() const { return m_stressStateVar.IsAvailable(); }
	bool HeatFluxVariableAvailable() const { return m_heatFluxStateVar.IsAvailable(); }
	bool SectionForceVariableAvailable() const { return m_sectionForceStateVar.IsAvailable(); }
	bool SectionMomentVariableAvailable() const { return m_sectionMomentStateVar.IsAvailable(); }
	bool SymbolVariableAvailable() const { return m_symbolStateVar.IsAvailable(); }
	bool AnyDeformedVariableAvailable() const { return m_anyDeformedVariableAvailable; }

	const odmVectorSetRange& DeformedCoordRange() const { return m_deformedCoordRange; }

	odmModel* getOdmModel() { return m_odmModel; }
	const odmModel* constGetOdmModel() const { return m_odmModel; }
	bool ProcessedDeformedCoordRange() const { return m_deformedCoordRange.isProcessed(); }

	//XFEM interfaces
	const odmVariableRef& XfemVariableRef() const { return m_xfemStateVar.ConstRef(); }
	bool XfemVariableAvailable() const { return m_xfemStateVar.IsAvailable(); }
	const odmVariable& XfemVariable() const { return *m_xfemStateVar.ConstRef().ConstVariable(); }
	const odmDataSet* constGetXfemDefs(const odmInstance& partInstance, odmXfemTypeEnm xfemTyp) const;
	const odmDataSet* constGetPrimVarXFEMds(const odmInstance& partInstanceSC, odmXfemTypeEnm xfemTyp) const;


	odmPositionEnm PrimaryDisplayOutputPosition() const { return PrimaryVariable().getDisplayOutputPosition(); }
	odmDataTypeEnm PrimaryDisplayDataType() const { return PrimaryVariable().getDisplayDataType(); }
	resCoordSystemEnm PrimaryDisplayCoordSystem() const { return PrimaryVariable().getCoordSystem(); }

	// TODO: what is this used for ???
	resCoordSystemEnm PrimaryLoadCoordSystem() const { return m_primaryLoadCoordSystem; }

	bool UsePrimaryField() const { return m_primaryStateVar.IsUsed(); }
	bool UseDeformedField() const { return m_deformedStateVar.IsUsed(); }
	bool UseOrientField() const { return m_orientStateVar.IsUsed(); }
	bool UseNodalForceField() const { return m_nodalForceStateVar.IsUsed(); }
	bool UseStressField() const { return m_stressStateVar.IsUsed(); }
	bool UseHeatFluxField() const { return m_heatFluxStateVar.IsUsed(); }
	bool UseSectionForceField() const { return m_sectionForceStateVar.IsUsed(); }
	bool UseSectionMomentField() const { return m_sectionMomentStateVar.IsUsed(); }
	bool UseSymbolField() const { return m_symbolStateVar.IsUsed(); }
	bool UseStatusField() const { return m_statusStateVar.IsUsed(); }
	bool ApplyStatusToUndef() const { return m_statusOnUndef; }
	bool UseElementLabels() const { return m_useElementLabels; }
	bool UseNodeLabels() const { return m_useNodeLabels; }

	bool GetSceneUseDeformed() const { return m_sceneUseDeformed; }

	anmCAnimType AnimType() const { return m_animState.animType; }
	int CurAnimFrame() const { return m_animState.curAnimFrame; }
	int CurAnimStep() const { return m_animState.curAnimStep; }

	int StepIndex() const { return m_stepIndex; }
	int FrameIndex() const { return m_frameIndex; }

	bool ConstFrameShortcut(int instIndex, int stepIndex, bool userDefinedFlag,
		int frameIndex, resFrameShortcut& frameShortcut) const;

	int NumFramesForStep(int stepIndex, bool userStep = false) const;

	bool IsInPerturbationStep() const;

	const QString& ActivePly() const { return m_activePly; }
	void PlyElevation(int meshId,
		const float* const*& botElev,
		const float* const*& topElev) const;

	void SetDgRefresh(bool val) { m_dgRefresh = val; }
	void SetReevaluateChangeableDG(bool val) { m_reevaluateChangeableDG = val; }

	void SetPrimaryLoadCoordSystem(resCoordSystemEnm system)
	{
		m_primaryLoadCoordSystem = system;
	}

	void SetUsePrimaryField(bool use = true) { m_primaryStateVar.SetUsed(use); }
	void SetUseSymbolField(bool use = true) { m_symbolStateVar.SetUsed(use); }
	void SetUseStatusField(bool use = true) { m_statusStateVar.SetUsed(use); }
	void SetUseOrientField(bool use) { m_orientStateVar.SetUsed(use); }
	void SetUseNodalForceField(bool use) { m_nodalForceStateVar.SetUsed(use); }
	void SetUseStressField(bool use) { m_stressStateVar.SetUsed(use); }
	void SetUseHeatFluxField(bool use) { m_heatFluxStateVar.SetUsed(use); }
	void SetUseSectionForceField(bool use) { m_sectionForceStateVar.SetUsed(use); }
	void SetUseSectionMomentField(bool use) { m_sectionMomentStateVar.SetUsed(use); }
	void SetDeformedRequestedButUnset(bool flag) { m_deformedRequestedButUnset = flag; }

	void SetUseElementLabels(bool use = true) { m_useElementLabels = use; }
	void SetUseNodeLabels(bool use = true) { m_useNodeLabels = use; }

	void SetSceneUseDeformed(bool use) { m_sceneUseDeformed = use; }

	float GetAnimScaleFactor() const { return m_animState.animDmag; }

	void SetActiveObjectsProcessed(bool b) { m_activeObjectsProcessed = b; }
	visKDisplayGroupInstanceCat* ActiveDgCat() { return m_activeDgCat; }
	const visKDisplayGroupInstanceCat* ConstActiveDgCat() const
	{
		return m_activeDgCat;
	}

	void RetrieveCsysMagnificationFactors(float& x, float& y, float& z) const
	{
		x = m_dMagX_CSYS; y = m_dMagY_CSYS; z = m_dMagZ_CSYS;
	}
	void RecordCsysMagnificationFactors(float x, float y, float z)
	{
		m_dMagX_CSYS = x; m_dMagY_CSYS = y; m_dMagZ_CSYS = z;
	}

	float CutValue(const QString& cutName) const;
	void SetCutValue(const QString& cutName, float value);

	bool DeformationRange(odmVectorSetRange& deformationRange) const;
	void createDataSet(int stepIndex, bool userStepFlag, int frameIndex, const odmVariableRef& varRef);

	void ReevaluateDG();
	void SetPrimaryDisplayCoordSystem(resCoordSystemEnm system);
	void SetCategorySpec(odiCCategorySpec**& catSpecList,
		int numCatSpec,
		const QString& plyName);
	void UpdateCategorySelection();
	void SetElementsForPlyBased(bool plyBased) const;

	void SetUseDeformedField(bool use = true);

	void GetBaseCoord(
		const odmInstance* instance,
		const int& nodeId,
		g3dVector& baseCoord
	) const;

	bool constGetDeformedCoord(
		const odmInstance* instance,
		const int& nodeId,
		g3dVector& deformedCoord
	) const;

	bool constGetCoordRotation(const odiKBaseInstanceShortcut& partInstanceSC,
		const int& nodeId,
		const g3dVector& dmag,
		odiCQuaternion3dDataArray& rotation) const;

	void GetRawDeformedCoord(const odiKBaseInstanceShortcut& partInstanceSC,
		const int& nodeId,
		const g3dVector& scaleFactors,
		g3dVector& rawDefCoord,
		g3dVector* scaledDefCoord = 0,
		g3dVector* displacement = 0,
		int sectorIndex = 0) const;

	dtuNodesCoordPackage QueryCoords(const dtuNodesPackage&,
		const g3dVector& scaleFactors,
		bool useDeformed,
		bool original = false) const;

	dtu6dofNodeCoord QueryCoords(int meshIndex,
		int nodeLabel,
		const g3dVector& scaleFactors,
		bool useDeformed,
		bool original = false) const;

	bool DataSetRange(const odmVariableRef& variable, odmDataSetRange& range) const;
	bool DataSetMagnitudeRange(const odmVariableRef& variable, odmScalarSetRange& range) const;

	const utlBtreeString2Ptr& VariableDescMapQuery();
	QString PrimaryVarRefinementLabel() const
	{
		return VarRefinementLabel(PrimaryVariable(), true);
	}
	QString SymbolVarRefinementLabel() const;

	QString VarRefinementLabel(const odmVariable& var, bool useRefine) const;

	void UpdatePrimaryVariable();
	void SetPrimaryVariable(const odmVariableRef& primVar);
	bool SetAndProcessProbeVariable(resOutputPositionEnm outputPosition);
	void SetDeformedVariable(const odmVariableRef& defVar);
	bool PrimaryVariableIsElem() const;
	void SetSymbolVariable(const visCSymbolCTX& symbolCTX, odmVariableRef& symVar, bool userSet);
	void UpdateStatusVariable();
	void SetStatusVariable(odmVariableRef& statusVar, float statusMin, float statusMax, bool insideFlag, bool useStatus, bool statusOnUndef);
	void SetIsocutVariable(const QString& cutName);
	/// Method to remove odm datasets that not in use by any scenes
	void SetDatasetCache(bool deformation, bool primary, bool cutPlane);
	/// Method to clear odm datasets associated to the active cut 
	void ClearCutDataSets();
	void ClearDataSetsforCSYS(const QString& csysName);
	void ClearProbeDataset();

	const visKPrimVarRange& getCurPrimVarRange() const { return m_curPrimVarRange; }
	void setScnPrimVarRange(visKPrimVarRange* rng) { m_scnPrimVarRange = rng; }

	const odpKQuaternionSet** constGetBeamNormal(const odiKBaseInstanceShortcut& partInstanceSC,
		bool deformedNormal = false) const;

	void getBeamNormal(const odiKBaseInstanceShortcut& partInstanceSC,
		unsigned int classIndex,
		unsigned int elementIndex,
		bool deformedNormal,
		odmQuaternion& quat) const;

	bool hasBeamNormals(const odiKBaseInstanceShortcut& partInstanceSC,
		unsigned int classIndex,
		bool deformedNormal = false) const;

	const odmDataSet& constGetOriginalCoords(const odiKBaseInstanceShortcut& partInstanceSC, int sectorIndex) const;
	const odmDataSet& constGetCoords(const odiKBaseInstanceShortcut& partInstanceSC, int sectorIndex) const;
	void processThickShellCoords(float scaleFactor,
		float FeatureAngle,
		const odmRegionKeyRef&);
	void clearThickShellCoords();
	const odmDataSet& constGetThickShellCoordsBot(const odiKBaseInstanceShortcut& partInstanceSC,
		int sectorIndex, int region) const;
	const odmDataSet& constGetThickShellCoordsTop(const odiKBaseInstanceShortcut& partInstanceSC,
		int sectorIndex, int region) const;
	const odmDataSet& constGetCaxaCoords(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetDeformations(const odmInstance& instance) const;
	const odmDataSet* constGetPrimVarDataSet(const odmInstance& instance) const;
	const odpKQuaternionSet* constGetOrientVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odpKQuaternionSet* constGetConnectorVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetNodalForceVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetStressVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetHeatFluxVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetSectionForceVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetSectionMomentVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmScalarSet* constGetProbeDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmDataSet* constGetSymbolVarDataSet(const odiKBaseInstanceShortcut& partInstanceSC) const;
	const odmStatusSet* StatusSet(const odiKBaseInstanceShortcut& partInstanceSC, bool deformed) const;

	const float* constGetOriginalCoordArray(const odmInstance& partInstance) const;
	const float* constGetCoordArray(const odmInstance& partInstance) const;
	const float* constGetCaxaCoordArray(const odmInstance& partInstance) const;
	const float* constGetDeformationArray(const odmInstance& partInstance) const;

	unsigned int numRotations(const odmInstance& partInstance) const;
	const odmDataSet& constGetRotations(const odmInstance& partInstance) const;
	void constGetRotations(const odiKBaseInstanceShortcut& partInstanceSC, odiCQuaternion3dDataArray* quat) const;

	// Used to control the loading of orientation information
	// This is separate from the display coordinate system because
	// tensor plots need to display principal values oriented in the
	// global system, so the display system is PRINCIPAL, but the
	// load system is GLOBAL.


	// Checks to see if the variable described in variable is available in the
	// selector. Returns true if it is available.
	bool CheckVariableAvailability(const odmVariableRef& ref) const
	{
		return ref.IsNull() ? false : CheckVariableAvailability(*ref.ConstVariable());
	}
	bool CheckVariableAvailability(const odmVariable& variable) const;
	bool CheckVariableAvailability(omuPrimTuple& varTuple, const bool userDefined) const;

	// Checks to see if the selected variable contains complex results. True if complex.
	bool CheckVariableComplex(const odiCVariableSelection& variable) const;

	// Checks state object to see if there is any valid step data
	bool HasValidStepData() const;

	void StepLabel(QString&) const;
	void StepLabel(QString&, int stepIndex, bool userDefined) const;
	void StepDescription(QString&) const;

	void FrameLabel(QString&) const;

	// This method will update the variable description list and
	// check to see if the currently selected variables are available.
	// If the default arguments are used then the default step/frame
	// is determined from the model data.
	bool SetCurrentStepFrame(int stepIndex = -1,
		int frameIndex = -1,
		bool userDefinedStepFrame = false,
		bool updateVarFlag = true);


	void BaseCoordRange(odmVectorSetRange& range,
		bool for_whole_model = false) const;

	// Returns the auto computed dmag.
	float ProcessDeformations(const odpCDeformedMagCTX&);

	bool ProcessPrimaryField();
	bool ProcessSymbolField();
	bool ProcessOrientField();
	bool ProcessConnectorField();
	bool ProcessNodalForceField();
	bool ProcessStressField();
	bool ProcessHeatFluxField();
	bool ProcessSectionForceField();
	bool ProcessSectionMomentField();
	bool ProcessFreeBodies();
	bool ProcessStatusField();
	void UpdateFreeBodies(const cowListString& freeBodyNames);

	void SetCsysKey(odmVariable* var, bool useDeformed, visKStateType statetyp = visK_PRIMARY_STATE);

	// Display control methods
	void SetDisplayGroup(omuPrimTuple& dgs);
	void RestoreBackupDGList();

	void UpdateEdges();

	void UpdateDeformedCoordBBox(g3dPoint&, g3dPoint&,
		odmVectorSetRange*);
	void UpdateBBoxDueToCoordinateSystems(g3dPoint&, g3dPoint&,
		bool showUserSys,
		bool showOdbSys);

	// BC methods
	const odmBC* BC(const odiKBaseInstanceShortcut& instance) const;
	void HoldBCs(bool flag);

	// Update display group for current scene state
	bool SetActiveSectors(const cowListInt&);

	void SetActiveObjects();
	bool GetActiveObjects(int& numInst,
		omiBlkBitVect& activeInstances,
		bmeFEMListSet*** activeItems);

	void UpdateRegion(bool initializing = false);


	/////////////////////////////////
	// Animation control methods
	//
	// DNOTE: WARNING: Under construction

	bool IsVibrationAnimCompatible();
	void LoadDMagAnimation();
	bool LoadHistoryAnimation();
	void LoadHarmonicAnimation();
	void DumpAnimation();

	enum Action { process, end, skip };
	Action FrameInc(int fIdx);
	Action FrameDec(int fIdx);
	Action Frame(int frame, float frameValue, bool useFrame);

	// Need to keep track of animation action for current animation frame
	// This is needed by the scene during an exposure to see if the current
	// frame should be skipped or processed.
	Action AnimAction() const { return m_animAction; }
	bool SyncFrame();

	void GetCurFrameLabel(QString& label1, QString& label2) const;

	bool IsHistAnimLoaded() const;
	bool IsAnimLoaded() const;
	void CheckCurrentFrame();
	bool CutFreeBodyNeedsProcessing() const { return m_cutFreeBodyNeedsProcessing; }
	void SetCutFreeBodyNeedsProcessing(bool val) { m_cutFreeBodyNeedsProcessing = val; }
	const odmFreeBodyDataMap& CutFreeBodyDataMap() const { return m_cutFreeBodyDataMap; }
	const odmFreeBodyData& CutFreeBodyData(const QString&) const;
	bool ComputeCutFreeBody();

	visCContourAnimLimitsEnm AnimLimitsType() const;
	void UpdateAnimVarRangeValues();
	void UpdatePrimVarRangeValues(float& actualMin,
		float& actualMax,
		float& rangeMin,
		float& rangeMax,
		bool& usingActual,
		bool& isInsignificant,
		odmScalarSetRange& range);

	void GetPrimVarRangeValues(float& actualMin,
		float& actualMax,
		float& rangeMin,
		float& rangeMax,
		bool& usingActual,
		bool& isInsignificant,
		odmScalarSetRange& range) const;

	float GetAnimSymbolVarRangeMax() const { return m_animSVarMax; }
	float GetAnimSymbolVarRangeMin() const { return m_animSVarMin; }

	// Processing swept and extruded bounding box based on local coord for
	// each part instance
	void GetSweptExtrudedBoundingBox(odpCBasicOptionsCTX&,
		g3dPoint& coordMax,
		g3dPoint& coordMin,
		bool hasCaxa) const;
	void GetSweptExtrudedBoundingBox(bool isDeformedCoord,
		odpCBasicOptionsCTX&,
		g3dPoint& coordMax,
		g3dPoint& coordMin,
		bool hasCaxa) const;
	void CheckScaleBoundingBox(g3dPoint& bBoxMin,
		g3dPoint& bBoxMax);

	void DGChanged(bool forceUpdate = true);
	void DGDeleted(bool allowEmpty);
	QString ObserverName();
	QString GetDGName(int suffix) const;

	void GetNumericForm(resComplexDisplayEnm& complexDisp, float& angle, bool isDeformation = false) const;

	void ExtractAllCoordinateSystems();
	void RegenerateCoordinateSystems(const dtuDatumContainer& csyscont,
		bool odbSystem,
		bool useDeformed,
		float dMagX,
		float dMagY,
		float dMagZ);
	void RegenerateAllCoordinateSystems(bool useDeformed,
		float dMagX,
		float dMagY,
		float dMagZ);

	void ProcessCutField();
	bool SetCut(const QString& cutName, bmgCut* cut);
	void UnsetCut(const QString& cutName);
	const bmgCutField* CutField(const QString& cutName,
		const odiKBaseInstanceShortcut& partInstSC,
		bool useUndeformed,
		int sectorIndex) const;
	bool GetCutRange(const QString& cutName, const bmgCut* cut, float& min, float& max);
	bool GetCutDeformedCoordRange(odmVectorSetRange& cutCoordRange,
		bool useDeformed);

	//void HoldCurrentSets();

	void GetActiveElemLabels(bool useCut, bool printResults,
		omuPrimStrDictionary* lblDict) const;
	void GetActiveNodeLabels(bool useCut, bool printResults,
		omuPrimStrDictionary* lblDict) const;

	void UpdateSymbolVar(const visCSymbolCTX& symCTX);

	const omiBlkBitVect& ConstGetPlyIDs() const { return m_plyIDs; }
	bool ContourCriticalPlies() const;

	double TimeStamp() const { return m_timeStamp; }
	void SetBeamScaleFactor(float scale);
	void SetBBoxFreeBody(const g3dPoint& min, const g3dPoint& max) {
		m_bBoxMinFB = min;
		m_bBoxMaxFB = max;
	}
	void UpdateBBoxForFreeBody(g3dPoint& bBoxMin, g3dPoint& bBoxMax);
	void UpdateBBoxForBeamProfile(g3dPoint& bBoxMin, g3dPoint& bBoxMax);

	float MaxResultantForce() const { return m_maxResultantForce; }
	float MaxResultantMoment() const { return m_maxResultantMoment; }
	const odmFreeBodyData* FreeBodyData(int step, int frame,
		const QString& fbdName) const;
	const odmFreeBodyData* FreeBodyData(const QString& fbdName) const;

	// transform data used by BCs
	const visKTransformData* TransformData() const
	{
		if (!m_transDataInit)
			GenerateTransformData();
		return m_transformData;
	}
	void clearTransformData();

	enum BCUpdateEnm
	{
		UpdateForStep = 0x0002,
		UpdateForFrame = 0x0004,
		UpdateForDMag = 0x0008,
		UpdateForDOffset = 0x0010,
		UpdateForSymbolSize = 0x0020
	};

	unsigned int updateMaskForBCs() const { return m_updateMask; }
	void fixUpdateMaskForState(unsigned int isDef)
	{
		m_updateMask = (((m_updateMask >> 1) << 1) | isDef);
	}
	void fixUpdateMaskForOpts(visKSceneState::BCUpdateEnm mask)
	{
		m_updateMask = m_updateMask ^ mask;
	}

	void PopulateBeamFeatureMap();
	void ClearCutVarMap();
	void EraseCutVarMap();
	void ResetCutMinMax();

public:
	void setAssociatedVar(odmVariableRef&, const QString&);

private:
	void ProcessCutDeformedCoordRange(odmVectorSetRange& cutCoordRange,
		bool useDeformed);

	// Compute the deformed auto mag factor
	float ComputeAutoDmagFactor();

	bool CreateDeformations(bool& warnUser);
	bool UpdateDeformedCoordRange(const odpCDeformedMagCTX& deformedMagCTX,
		float autoVal);

	void CreateDefaultDG(bool empty = false, bool fireQuery = true);
	void ClearDGCat();
	void SetDisplayGroup(dgbKDisplayGroup*);

	const odiCVariableDesc* GetDefaultVarDesc(const QString& variableLabel,
		const resOutputPositionEnm outputPosition = res_UNDEFINED_POSITION,
		const resDataTypeEnm dataType = res_ENUMERATION);
	void GetDefaultVariable(odmVariableRef& defaultVar,
		const odiCVariableDesc* varDesc);
	void GetDefaultVariable(odmVariableRef& defaultVar,
		const QString& variableLabel,
		const resOutputPositionEnm outputPosition = res_UNDEFINED_POSITION,
		const resDataTypeEnm dataType = res_ENUMERATION);

	bool UpdateVarCatSel(odmVariable* var);

	bool SetVarCatSpec(odmVariable* var,
		odiCCategorySpec**& catSpecList,
		int numCatSpec);

	void SetupForStatusAndXFEM(odmVariable* var);

	/////////
	// Animation utils
	void UpdateAnimDmag();
	Action SetupHistoryFrame();
	void AnimScaleFactor();

	enum AnimLimitsStateEnm {
		LIMITS_UNSET,
		LIMITS_STUPID,
		LIMITS_LAST,
		LIMITS_FIRST_PASS,
		LIMITS_SET
	};

	//////////
	// magnification factors for coordinate system regeneration

	void updateOdmUserModel();

	// Data Members

	visKSceneControl* m_control; // 0, 0
	odmModel* m_odmModel; // 8, 1
	odmRegionKeyRef m_regionKeyRef; // 16

	/////////////////////////////////////////////////
	// Data members for user-defined variable support
	//
	bool m_currentStepFrameUserDefined; // 32

	/////////////////////////////////////////////////

	// animation state
	visKAnimState m_animState; // 36, 9 simple class defined in visKStateVariable.h

	visCContourAnimLimitsEnm m_curAnimLimitsType; // 64, 16
	AnimLimitsStateEnm m_animLimitsState; // 68, 17
	int m_animLimitsStep; // 72, 18
	int m_animLimitsFrame; // 76, 19

	int m_stepIndex; // 80, 20
	int m_frameIndex; // 84, 21

	utlBtreeString2Ptr m_variableDescMap; // 88
	utlBtreeString2Int m_assocVariableDescMap; // 112
	visKScalarVariable m_primaryStateVar; // 128, 16
	visKDeformedVariable m_deformedStateVar; // 360, 45
	visKDeformedVariable m_deformedStateVar2; // 584, 73
	visKSymbolVariable m_symbolStateVar; // 808, 101
	visKStreamVariable m_streamStateVar; // 1040, 130
	visKOrientVariable m_orientStateVar; // 1264, 158
	visKConnOrientVariable m_connectorStateVar; // 1744, 218
	visKSectionVariable m_nodalForceStateVar; // 1968, 246
	visKSectionVariable m_stressStateVar; // 2448, 306
	visKSectionVariable m_heatFluxStateVar; // 2928, 366
	visKSectionVariable m_sectionForceStateVar; // 3408, 426
	visKSectionVariable m_sectionMomentStateVar; // 3888, 486
	utlBtreeString2Ptr m_cutVarMap; // 4368
	visKStatusVariable m_statusStateVar; // 4392, 549
	bool m_statusOnUndef; // 4640
	visKProbeVariable m_probeStateVar; // 4648, 581
	visKScalarVariable m_xfemStateVar; // 4872, 609
	// todo, 5104, visKScalarVariable
	// todo, 5328 bool

	bool m_deformedRequestedButUnset; // 5336
	bool m_animRefresh; // 5337

	// Indicates that the current frame has/does not have any deformed variables
	// available (i.e. unique nodal vector quantities)
	bool m_anyDeformedVariableAvailable; // 5338

	// Used to track whether the current options require the use of
	// element and node labels.
	bool m_useElementLabels; // 5339
	bool m_useNodeLabels; // 5340

	bool m_sceneUseDeformed; // 5341

	// Store the location required for the current plot mode
	resCoordSystemEnm m_primaryDisplayCoordSystem; // 5344, 1336
	resCoordSystemEnm m_primaryLoadCoordSystem; // 5348, 1337

	// primary variable range
	// float actualPVarMin;
	// float actualPVarMax;
	// float m_userPVarMin;
	// float m_userPVarMax;
	visKPrimVarRange* m_scnPrimVarRange; // 5352, 669
	visKPrimVarRange m_curPrimVarRange; // 5360, 670

	omiBlkBitVect m_plyIDs; // 5504
	float m_animSVarMin; // 5552, 1388
	float m_animSVarMax; // 5556, 1389

	odmVectorSetRange m_deformedCoordRange; // 5560, 695
	odmVectorSetRange m_cutCoordRange; // 5664
	odmVectorSetRange m_cutDefCoordRange; // 5768
	bool m_cutFreeBodyNeedsProcessing; // 5872
	bool m_cutSlicingNeedsProcessing; // 5873
	odmFreeBodyDataMap m_cutFreeBodyDataMap; // 5880
	g3dPoint m_bBoxMinFB; // 6112, 1528
	g3dPoint m_bBoxMaxFB; // 6128, 1532

	// Display groups
	visKDisplayGroupInstanceCat* m_activeDgCat; // 6144, 768
	bool m_dgRefresh; // 6152
	bool m_reevaluateChangeableDG; // 6153
	omiBlkBitVect m_activeInstances; // 6160, 770
	bmeFEMListSet** m_activeSets; // 6208, 776
	int m_numRegularInstances; // 6216, 1554
	bool m_activeObjectsProcessed; // 6220

	cowListString m_backupList; // 6224
	Action m_animAction; // 6256, 1564

	float m_dMagX_CSYS; // 6260, 1565
	float m_dMagY_CSYS; // 6264, 1566
	float m_dMagZ_CSYS; // 6268, 1567

	QString m_activePly; // 6272, 784; 6280, 785
	double m_timeStamp; // 6288, 786

	// free bodies
	utlBtreeString2Ptr m_freeBodies; // 6296
	float m_maxResultantForce; // 6320, 1580
	float m_maxResultantMoment; // 6324, 1581

	// todo, 6328, utlBtreeString2Ptr
	// todo, 6352, cowListFloat
	// todo, 6384 g3dListPoint
	// todo, 6416 g3dListVector
	// todo, 6456 void* 807
	// transform data used by BCs, create as required
	visKTransformData* m_transformData; // 6464, 808
	bool m_transDataInit; // 6472
	void GenerateTransformData() const;

	// mask to keep track of when the symbol maps need to be updated
	// PDOHolder also keeps track of this mask, which it obtains from
	// here.
	// Bit 1: Value is 0 when undef, 1 when def
	// Bit 2: Value changes when step changes
	// Bit 3: Value changes when frame changes
	// Bit 4: Value changes when deformed Mag changes
	// Bit 5: Value changes when deformed Offset changes
	// Bit 6: Value changes when symbol size changes
	unsigned int m_updateMask; // 6476, 1619

	// members and methods for the beam rendering
	void CreateGruBeamData();
	void ClearData();
	void CreateLevelSetIsoCuts();
	void ClearFreeBodies();
	void SetFreeBodyStepFrame();
	void SetCutVarStepFrame();

	bool m_loadProfiles; // 6480
	utlBtreeString2Int m_profileMap; // 6488
	omuVarrayPtr m_beamProfiles; // 6504
	dsrKMapId2BeamFeatureDataP m_instId2BeamDataP; // 6536

	visKConstraintData* m_constraintData; // 6560;

	// todo, 6568 utlBtreeInt2Ptr 
	// todo, 6592 utlBtreeInt2Ptr 
	// todo, 6616 omiBlkBitVect
public:
	// access methods to get the beam feature map
	const dsrKBeamFeatureData* ConstGetBeamFeatureData(uint id) const
	{
		return m_instId2BeamDataP.ConstGet(id);
	}

	int GetBeamProfileIndex(const QString& sectionName) const
	{
		return m_profileMap.ConstGet(sectionName);
	}

	gruProfileData* GetBeamProfileData(int idx) const
	{
		return static_cast<gruProfileData*>(m_beamProfiles[idx]);
	}

	void VectorColorMapping(
		int& numLevels,
		g3dColor*& colorMap,
		cowListFloat& intervalValues
	) const;

	void TensorColorMapping(
		int& numLevels,
		g3dColor*& colorMap,
		cowListFloat& intervalValues
	) const;
};

#endif // #ifndef visKSceneState_h