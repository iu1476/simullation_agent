#ifndef odmDataSet_h
#define odmDataSet_h

//
// SECTION: System includes
//
#include <float.h>
//
// Begin Local includes
//
#include <omiBlkBitVect.h>
#include <utfResEnum.h>
#include <g3dPoint.h>
#include <odiCCategoryDesc.h>
#include <odmBaseDefs.h>
#include <odmBaseDataSet.h>
#include <odmDataSetRange.h>
#include <odmRegionKey.h>
#include <odmVariable.h>
#include <odiKBaseInstanceShortcut.h>
#include <odiKElementClassShortcut.h>
#include <odiKElementClassListShortcut.h>
#include <cowListUint.h>
#include <cowListInt.h>

//
// SECTION: Forward declarations
//
class odmElementClassMap;
class odmRegion;
class odiKMesh;
class odmInstance;
class odmValues;
class odmFrame;
class resFieldFrame;
class odiKElementClass;
class odmDataSet;
class bmeMesh;
class bmeFEMNodeList;
class bmeFEMElemList;
class bmeFEMList;

typedef bool (*odmGetValueFuncPtr)(
	const odmDataSet* dataSet,
	int nodeId,
	int eClass,
	int elementInClass,
	int locInElement,
	int surfId,
	int locInSurf,
	float* val,
	bool& averaged,
	bool backSide
	);



class odmDataSet : public odmBaseDataSet
{

public: // Exported methods

	/// Destructor
	virtual ~odmDataSet();

	/// Return the number of items
	int getLength() const { return m_length; }

	/// Return true if the set/eClass is empty
	bool empty(int eClass = -1) const;

	/// Returns the type of the dataset
	odmDataTypeEnm getDataType() const { return static_cast<odmDataTypeEnm>(m_dataFlags & odm_TYPE_MASK); }

	/// Returns the position of the dataset
	odmPositionEnm getDataPosition() const { return static_cast<odmPositionEnm>(m_dataFlags & odm_POSITION_MASK); }

	/// Returns the width of the dataset
	int getWidth(int eClass = -1) const;

	int getClassStride(int eClass) const;

	/// Returns true if dataset has any missing entries
	bool hasPartialData() const { return m_completeness == res_FIELD_PARTIAL; }

	resFieldCompletenessEnm getCompleteness() const { return m_completeness; }

	/// Returns the dataset as an array; should only be used for nodal data
	const float* constGetArray() const { return m_values; }

	bool hasValues() const { return m_values; }

	bool isNodeAveraged(int node) const { return m_averageVec.GetBit(node); }

	omiBlkBitVect& getAverageVec() { return m_averageVec; }

	/// Returns true if items in dataset identified by bit vector do not consist of any missing entries
	bool isFieldComplete(const bmeFEMList& activeItems) const;

	/// Returns true if dataset does not consist of any missing entries
	bool isFieldComplete(int eClass = -1) const;

	/// Returns true if the entry is missing in the dataset
	bool isIncomplete(int i) const { return m_partialIdx && m_partialIdx[i] == -1; }

	void setIncomplete(int i);

	/// Returns true if data is held in nodal region format; access requires node id and region
	bool isNodalRegionFormat() const { return hasFlag(odm_NODAL_REGION); }

	/// Returns true if data is held in element location format; 
	bool isElementLocFormat() const { return hasFlag(odm_ELEMENT_LOC_MASK); }

	/// Returns true if data is held in nodal format; access requires just node id
	bool isNodalFormat() const { return hasFlag(odm_NODAL); }

	// Returns true if data is a surface field
	bool isSurfaceField() const { return hasFlag(odm_SURFACE_FIELD); }

	/// Returns true if dataset contains complex values
	bool isComplex() const { return hasFlag(odm_COMPLEX); }

	/// Returns true if dataset contains both real and imaginary components
	bool isComplexProcessed() const { return hasFlag(odm_COMPLEX_PROCESSED); }

	bool isComplexPair() const
	{
		return hasFlag(odm_COMPLEX) && !hasFlag(odm_COMPLEX_PROCESSED);
	}

	unsigned int getComplexFlags() const
	{
		return m_dataFlags & odm_COMPLEX_MASK;
	}

	//sets complex flag and m_imagValues to the mid-point
	void setComplex();

