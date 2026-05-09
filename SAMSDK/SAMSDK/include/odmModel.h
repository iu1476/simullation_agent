#ifndef odmModel_h
#define odmModel_h

//
// Begin Local includes
//
#include <colShared.h>
#include <omiBtree.h>
#include <odmBaseDefs.h>
#include <odmStatusSet.h>
#include <odmScalarSetRange.h>
#include <odmVectorSetRange.h>
#include <odmBtreeString2Ptr.h>
#include <cowListString.h>
#include <cowListFloat.h>
#include <odmVariable.h>
#include <odmKeyRefCacheTree.h>
#include <odmUserRegion.h>
#include <odmRegionKey.h>
#include <odmCsysKey.h>
#include <odmFreeBodyKey.h>
#include <odmCategoryRef.h>
#include <odiCVariableDesc.h>
#include <odiCStepFrameDesc.h>

#include <odiKModel.h>
#include <resStep.h>
#include <ddbStep.h>
#include <dtuDatumContainer.h>
/*todo
#include <kseCSectionLayerList.h>
*/
#include <utlBtreeString2ListString.h>
#include <utlBtreeString2ListInt.h>
#include <utlBtreeString2Int.h>
#include <utlBtreeInt2Ptr.h>

//
// SECTION: Forward declarations
//
class odmModelCat;
class odmModelAccess;
class odmInstance;
class odiKMesh;
class odmVectorSetContainer;
class odmVectorSetRange;
class bmeFEMListSet;
class dtuNodesPackage;
class odmRegion;
class odmBC;
class odmOrientation;
class dtuDatumCsys;
class odmFreeBodyData;
class odmVariableDesc;
class odiCCategorySpec;
class odmStep;

OMIBTREE_DECL(QString, int, odmInstanceMap);

//
// Statics
//
static const char* odmDefVarKeys[] =
{
	"S",
	"NFORC1",
	"SF",
	"SM",
	"HFL"
};

//
// SECTION: Class definition
//

/**
 * Parent class of assembly and part instances. Can be shared by multiple viewports.
 */

struct odmclassId2CategoryIds
{
	int* m_cls2CatLocArray; // 0
	int* m_cls2CatJagArray; // 8, 1
	int m_size; // 16, 4

	odmclassId2CategoryIds()
		:	m_cls2CatLocArray(0),
			m_cls2CatJagArray(0),
			m_size(0)
	{

	}
};

class odmModel : public colShared
{
	friend class odmModelCat;

public:
	const QString& path() const { return m_path; }
	const QString& fileName() const { return m_fileName; }
	const QString& getReposKey() const { return m_key; }
	int type() const { return m_type; }
	void setReposKey(const QString& key) { m_key = key; }

public:
	void getModelInfo(QString& title, QString& version, QString& modifyTime, bool& hasUserDefinedData) const;
public:
	/// Return an array of instance paths in this model.
	cowListString instanceNames() const;

	/// Return the number of instances in the model
	int getNumInstances() const { return m_numInstances; }

	/// Returns true if instance is an assembly
	bool isAssemblyInstance(int index) const;

	/// Return true if model contains part instances with
	/// step dependent non active element classes
	bool hasNonActiveClasses() const { return m_hasNonActiveClasses; }

	/// Returns the coordinate bounding box
	void getCoordRange(
		int stepIndex,
		int frameIndex,
		const omiBlkBitVect& instanceBitVec,
		bmeFEMListSet** activeItems,
		odmVectorSetRange& range,
		bool fromViewCut = false
	) const;

	/// Returns a reference to the coordinates (base or caxa)
	const odmDataSet* constGetOriginalCoords(
		const odmInstance& instance
	) const;

	/// Returns a reference to the coordinates (base or caxa)
	const odmDataSet* constGetCoords(
		const odmInstance& instance,
		int stepIndex, 
		int frameIndex
	) const;

	const rgnCSetData* ConstSetData(
		const QString& setName, 
		resSetTypeEnm type
	) const;

	void processThickShellCoords(
		float scaleFactor,
		float FeatureAngle,
		const odmRegionKeyRef& rgnRef
	);

