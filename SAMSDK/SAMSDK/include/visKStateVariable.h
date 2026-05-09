/* -*- mode: c++ -*- */
#ifndef visKStateVariable_h
#define visKStateVariable_h

//
// Begin Local includes
//

#include <anmCEnums.h>
#include <odiCVariableDesc.h>
#include <odpCCommonCTX.h>
#include <odmVariable.h>
#include <odmKeyRefCacheTree.h>
#include <cowListInt.h>
#include <bmgCutKey.h>
#include <odpKVectorSet.h>
#include <odmFreeBodyKey.h>
#include <utlBtreeInt2Ptr.h>

//
// SECTION: Forward declarations
//
class visCSymbolCTX;
class visKSceneControl;
class bmgCutField;
class bmgCut;
class bmgCutIso;
class odmDataSet;
class odmStatusSet;
class odmFreeBodyData;
class odmInstance;
class odmModel;

typedef float odmQuaternion[4];

class visKAnimState
{
public:
	visKAnimState() :
		animType(anmC_AnimTypeEndEnum),
		curAnimFrame(-1),
		curAnimStep(-1),
		isVibrationAnimCompatible(false),
		animDmag(1.0f),
		useAnimPhaseAngle(false),
		animPhaseAngle(0.0f) {}

	anmCAnimType animType; // 0, 0
	int curAnimFrame; // 4, 1
	int curAnimStep; // 8, 2
	bool isVibrationAnimCompatible; // 12
	float animDmag; // 16, 4
	bool useAnimPhaseAngle; // 20
	float animPhaseAngle; // 24, 6
};

enum visKStateType
{
	visK_PRIMARY_STATE,
	visK_DEFORMED_STATE,
	visK_SYMBOL_STATE,
	visK_CUT_STATE,
	visK_STREAM_STATE,
	visK_STATUS_STATE,
	visK_ORIENT_STATE,
	visK_PROBE_STATE,
	visK_NODALFORCE_STATE,
	visK_STRESS_STATE,
	visK_HEATFLUX_STATE,
	visK_SECTIONFORCE_STATE,
	visK_SECTIONMOMENT_STATE,
	visK_FREE_BODY_STATE,
	visK_XFEM_STATE,
	visK_CONN_ORIENT_STATE
};

class odpCResultOptionsCTX;


//
// SECTION: Class definition
//

class visKStateVarBase
{
public:
	visKStateVarBase(odmCacheTypeEnm cachetyp, visKStateType stateTyp);
	visKStateVarBase(const visKStateVarBase& copy);
	virtual ~visKStateVarBase();
	void SetModel(odmModel* model);
	bool CacheFlag() const { return m_useCache; }
	virtual void SetCacheFlag(bool flag) = 0;

	bool TestStepFrameChange(int step, int frame, bool userstep)
	{
		return step != m_stepIndex ||
			frame != m_frameIndex ||
			userstep != m_isUserStep;
	}

	visKStateType StateType() const { return m_stateType; }
	int StepIndex() const { return m_stepIndex; }
	int FrameIndex() const { return m_frameIndex; }
	bool IsUserStep() const { return m_isUserStep; }
	void ReleaseDataset(const odmKeyRef& keyRef);
protected:

	void HoldKey(const odmKeyRef& keyRef);
	void ReleaseKey(const odmKeyRef& keyRef);
	void HoldDataset(const odmKeyRef& keyRef);

	int m_stepIndex; // 8, 2
	bool m_isUserStep; // 12
	int m_frameIndex; // 16, 4
	bool m_useCache; // 20
	odmCacheTypeEnm m_cacheType; // 24, 6
	odmModel* m_odmModel; // 32, 4
	visKStateType m_stateType; // 40, 10
	bool m_hasKeyHold; // 44
	bool m_hasDSHold; // 45
	bool m_hasSectors; // 46
	bool m_hasBeamLikeElements; // 47
	bool m_hasElementsRelatedToAxisymmetry; // 48
};

struct visKPlyElevationData
{
	float** topElevation; // 0
	float** botElevation; // 8, 1
	int length; // 16, 4
};

class visKStateVariable : public visKStateVarBase
{
public:
	visKStateVariable(odmCacheTypeEnm cachetyp, visKStateType stateTyp);
	visKStateVariable(const visKStateVariable& copy);
	virtual ~visKStateVariable();
	virtual bool Process(const visKSceneControl* control);
	bool IsNull() const;
	virtual void Clear();
	virtual bool CheckAvailability();

	bool SetVariable(odmVariableRef& newVarRef,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false,
		bool resetPlyElev = false);