	/// Returns true if dataset is in engineering tensor format
	bool isEngineeringTensor() const { return hasFlag(odm_ENGINEERING_TENSOR); }

	/// Returns true if the dataset should be clamped at 0
	bool isClampedAtZero() const { return hasFlag(odm_CLAMP_ZERO); }

	/// Returns the position within an element of the data in the dataset(odmINTEGRATION_POINT, odmELEMENT_NODAL or odmCENTROIDAL)
	odmPositionEnm getPosition() const;

	bool atIntegrationPoint() const { return hasFlag(odm_ELEMENT_INT_POINT); }
	bool atElementNode() const { return hasFlag(odm_ELEMENT_NODAL); }
	bool atElementFace() const { return hasFlag(odm_ELEMENT_FACE); }
	bool atCentroid() const { return hasFlag(odm_ELEMENT_CENTROID); }

	/// Returns true if dataset is a tensor
	bool isTensor() const { return hasFlag(odm_GENERIC_TENSOR_TYPE); }

	/// Returns true if dataset is a vector
	bool isVector() const { return hasFlag(odm_VECTOR_TYPE); }

	/// Returns true if dataset is a quaternion
	bool isQuaternion() const { return hasFlag(odm_QUATERNION_TYPE); }

	/// Returns true if dataset is a scalar
	bool isScalar() const { return hasFlag(odm_SCALAR_TYPE); }

	/// Returns the bounding box of the all the values in the set
	bool getBounds(odmDataSetRange& bounds) const;

	/// Returns the bounding box of the requested nodal values
	bool getBounds(const bmeFEMNodeList& activeNodes,
		odmDataSetRange& bnds) const;

	/// Returns the bounding box of the requested element values
	bool getBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	virtual bool getIntegers(const bmeFEMElemList& activeElems,
		omiBlkBitVect&) const;

	/// Returns the bounding box of a contiguous range of values
	bool getBounds(int start, int end, odmDataSetRange& bnds) const;

	/// Returns the bounding box of the all the values in the complex set
	bool getComplexBounds(odmDataSetRange& bounds) const;

	/// Returns the bounding box of the requested complex nodal values
	bool getComplexBounds(const bmeFEMNodeList& activeNodes,
		odmDataSetRange& bnds) const;

	/// Returns the bounding box of the requested complex element values
	bool getComplexBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	virtual void syncOrientation(const odmVariable& var) {}
	virtual void xformCsys(const odmFrame* frame,
		const odmVariable& var,
		const odiKElementClassListInElementDataShortcut* eClassListSC = NULL) = 0;

	virtual void xformCsysClass(const odmFrame* frame,
		const odmVariable& var,
		int eClass) = 0;

	/// Returns true if thas dataset has a child dataset
	bool hasChildDataSet() const { return m_childDataSet != 0; }

	/// Returns a const pointer to a child dataset.
	const odmDataSet* constGetChildDataSet() const { return m_childDataSet; }

	/// Returns a const pointer to associated cyclic symmetry dataset
	odmDataSet* getChildDataSet() const { return m_childDataSet; }

	/// Adopts the childDataSet
	void adoptChildDataSet(odmDataSet*);
	void changeCustody(odmDataSet* newParent);

	bool hasSiblingDataSet() const { return m_siblingDataSet != 0; }
	const odmDataSet* constGetSiblingDataSet() const { return m_siblingDataSet; }
	odmDataSet* getSiblingDataSet() const { return m_siblingDataSet; }
	void gainSiblingDataSet(odmDataSet*);

	bool hasCousinDataSet() const { return m_cousinDataSet != 0; }
	const odmDataSet* constGetCousinDataSet() const { return m_cousinDataSet; }
	odmDataSet* getCousinDataSet() const { return m_cousinDataSet; }
	void gainCousinDataSet(odmDataSet*);

	bool getCentroidValue(int eClass,
		int elementInClass,
		float* val) const;

	bool getNodeValue(int node,
		int region,
		float* val) const;

	bool getElementValue(int eClass,
		int elementInClass,
		int locInElement,
		float* val) const;

	bool getDataSetValue(int nodeId,
		int eClass,
		int elementInClass,
		int locInElement,
		int surfId,
		int locInSurf,
		float* val,
		bool& averaged) const;