	void clearThickShellCoords();
	const odmDataSet& constGetThickShellCoordsBot(const odiKBaseInstanceShortcut& instance,
		int stepIndex, int sectorIndex, int region) const;
	const odmDataSet& constGetThickShellCoordsTop(const odiKBaseInstanceShortcut& instance,
		int stepIndex, int sectorIndex, int region) const;

	const odmDataSet& constGetCaxaCoords(const odiKBaseInstanceShortcut& instance,
		int stepIndex) const;

	/////////////////////

	const odmBaseDataSet* constGetBaseDataSet(
		const odmInstance& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmKeyRef& var
	) const;

	const odmBaseDataSet* constGetBaseDataSet(
		const QString& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmKeyRef& var,
		int sectorIndex
	) const;

	/// Returns a pointer to the dataset 
	const odmDataSet* constGetDataSet(
		const odmInstance& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& var
	) const;

	const odmDataSet* constGetDataSet(
		const QString& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& var,
		int sectorIndex) const;

	const odmRegion* createUserRegions(int instanceIndex,
		const odmRegionKeyRef& keyRef,
		const odmInstanceRegions& instanceRegions);

	bool hasRegion(const odmRegionKeyRef& keyRef) const;

	const odmRegion* constGetRegion(
		const odmInstance& instance,
		const odmRegionKeyRef& varRef
	) const;

	const odmRegion* constGetRegion(
		const QString& instName,
		const odmRegionKeyRef& varRef
	) const;

	const odmRegion* constGetDefaultRegion(const odmInstance& instanceSC) const;
	const odmRegion* constGetDefaultRegion(int instanceIndx) const;

	const int* constGetThickShellRegions(int instanceIndx) const;
	int consGetNumThickShellRegions(int instanceIndx) const;
	const omiBlkBitVect& thickShellRegionsThatAreComposite(int instanceIndx) const;

	/// Returns a pointer to the BC data
	const odmBC* constGetBC(
		const odmInstance& instance,
		int stepIndex,
		int frameIndex
	) const;

	/// Hold BC sets
	void holdBCs();

	/// Release BC sets;
	void releaseBCs();

	/// Returns the deformed coordinate range
	void getDeformedCoordRange(
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const omiBlkBitVect& modelInst,
		bmeFEMListSet** modelNodes,
		const odmVector& scale,
		odmVectorSetRange& range,
		float
	) const;

	/// Returns the data range for a portion of the dataset in the specified step/frame
	bool getDataSetRange(
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const omiBlkBitVect& instanceBitVec,
		bmeFEMListSet** activeItems,
		odmDataSetRange& range) const;

	// used only by "critical ply" data set
	// obtain all the distinct integer ply IDs in the current display group
	bool getDataSetIntegers(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const omiBlkBitVect& instanceBitVec,
		bmeFEMListSet** activeItems,
		omiBlkBitVect& integers) const;

	/// Returns the data range for the dataset in the specified step/frame
	bool getDataSetRange(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		odmDataSetRange& range) const;

	/// Returns the range of the vector magnitudes 
	bool getVectorSetMagRange(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const omiBlkBitVect& instanceBitVec,
		bmeFEMListSet** activeItems,
		odmScalarSetRange& bounds) const;

	/// Adopt an odmBaseDataset created elsewhere for a given instance, step,
	/// frame and key
	void adoptBaseDataSet(
		const odmInstance& instance,
		int stepIndex, 
		bool userStep,
		int frameIndex,
		const odmKeyRef& dataKey,
		odmBaseDataSet* dataSet, 
		int sectorIndex
	);

	/////////////////////
	/// Creates a deformation dataset for all part instances
	/// Bumps dataset reference count if the dataset already exists
	void createDeformation(
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const cowListInt& activeSectors = cowListInt()
	);

	/// hold a key for all instances/steps/frames
	void holdKey(const odmKeyRef&,
		odmCacheTypeEnm cache_type);