	bool Usable() const { return m_variableAvailable && m_useVarField; }

	bool DatasetExists(const cowListInt& activeSectors) const;

	virtual void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false) = 0;

	bool BaseSetStepFrame(int step, int frame, bool userstep,
		const odmVariableRef& ref);
	virtual void SetStepFrame(int step, int frame, bool userstep);

	void UpdateAnimState(const visKAnimState& animState);

	const odmVariableRef& ConstRef() const { return m_variableRef; }
	odmVariableRef& Ref() { return m_variableRef; }

	virtual void SetCacheFlag(bool flag);

	bool IsAvailable() const { return m_variableAvailable; }
	bool IsUsed() const { return m_useVarField; }

	void SetUsed(bool flag) { m_useVarField = flag; }
	void SetAvailable(bool flag) { m_variableAvailable = flag; }

	const odmDataSet* GetDataSet(
		const odmInstance& partInstance
	) const;

	const odmDataSet* GetXFEMDataSet(
		const odmInstance& partInstance,
		int sectorIndex, 
		odmXfemTypeEnm xfemTyp
	) const;

	//Hold and release functions specific for variables functions
	void HoldVarKey();
	void ReleaseVarKey(const odmVariableRef& varRef);
	void HoldVarDataset();
	void ReleaseVarDataset(const odmVariableRef& varRef);

	void SetXFEMRefs();

	bool GetDataSetRange(
		const omiBlkBitVect& instanceBitVec,
		bmeFEMListSet** activeItems,
		odmDataSetRange& range) const;

	void ClearPlyElevation();
	void ResetPlyElevation();
	const visKPlyElevationData* PlyElevation(int meshId) const;

protected:

	void SetVariableFromCTX(
		odmVariable* var,
		bool isDeformedVar,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems
	);
	void createDataSet(bool hold);

	odmVariableRef m_variableRef; // 56
	odmVariableRef m_userVarRef; // 72
	odmVariableRef m_odbVarRef; // 88
	odmVariableRef m_lastVarRef; // 104
	odmVariableRef m_XFEMVarPlus; // 120
	odmVariableRef m_XFEMVarMinus; // 136

	bool m_isXFEM; // 152
	bool m_variableAvailable; // 153
	bool m_useVarField; // 154
	int m_harmonicFrames; // 156, 39
	bool m_harmonicFullCycle; // 160

	cowListInt m_activeSectors; // 168, 41

	utlBtreeInt2Ptr m_plyElevation; // 200
};

class visKScalarVariable : public visKStateVariable 
{
public:
	visKScalarVariable(odmCacheTypeEnm cachetyp,
		visKStateType statetype,
		bool comp_mid) :
		visKStateVariable(cachetyp, statetype),
		m_computeMidFace(comp_mid) {}

	visKScalarVariable(const visKScalarVariable& copy) :
		visKStateVariable(copy),
		m_computeMidFace(copy.m_computeMidFace) {}

	virtual ~visKScalarVariable();

	virtual void SetupVariable(
		odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false
	);

private:

	bool m_computeMidFace; // 224

};

class visKStatusVariable : public visKScalarVariable
{
public:
	visKStatusVariable(odmCacheTypeEnm cachetyp);

	visKStatusVariable(const visKStatusVariable& copy);

	~visKStatusVariable();

	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);

	const odmStatusSet* GetStatusSet(const odiKBaseInstanceShortcut& partInstanceSC) const;

	void SetStatusValues(float min, float max, bool inside, bool accountForExcludedElems);

	bool GetAccountForExcludedElems() const { return m_accountForExcludedElems; }
	void GetStatusValues(float& min, float& max, bool& inside) const
	{
		min = m_statusMin; max = m_statusMax; inside = m_statusInside;
	}
private:
	float m_statusMin;
	float m_statusMax;
	bool m_statusInside;
	bool m_accountForExcludedElems;
};

class visKDeformedVariable : public visKStateVariable 
{
public:
	visKDeformedVariable() :
		visKStateVariable(odm_DEFORMATION_CACHE, visK_DEFORMED_STATE) {}

	visKDeformedVariable(const visKDeformedVariable& copy) :
		visKStateVariable(copy) {}

	~visKDeformedVariable();

	void SetupVariable(
		odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false
	);

	void UpdateVariable(
		const odmVariableRef& defVarRef,
		int stepIndex, 
		bool isUserStep, 
		int frameIndex
	);

	bool Process(const visKSceneControl* control);
};