	bool getNodalValues(int nodeId,
		odmValues& values) const;

	bool getElementValues(int eClass,
		int elementInClass,
		odmValues& values) const;

	const float* getElementClassArray(int eClass) const;

	/// Operators
	virtual odmDataSet& operator+=(const odmDataSet& rhs);
	virtual odmDataSet& operator-=(const odmDataSet& rhs);
	virtual odmDataSet& operator*=(const odmDataSet& rhs);
	virtual odmDataSet& operator/=(const odmDataSet& rhs);

	virtual odmDataSet& operator+=(float rhs);
	virtual odmDataSet& operator-=(float rhs);
	virtual odmDataSet& operator*=(float rhs);
	virtual odmDataSet& operator/=(float rhs);

	virtual odmDataSet& negate();
	virtual odmDataSet& absolute();
	virtual odmDataSet& power(float p);

	/// Adopts an array defined for size entities.
	/// The calling method is in charge of correct allocation and size.
	void adoptArray(int size, float* array);

	/// Returns a value
	const float* getValuePtr(int index) const
	{
		if (m_partialIdx)
			return m_partialIdx[index] == -1 ? NULL :
			m_values + m_partialIdx[index];
		return (m_values ? m_values + (index * m_constantWidth) : 0);
	}

	float* getValPtr(int index)
	{
		if (m_partialIdx)
			return m_partialIdx[index] == -1 ? NULL :
			m_values + m_partialIdx[index];
		return (m_values ? m_values + (index * m_constantWidth) : 0);
	}

	/// Returns an imaginary value 
	const float* getImagValuePtr(int index) const
	{
		if (m_partialIdx)
			return m_partialIdx[index] == -1 ? NULL :
			m_imagValues + m_partialIdx[index];
		return (m_imagValues ? m_imagValues + (index * m_constantWidth) : 0);
	}

	float* getImagValPtr(int index)
	{
		if (m_partialIdx)
			return m_partialIdx[index] == -1 ? NULL :
			m_imagValues + m_partialIdx[index];
		return (m_imagValues ? m_imagValues + (index * m_constantWidth) : 0);
	}

	const int* constGetPartialArray() const { return m_partialIdx; }

	/// Returns a pointer to the region data
	const odmRegion* constGetRegion() const { return m_region; }

	///Returns a pointer to the appropriate get... method
	odmGetValueFuncPtr getValueFunc() const { return m_getValueFunc; }

	void setGetValueFunc(odmGetValueFuncPtr val) { m_getValueFunc = val; }

	bool getVector(int idx, odmVector& vec) const;

	virtual bool isDeformation() const { return false; }
	virtual QString Describe(int level, int shift) const;

	bool isRebar() const { return m_isRebar; }
	bool is3d() const { return m_is3d; }
	odmVectorSetType vectorSetType() const { return m_vectorSetType; }

	void setScalarMethod() const;

public:
	/// Returns the values at the first numNodes element nodes
	/// numNodes may not exceed the stride of the class 
	/// i.e may include virtual facecenter and element center nodes
	float* getElementScalars(int eClass,
		int elementInClass,
		int numNodes,
		const int* conn
	) const;

	/// Returns the values at the first numNodes element nodes and average flag
	/// numNodes may not exceed the number of nodes per element of the class
	/// no virtual nodes!!
	float* getElementScalars(
		int eClass,
		int elementInClass,
		int numNodes,
		const int* conn,
		unsigned int& average
	) const;
	
public: // Non-exported methods

	/// Constructor
	odmDataSet(odmDataTypeEnm dataSetType,
		int width,
		odmPositionEnm format,
		int size = 0,
		float initVal = shp_NotSuppliedReal32,
		resFieldCompletenessEnm completeness = res_FIELD_FULL,
		odmElementClassMap* emp = NULL);


	/// Empty the dataset 
	virtual void setClassEmpty(int ec);
	virtual void setClassFull(int ec);
	virtual void setEmpty();

	/// Populate the whole set from an array
	void setArray(int len, int width, const float* v);

	/// Returns the dataset array
	float* getArray() { return m_values; }

	///provide an array for this class to adopt
	void setValues(float* vals) { m_values = vals; }