	///checks if a key is held for all instances/steps/frames
	bool isKey(const odmKeyRef& key,
		odmCacheTypeEnm cache_type);

	/// Creates a dataset of the specified variable for all part instances
	/// Bumps dataset reference count if the dataset already exists
	///
	void createDataSet(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const cowListInt& activeSectors = cowListInt(),
		bool contourCriticalPlies = false);

	/// Creates an Orientation of the specified CsysKey
	void createOrientation(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmCsysKeyRef& csysKeyRef,
		const dtuDatumCsys& csys);

	/// Returns true if the orientation has already been created
	bool orientationExists(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmCsysKeyRef& csysKeyRef) const;

	/// Returns a pointer to the orientation 
	const odmOrientation* constGetOrientation(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmCsysKeyRef& csys) const;
	/// hold an orientation data set, to prevent it from being removed
	void holdOrientation(const odmCsysKeyRef& variable,
		int stepIndex,
		bool userStep,
		int frameIndex);

	/// Release an orientation data set: removes it if it is not held
	void releaseOrientation(const odmCsysKeyRef& variable,
		int stepIndex,
		bool userStep,
		int frameIndex);

	/// release a key for all instances/steps/frames
	void releaseKey(const odmKeyRef&,
		odmCacheTypeEnm cache_type);

	/// release all keys for a cache
	void releaseCache(odmCacheTypeEnm cache_type = odm_ALL_CACHE);

	/// return the reference count for a cached key
	int cacheReferenceCount(const odmKeyRef& key,
		odmCacheTypeEnm cache_type = odm_ALL_CACHE) const;

	/// release the cache for all variables using a given csys
	void releaseCacheForCSYS(const QString& csysName);

	/// release all datasets associated with given key
	void releaseAllDataSets(const odmKeyRef&);

	/// scrub all the datasets to remove any that are no longer held
	void scrubDataSets();

	/// hold a data set, to prevent it from being removed
	void holdDataSet(const odmKeyRef& variable,
		int stepIndex,
		bool userStep,
		int frameIndex);

	/// Release a data set: removes it if it is not held
	void releaseDataSet(const odmKeyRef& variable,
		int stepIndex,
		bool userStep,
		int frameIndex);

	/// Returns a vector from a vector dataset
	bool getVector(
		const odmInstance& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		int index,
		odmVector& vec,
		bool allow2ndChance = false
	) const;

	/// Returns true if the dataset has already been created
	bool dataSetExists(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmKeyRef& variable) const;

	/// Returns true if the dataset has already been created on Instance
	bool dataSetExistsInInstance(int stepIndex,
		bool userStep,
		int frameIndex,
		int instanceIndex,
		const odmKeyRef& variable) const;

	/// Creates a rotation dataset of the specified variable
	void createRotation(int stepIndex,
		bool userStep,
		int frameIndex,
		omiBlkBitVect instanceMask,
		const odmVariableRef& variable);

	/// Return the specified rotation vector set
	bool getRotation(
		const odmInstance& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		int index,
		const odmVector& scale,
		odiCQuaternion3dDataArray& quat,
		bool allow2ndChance = false,
		const odmVariableRef* var2 = NULL
	) const;

	/// Return the number of rotations
	int numRotations(const odmInstance& instance,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable) const;

	/// Return true if the deformation field is complete, false otherwise
	bool isDataSetComplete(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const omiBlkBitVect& instanceBitVec,
		bmeFEMListSet** activeItems) const;

	/// Returns the bounding box of the extruded coordinates
	void getExtrudedBounds(int stepIndex,
		const omiBlkBitVect& instanceBitVec,
		float extrudeDeption,
		float extrudeFraction,
		odmVectorSetRange& bounds) const;

	/// Returns the bounding box of the extruded coordinates
	void getExtrudedDeformedBounds(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const odmVector& scale,
		const omiBlkBitVect& instanceBitVec,
		float extrudeDeption,
		float extrudeFraction,
		odmVectorSetRange& bounds) const;

	/// Returns the bounding box of the swept coordinates
	void getSweptBounds(int stepIndex,
		const omiBlkBitVect& instanceBitVec,
		float startAngle,
		float endAngle,
		int numSegment,
		odmVectorSetRange& bounds) const;