class visKSymbolVariable : public visKStateVariable 
{
public:
	visKSymbolVariable() :
		m_isUserSet(false),
		visKStateVariable(odm_PRIMARY_CACHE, visK_SYMBOL_STATE) {}

	visKSymbolVariable(const visKSymbolVariable& copy) :
		visKStateVariable(copy),
		m_isUserSet(copy.m_isUserSet) {}

	~visKSymbolVariable();

	void SetSymbolVariable(odmVariableRef& newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const visCSymbolCTX& symbolCTX,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		visKSceneControl* control,
		bool userSet);

	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);

	bool IsUserSet() const { return m_isUserSet; }

private:
	bool m_isUserSet; // 224

};

class visKOrientVariable : public visKStateVariable 
{
public:
	visKOrientVariable() :
		visKStateVariable(odm_PRIMARY_CACHE, visK_ORIENT_STATE) {}

	visKOrientVariable(const visKOrientVariable& copy) :
		m_orientVariableDesc(copy.m_orientVariableDesc),
		visKStateVariable(copy) {}

	~visKOrientVariable();

	virtual bool CheckAvailability();
	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);

	const odiCVariableDesc& OrientVarDesc() const
	{
		return m_orientVariableDesc;
	}

	void SetOrientVariable(const odiCVariableDesc& desc);

	void CopyCategorySpec(const odiCVariableSelection& varSel);

private:
	odiCVariableDesc m_orientVariableDesc; // 224
};

class visKSectionVariable : public visKStateVariable
{
public:
	visKSectionVariable(visKStateType type)
		:	visKStateVariable(odm_PRIMARY_CACHE, type) 
	{

	}

	visKSectionVariable(const visKSectionVariable& copy) 
		:	visKStateVariable(copy),
			m_sectionVariableDesc(copy.m_sectionVariableDesc)
	{

	}

	~visKSectionVariable();

	virtual bool CheckAvailability();
	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);

	void SetSectionVariable(const odiCVariableDesc& desc);

private:
	odiCVariableDesc m_sectionVariableDesc; // 224
};

class visKProbeVariable : public visKStateVariable 
{
public:
	visKProbeVariable() :
		visKStateVariable(odm_PRIMARY_CACHE, visK_PROBE_STATE) {}

	visKProbeVariable(const visKProbeVariable& copy) :
		visKStateVariable(copy),
		m_outputPosition(copy.m_outputPosition) {}

	~visKProbeVariable();

	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);

	void SetOutputPosition(resOutputPositionEnm outputPosition)
	{
		m_outputPosition = outputPosition;
	}

private:
	resOutputPositionEnm m_outputPosition;
};


class visKCutVariable : public visKStateVariable {
public:
	visKCutVariable() :
		m_cutRef(NULL),
		m_cutPtr(NULL),
		m_cutValue(0.0),
		m_cutMin(FLT_MAX),
		m_cutMax(FLT_MAX),
		m_cutFixedStep(-1),
		m_cutFixedFrame(-1),
		m_isIsosurface(false),
		m_followDeformed(false),
		m_isUndeformed(false),
		m_hasCutHold(false),
		m_hasUndefCutHold(false),
		m_hasCutKeyHold(false),
		m_overrideAveraging(true),
		m_cutRefFrame(odpC_CURRENT_FRAME),
		visKStateVariable(odm_CUT_CACHE, visK_CUT_STATE) {}

	visKCutVariable(const visKCutVariable& copy) :
		visKStateVariable(copy),
		m_cutRef(copy.m_cutRef),
		m_cutPtr(copy.m_cutPtr),
		m_cutValue(0.0),
		m_cutMin(FLT_MAX),
		m_cutMax(FLT_MAX),
		m_isIsosurface(copy.m_isIsosurface),
		m_followDeformed(copy.m_followDeformed),
		m_isUndeformed(copy.m_isUndeformed),
		m_cutFixedStep(copy.m_cutFixedStep),
		m_hasCutHold(false),
		m_hasUndefCutHold(false),
		m_hasCutKeyHold(false),
		m_overrideAveraging(copy.m_overrideAveraging),
		m_cutRefFrame(copy.m_cutRefFrame),
		m_cutFixedFrame(copy.m_cutFixedFrame) {}

	~visKCutVariable();

	bool SetIsocutVariable(bmgCutIso* isoCut,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems);

	bool Process(const visKSceneControl* control);

	void SetStepFrame(int step, int frame, bool userstep);

	void SetCut(const bmgCut* cut, int fixedstep, int fixedframe,
		const odmVariableRef& defVarRef,
		const odpCXYZReal32& dmag,
		bool isUndef);