	/// Intialialize all dataset components 
	void initialize();
	void setInitialValue(float val) { m_initialValue = val; }
	float getInitialValue() const { return m_initialValue; }

	virtual bool setData(const resFieldFrame& fieldFrame,
		const odmVariable& variable,
		const odmInstance& inst,
		int locIndex,
		const odiKElementClassShortcut eClassSC,
		int eClassIndex,
		bool extrapRequired,
		const bmeFEMElemList* elist) = 0;

	virtual bool setData(const resFieldFrame& fieldFrame,
		const odmVariable& variable,
		const odmInstance& inst,
		const odiCCategoryDesc* catDesc,
		const odiKElementClassShortcut eClassSC,
		int eClassIndex,
		bool extrapRequired,
		int* criticalPliesArray);

	// <<<=== Computations ===>>>

	void clampAtZero();

	void compute(const odmVariable& variable, odmDataSet* outSet);

	virtual void computeInvariant(const odmVariable& variable,
		odmDataSet* outSet) const;

	virtual void extractComponent(const odmVariable& variable,
		odmDataSet* outSet) const;

	virtual void average(
		const odmVariable& variable,
		const odmInstance& inst,
		const bmeFEMElemList* excludedElems,
		const bmeFEMElemList* xfemElems,
		const odmDataSet* lsData,
		odmDataSet** outSet,
		bool
	) = 0;

	const odmElementClassMap* constGetElementClassMap() const { return m_eClassMap; }
	odmElementClassMap* getElementClassMap() { return m_eClassMap; }

	/// Sets a pointer to the nodal region map (created in the the odmModel)
	virtual void setRegion(const odmRegion* rgn) { m_region = rgn; }

	virtual odmDataSet* buildScalarSet(
		const odmVariable& variable,
		bool = false,
		bool = false
	) const = 0;

	/// Adopt previously allocated (malloc'ed) values
	void adopt(odmElementClassMap* map,
		int cnt,
		int* partials,
		int size,
		float* newData
	);

	virtual int getDataWidth(int index = -1) const;

	void ConfirmCompleteness();
	bool hasFlag(unsigned int flag) const { return m_dataFlags & flag; }
	void setFlag(unsigned int flag);

	int imaginaryOffset() const { return m_arraySize >> 1; }

	void processComplexValues(const odmVariable& var);

	/// Make a copy of this dataset
	virtual odmDataSet* deepCopy() const = 0;

	/// adjust dataset for XFEM crack zone based on levelset
	void setXFEMNodeData(const odmDataSet* levelSet,
		const odmDataSet* phantomData,
		odmXfemTypeEnm xfemType);
	void setXFEMElemData(const bmeFEMElemList* elems,
		const odmDataSet* phantomData);
	void setXFEMAverageData(const odmDataSet* plusData,
		const odmDataSet* levelSet);

public:
	void resultantForces(
		const bmeMesh* mesh,
		const omiBlkBitVect& nodelist,
		const omiBlkBitVect& elemlist,
		bool prescribedSummationPoint,
		const g3dPoint& summationPoint,
		odmVector& resultant_force,
		odmVector& resultant_moment,
		odmVector& realCentroid,
		odmVector& exagCentroid,
		odmVector& origCentroid,
		int& numNodesContributingToCentroid,
		bool& incompleteNforc,
		const odmDataSet& nodalCoords,
		const odmDataSet& exaggeratedCoords,
		const odmDataSet& originalCoords,
		const odmDataSet& nodalNormals
	) const;

protected:
	/// Invalidates the bounds
	void invalidateBounds();

	// Compute the bounds of all the values in the dataset
	void processFullBounds();


	bool sameFormat(const odmDataSet& dataset) const;


	/// Allocate storage
	void setSize(int arraysize, int len);

	void makePartial();

	bool computeElementLocBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	bool computeNodalRegionBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	bool computeElemNodalBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	bool computeNodalBounds(const bmeFEMNodeList& activeNodes,
		odmDataSetRange& bnds) const;

	bool computeComplexElemNodalBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	bool computeComplexNodalRegionBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	bool computeComplexElementLocBounds(const bmeFEMElemList& activeElems,
		odmDataSetRange& bnds) const;

	void processNodeCompleteness(const odmVariable& variable,
		const odmInstance& inst,
		resFieldCompletenessEnm& completeness,
		const bmeFEMNodeList* activeNodes);