	/// Returns the bounding box of the swept deformed coordinates
	void getSweptDeformedBounds(int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable,
		const odmVector& scale,
		const omiBlkBitVect& instanceBitVec,
		float startAngle,
		float endAngle,
		int numSegment,
		odmVectorSetRange& bounds) const;

	/////////////////////

	/// Returns the instance transform
	const g3dXForm& constGetInstanceXform(const odmInstance& instance, int sectorIndex) const;

	/// Returns the index of the user step specified by name
	int findStepIndex(const QString& name, bool isUserStep) const;

	/// Creates a new user step for all part instances
	void createUserStep(const QString& name,
		const resStepShortcut& resShortcut);

	/// Returns true if the user frame exists; false otherwise
	bool userFrameExists(int stepIndex,
		int frameIndex) const;

	/// Create user frames for the specified step
	void createUserFrames(int stepIndex);

	/// Returns the total number of frames in the model (num part instance*num step/frames)
	int getNumFramesInModel() const;
	int getNumFramesInStep(int stepIndex, bool userStep) const;

	int getNumSteps(bool userStep) const;
	const odmStep* getStep(int stepIndex, bool userStep) const;

	bool getFrameShortcut(int instIndex, int stepIndex, bool userStep,
		int frameIndex, resFrameShortcut& frameShortcut) const;

	void getFrameLabel(QString&, int stepIndex, bool userStep, int frameIndex) const;

	void releaseFrame(int, int);

	/////////////////////
	bool hasExcludedElems(int stepIndex) const;
	bool hasExcludedElems() const;

	bool hasBeamLikeElements() const;

	/// Returns a beam normal for the specified element
	void getBeamNormal(
		const QString& instName,
		int stepIndex,
		int frameIndex,
		int classIndex,
		int elementIndex,
		odmQuaternion& quat
	) const;

	///create an odmVariable for any associated data for a given variable
	odmVariable* createAssociatedVariable(
		const odmVariableRef& var, 
		int stepIndex,
		bool isUserStep, 
		int fieldKey
	) const;

	///Gets the base coordinates for a given node
	void getBaseCoord(
		const odmInstance& instance,
		int stepIndex,
		int,
		int nodeId, 
		odmVector& vec
	) const;

	dtuNodesCoordPackage QueryCoords(const dtuNodesPackage& nodes,
		const g3dVector& dmag,
		bool useDeformed,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef&) const;

	dtu6dofNodeCoord QueryCoords(int meshIndex,
		int nodeLabel,
		const g3dVector& dmag,
		bool useDeformed,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable) const;

	///Gets the nodescoordpackage for a given frame
	void queryCoords(const dtuNodesPackage& nodes,
		bool userStep, int stepIndex, int frameIndex,
		const odmVariableRef& variable,
		const odmVector& scale, bool useDeformed, bool original,
		odmVector* vec
	) const;

	///Gets the translation and rotation of a node for a given frame
	void queryCoords(const odiKBaseInstanceShortcut& instanceSC, int nodeId,
		bool userStep, int stepIndex, int frameIndex,
		const odmVariableRef& variable,
		const odmVector& scale, bool useDeformed, bool original,
		odmVector& vec, odmQuaternion& quat, int sectorIndex,
		const odmVariableRef* var2 = NULL
	) const;

	///Gets the transformation matrix for a display body 
	bool getDisplayBodyXform(const odiKBaseInstanceShortcut instanceSC,
		bool userStep, int stepIndex, int frameIndex,
		const odmVariableRef& variable,
		const odmVector& scale, bool useDeformed,
		g3dXForm& dBodyXForm
	) const;

	/// Adpots a created dataset
	void adoptDataSet(const odiKBaseInstanceShortcut& instanceSC,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmKeyRef& dataKey,
		odmDataSet* dataSet);


	/// Return true if the instance is a display body, false otherwise
	bool isDisplayBody(
		const odiKBaseInstanceShortcut instanceSC,
		int sectorIndex
	) const;