	const bmgCutField* CutField(
		const visKSceneControl* control,
		const odiKBaseInstanceShortcut& partInstSC,
		bool useUndeformed,
		int sectorIndex) const;

	void SetCacheFlag(bool flag);

	void Clear();

	int FixedStep() const { return m_cutFixedStep; }
	int FixedFrame() const { return m_cutFixedFrame; }

	const bmgCut* CutPtr() const { return m_cutPtr; }
	float m_cutValue, m_cutMin, m_cutMax;

private:

	bmgCutKeyRef m_cutRef;
	const bmgCut* m_cutPtr;
	int m_cutFixedStep;
	int m_cutFixedFrame;
	bool m_isIsosurface;
	bool m_followDeformed;
	bool m_isUndeformed;
	bool m_hasCutHold;
	bool m_hasUndefCutHold;
	bool m_hasCutKeyHold;
	bool m_overrideAveraging;
	odpCCutReferenceFrameEnm m_cutRefFrame;

	///Compute origin and normal from CSYS for given step and frame
	void ComputeCutFromCSYS(const visKSceneControl* control,
		const odmVariableRef& defRef,
		int curCutStep, int curCutFrame,
		bool curCutUserStep,
		QString& csysName, odpCCutMotionTypeEnm motion,
		odpCCutAxisEnm normalAxis,
		odpCCutAxisEnm rotationAxis, float angle,
		g3dPoint& origin, g3dVector& normal,
		g3dVector& axis2, bool useDeformed,
		odmVector& scale);
	void GetCutCurrentNormal(const visKSceneControl* control,
		const odmVariableRef& defRef,
		const bmgCut* cutDef,
		int curCutStep, int curCutFrame,
		bool curCutUserStep,
		bool deformedFlag, odmVector& scale,
		g3dPoint& origin, g3dVector& normal);

	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);

};


class visKFreeBodyState : public visKStateVarBase 
{
public:
	visKFreeBodyState(const QString& fbdName,
		odmModel* model,
		bool cacheflag,
		const odmVariableRef& defVar,
		float xscale,
		float yscale,
		float zscale);

	visKFreeBodyState(const visKFreeBodyState& copy) :
		visKStateVarBase(copy),
		m_deleteMe(false),
		m_freeBodyRef(copy.m_freeBodyRef) {}

	~visKFreeBodyState();

	void SetStepFrame(int step, int frame);
	const odmFreeBodyData* GetFreeBodyData(
		const visKSceneControl* control) const;
	bool Process(const visKSceneControl* control);

	bool DeleteFlag() const { return m_deleteMe; }
	void SetDeleteFlag(bool flag) { m_deleteMe = flag; }
	void SetCacheFlag(bool flag);

	void UpdateDeformation(const odmVariableRef& defVar,
		float xscale,
		float yscale,
		float zscale);

private:
	bool m_deleteMe;
	odmFreeBodyKeyRef m_freeBodyRef;

	static void ComputeNodalNormals(
		const omiBlkBitVect& nodes,
		const omiBlkBitVect& elements,
		const bmeMesh* partMesh,
		const utiCoordArray3D* baseCoordArray,
		const utiCoordArray3D* deformationArray,
		odmDataSet& nodalNormals
	);
};

class visKConnOrientVariable : public visKStateVariable 
{
public:
	visKConnOrientVariable() :
		visKStateVariable(odm_DEFORMATION_CACHE, visK_CONN_ORIENT_STATE) {}

	visKConnOrientVariable(const visKConnOrientVariable& copy) :
		visKStateVariable(copy) {}

	~visKConnOrientVariable();

	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false);


	void UpdateVariable(const odmVariableRef& defVarRef,
		int stepIndex, bool isUserStep, int frameIndex);

	bool Process(const visKSceneControl* control);

	void SetConnOrientVariable(const odiCVariableDesc& desc);

};

class visKStreamVariable : public visKStateVariable
{
public:
	visKStreamVariable() :
		visKStateVariable(odm_PRIMARY_CACHE, visK_STREAM_STATE) {}

	visKStreamVariable(const visKStreamVariable& copy) :
		visKStateVariable(copy) {}

	~visKStreamVariable();

	void SetupVariable(odmVariable* newVariable,
		const visKAnimState& animState,
		const odpCResultOptionsCTX& opts,
		const odmRegionKeyRef& regionKeyRef,
		const omiBlkBitVect* activeInstances,
		bmeFEMListSet** activeItems,
		bool ignoreCSYS = false
	);
};


#endif visKStateVariable_h