	void processElemCompleteness(const odmVariable& variable,
		const odmInstance& inst,
		resFieldCompletenessEnm& completeness,
		bmeFEMElemList& activeElements,
		int eClass);
	/// Copy constructor
	odmDataSet(const odmDataSet& copy);

private: // Unimplemented methods 

	/// Assignment operator
	odmDataSet& operator=(const odmDataSet& rhs);

private:

	void freeData();

	odmDataSet* buildScalarSetForEnvelope(
		const odiKMesh& mesh,
		const odmVariable& variable
	) const;

private:

	static bool getScalarForNode(
		const odmDataSet* dataSet,
		int nodeId,
		int eClass,
		int elementInClass,
		int locInElement,
		int surfId,
		int locInSurf,
		float* val,
		bool& averaged,
		bool backSide
	);

	static bool getScalarForPartialNode(
		const odmDataSet* dataSet,
		int nodeId,
		int eClass,
		int elementInClass,
		int locInElement,
		int surfId,
		int locInSurf,
		float* val,
		bool& averaged,
		bool backSide
	);

	static bool getScalarForNodeRegion(
		const odmDataSet* dataSet,
		int nodeId,
		int eClass,
		int elementInClass,
		int locInElement,
		int surfId,
		int locInSurf,
		float* val,
		bool& averaged,
		bool backSide
	);

	static bool getScalarForPartialNodeRegion(
		const odmDataSet* dataSet,
		int nodeId,
		int eClass,
		int elementInClass,
		int locInElement,
		int surfId,
		int locInSurf,
		float* val,
		bool& averaged,
		bool backSide
	);

	static bool getScalarForElemNode(
		const odmDataSet* dSet, 
		int nodeId,
		int eClass, 
		int elementInClass,
		int locInElement, 
		int surfId,
		int locInSurf,
		float* val,
		bool& averaged, 
		bool topSide = false
	);

	static bool getScalarForPartialElemNode(
		const odmDataSet* dSet, 
		int nodeId,
		int eClass, 
		int elementInClass,
		int locInElement, 
		int surfId,
		int locInSurf, 
		float* val,
		bool& averaged, 
		bool topSide = false
	);

protected:
	unsigned int m_dataFlags; // 16, 4
	resFieldCompletenessEnm m_completeness; // 20, 5 full, partial, or empty
	int* m_partialIdx; // 24, 3 For partial datasets this is the map into m_values
	int m_startIdx; // 32, 8 , todo, check name
	int m_length; // 36, 9  number of items
	int m_arraySize; // 40, 10 number of items allocated
	int m_constantWidth; // 44, 11 number of components(i.e. vector==3)

	odmDataSet* m_childDataSet; // 48, 6 Child owned by this DataSet
	odmDataSet* m_siblingDataSet; // 56, 7
	odmDataSet* m_cousinDataSet; // 64, 8

	// data range
	bool m_boundsValid; // 72 True if the bounds are current
	odmDataSetRange m_fullBounds; // 80 The full range of the dataset
	bmeFEMList* m_boundSet; // 176, 22 Portion of set for which the range has been computed
	odmDataSetRange m_bounds; // 184 The data range of the items specified in m_boundSet

	float m_initialValue; // 280, 70 Initial value to set dataset after allocation
	omiBlkBitVect m_averageVec; // 288 Items that have been averaged

	odmElementClassMap* m_eClassMap; // 336, 42 Map to element nodal based results
	const odmRegion* m_region; // 344, 43 Region definition (not owned by this class)

	float* m_values; // 352, 44 The data
	// DO NOT DELETE m_imagValues!!!. It is a pointer to the middle of m_values
	float* m_imagValues; // 360, 45 The imaginary data

	odmGetValueFuncPtr m_getValueFunc; // 368, 46
	bool m_isRebar; // 376
	bool m_is3d; // 377
	odmVectorSetType m_vectorSetType; // 380, 95

	int* m_classValidForEnvelope; // 384, 48
	int m_numClassesForEnvelope; // 392, 98

	bool isEnvelopeBeingUsed(int eClass) const
	{
		return (m_classValidForEnvelope && m_classValidForEnvelope[eClass] != -1);
	}
};


#endif // #ifndef odmDataSet_h