	/// Return true if the model has a display body, false otherwise
	bool hasDisplayBody() const;

	void getFrameVarDescMap(
		int stepIndex,
		bool userStep,
		int frameIndex,
		utlBtreeString2Ptr&,
		utlBtreeString2Int*
	) const;

	const odmBtreeString2Ptr& getVariableDescMap(int stepIndex,
		bool userStep,
		int frameIndex) const;
	const utlBtreeString2ListString* getRawVariableDescMap(int stepIndex,
		int frameIndex) const;

	int getTotalVar(int stepIndex, bool userStep, int frameIndex, bool isRaw) const;

	bool checkVariableAvailability(int stepId,
		bool userStep,
		int frameId,
		const odmVariable&) const;

	bool checkVariableAvailability(int stepId,
		bool userStep,
		int frameId,
		const QString&) const;

	const odiCVariableDesc& getVariableDesc(
		int stepIndex,
		bool userStep,
		int frameIndex,
		const QString& varLabel,
		resOutputPositionEnm outputPos = res_UNDEFINED_POSITION
	) const;

	const odiCVariableDesc& getStepVariableDesc(int stepIndex,
		bool userStep,
		const omiBlkBitVect& frame_mask,
		const QString& varLabel,
		resOutputPositionEnm outputPos = res_UNDEFINED_POSITION) const;

	const odiCVariableDesc& getOrientVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	const odiCVariableDesc& getNodalForceVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	const odiCVariableDesc& getStressVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	const odiCVariableDesc& getHeatFluxVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	const odiCVariableDesc& getSectionForceVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	const odiCVariableDesc& getSectionMomentVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	const odiCVariableDesc& getConnectorVarDesc(int stepIndex,
		bool userStep,
		int frameIndex) const;

	/// Print Cache
	QString printCache(int level, odmCacheTypeEnm cache_type) const;

	///Returns true if a valid step, frame was found for the given time value,
	/// the time scale is taken into account 
	bool getStepFrame(float time, int& stepIndex, int& frameIndex,
		const odmVariableRef& varRef1,
		const odmVariableRef& varRef2,
		bool isOrient, bool checkOutOfRange) const;
	bool getAnalysisPeriod(float& minTime, float& maxTime) const;
	void setActiveFrames(int size, omiBlkBitVect** activeFrames);
	bool setActiveFrames(const QString& stepName, bool activate);
	bool setActiveFrames(const QString& stepName, int frameIndex,
		bool activate);
	omiBlkBitVect** getActiveFrames(int& size) const;
	int getNumActiveFrames() const;

	///Gets the first active frame starting at nextStepIndex
	///for nextStepIndex==0 it will find the first active frame
	bool FirstFrame(int& nextStepIndex, int& nextFrameIndex) const;
	bool LastFrame(int& nextStepIndex, int& nextFrameIndex) const;
	bool NextFrame(int curStepIndex, int curFrameIndex,
		int& nextStepIndex, int& nextFrameIndex) const;
	bool PrevFrame(int curStepIndex, int curFrameIndex,
		int& nextStepIndex, int& nextFrameIndex) const;
	bool NextFrame(int fIdx, int& nextStepIndex, int& nextFrameIndex,
		bool getTime, float& time, bool checkOutOfRange) const;
	bool PrevFrame(int fIdx, int& nextStepIndex, int& nextFrameIndex,
		bool getTime, float& time, bool checkOutOfRange) const;
	void getFrameTimes(int stepIndex, bool userStep,
		cowListFloat& frameValues) const;
	float getTotalTime(int stepIndex, bool userStep, int frameIndex) const;
	/// Returns the user defined period, the reference period
	float getStepPeriod(int stepIndex, float& refPeriod) const;
	/// Sets the user defined period for a given step
	void setStepPeriod(int stepIndex, float period);
	void resetStepPeriods();
	/// Returns the step time
	float getStepTime(int stepIndex) const;
	void getStepLabel(int stepIndex, bool userStep, QString& stepLabel) const;
	void getStepDescription(int stepIndex, bool userStep, QString& stepDescription) const;
	/// Returns the default step time
	float getDefaultStepTime(int stepIndex) const;
	void updateDefaultTotalTime();
	void updateTotalTime();

	int getOptimizationStepId() const;

	/*
	static void DeduceSectionLayerList(const odiKBaseInstance& baseInstance,
	int classIdx,
	cowListInt& clsElemIds,
	kseCSectionLayerList& layers);
	*/
	static void TotalShellThickness(const odiKBaseInstance&,
		int classIdx,
		int clsElemIdx,
		float& thickness);
	static void BulkShellThickness(const odiKBaseInstance& baseInstance,
		float* thicknesses,
		float* offsets,
		omiBlkBitVect& compositeShellElems);

	void setStackDirection() const
	{
		if (m_needStackDir)
		{
			odmModel* ncthis = const_cast<odmModel*>(this);
			ncthis->setInstStackDirection();
		}
	}
	void GetAllPlyLabels(cowListString&) const;

	int processPly(const QString& plyLabel) const;

	odmFreeBodyData* createFreeBodyData(const odmFreeBodyKeyRef& key,
		int stepIndex,
		int frameIndex);
	const odmFreeBodyData* getFreeBodyData(const odmFreeBodyKeyRef& key,
		int stepIndex,
		int frameIndex) const;

	int RegularInstanceId(int i, bool isSector) const;
	int SectorIndex(int i, bool isSector) const;
	int getNumRegularInstances() const { return m_numRegularInstances; }
	bool hasSectorDefinition() const { return m_numInstances != m_numRegularInstances; }
	int maxNumDim() const { return m_maxNumDim; }

public:
	void buildStepData(odiCStepFrameDescList&);

public: // Not exported

	/// Returns a const reference to the requested instance
	const odmInstance* constGetInstanceFromPath(const QString&, int) const;
	const odmInstance* constGetInstanceFromName(const QString&) const;
	const odmInstance* constGetInstanceFromMeshId(int indx) const;
	const odmInstance* constGetInstance(int indx) const;

	odmBtreeString2Ptr& varDescMap(bool userStep)
	{
		return userStep ? m_userVarDescMap : m_varDescMap;
	}
	odmVariableDesc*& orientVariable(bool isComplex)
	{
		return isComplex ? m_cmplxOrientVariable : m_orientVariable;
	}

	const odmCategory* category(unsigned int id) const
	{
		return (id < m_numCategories ? m_categoriesList[id]->Category() : 0);
	}
	int numCategories() const
	{
		return m_numCategories;
	}

	void buildCatLbl2IdMap(utlBtreeString2ListInt&) const;
	const int* catInClass(int meshId, int classId, int& numCat) const;

	utlBtreeInt2Ptr& class2CatIdMap() { return m_class2CatIdsMap; }
	utlBtreeString2Int& plyName2IdMap() { return m_plyName2IdMap; }

	const cowListString& plyNames() const
	{
		if (m_plyNames.Length() == 0 && m_plyName2IdMap.Size() > 0)
			buildPlyNamesLst();
		return m_plyNames;
	}
	int plyIdFromPlyName(const QString& name) const
	{
		return m_plyName2IdMap.ConstGet(name);
	}
	const int* ply2CatLocArray() const
	{
		return m_plyName2CatLocArray;
	}
	const int* ply2CatPosArray() const
	{
		return m_plyName2CatJagArray;
	}

	// this method should reside in a utils class
	static void BuildCategorySpecList(odiCCategorySpec**& catSpecList,
		int& numCatSpec,
		const odiCCategoryDescMap& catDescMap,
		const odmModel* model,
		bool allSections = false);

public:
	bool hasSupportedShape() const { return m_hasSupportedShape; }

private:

	/// Private destructor, deleted by odmModelCat
	~odmModel();

	/// Private constructor, instantiated by odmModelCat
	odmModel(const QString&, const QString&, int, odmModelAccess*);

private:
	odmModel(const odmModel&);
	odmModel& operator=(const odmModel& rhs);
private:
	void clean();
	void update();

public:
	bool initInstances(
		int numAssyInstance,
		int numPartInstance,
		int numberOfSectors,
		int numUserElems,
		int numUserNodes,
		int maxNumDim,
		bool canSweep,
		bool canExtrude,
		bool hasUnsupportedShape
	);

	void insertInstance(
		odmInstance* instance,
		const QString& path,
		const QString& name,
		int sectorIdx,
		int idx
	);

	void createCategoryLists(const odmCategoryTree&, int, int);
	void buildModelVarDescList() const;

	bool instanceHasRotation(int meshIndex) const;

	void getDeformedCoordRange(
		const odmDataSet* coords,
		const odmDataSet* deformations,
		const bmeFEMNodeList* nodeBitVec,
		const odmVector& scale,
		odmVectorSetRange& range,
		float len
	) const;

	/// Returns a reference to the requested instance
	odmInstance* getInstance(int indx);
	void setInstanceObjIds();
	/// Overwrite native deformations with scoped deformations
	void processInstWithScopedData(int instWithScopedData,
		int stepIndex,
		bool userStep,
		int frameIndex,
		const odmVariableRef& variable);

	/// Returns a reference to the coordinates (base or caxa)
	const odmDataSet& constGetThickShellCoordsBot(const odmInstance& inst,
		int stepIndex, int region) const;
	const odmDataSet& constGetThickShellCoordsTop(const odmInstance& inst,
		int stepIndex, int region) const;

	bool variableIsNull(const odmVariableRef&) const;

	void activateAllFrames();

	bool isVariableAvailable(
		const odmFrame& frame,
		const odmVariable& ref,
		bool isOrient
	) const;

	const odiCVariableDesc& getDefVarDesc(
		int stepIndex,
		bool userStep,
		int frameIndex,
		int count
	) const;

	void buildPlyNamesLst() const;
	void setInstStackDirection();

public:
	omuPrimitive* getAsPrimitive() const;

private:
	QString m_path; // 8, 1
	QString m_fileName; // 24, 3; 32, 4
	QString m_key; // 40, 5; 58, 6
	int m_type; // 56, 14

	odmInstanceMap m_instancePathMap; // 64
	odmInstanceMap m_instanceNameMap; // 80
	int* m_instanceIds; // 96, 12
	odmInstance** m_instances; // 104, 13
	int m_numInstances; // 112, 28
	int m_numRegularInstances; // 116, 29
	int m_numUserElem; // 120, 30
	int m_numUserNode; // 124, 31
	int m_maxNumDim; // 128, 32
	odmVariableRef m_nullVariable; // 136
	odmKeyRefCacheTree m_keyCache; // 152
	odmModelAccess* m_modelAccess; // 184, 23
	int m_activeFramesSize; // 192, 48
	omiBlkBitVect** m_activeFrames; // 200, 25

	odmBtreeString2Ptr m_varDescMap; // 208
	odmBtreeString2Ptr m_userVarDescMap; // 232
	rgnCSetDataList m_setList; // 256
	bool m_hasNonActiveClasses; // 336

	odiCVariableDesc m_dummyVariable; // 344
	odmVariableDesc* m_orientVariable; // 600, 75
	odmVariableDesc* m_cmplxOrientVariable; // 608, 76

	odmCategoryRef** m_categoriesList; // 616, 77
	int m_numCategories; // 624, 156
	utlBtreeInt2Ptr m_class2CatIdsMap; // 632, 79
	utlBtreeString2Int m_plyName2IdMap; // 656
	cowListString m_plyNames; // 672
	int* m_plyName2CatLocArray; // 704, 88
	int* m_plyName2CatJagArray; // 712, 89
	omiBlkBitVect* m_excludedElems; // 720, 90
	bool m_needStackDir; // 728
	bool m_needInstanceObjIds; // 729

	bool m_isObsolete; // 730
	bool m_canSweep; // 732
	bool m_canExtrude; // 733
	bool m_hasSupportedShape; // 734

};

#endif // #ifndef odmModel_h