#ifndef odpKScalarSet_h
#define odpKScalarSet_h

//
// Begin Local includes
//
#include <cowListInt.h>
#include <cowListFloat.h>
#include <resMatrixFlt.h>
#include <resFieldFrame.h>

#include <odiCOdmEnum.h>
#include <odmScalarSetRange.h>

#include <odpKDataSet.h>

//
// SECTION: Forward declarations
//
class odmVariable;
class odmValues;
class odmExtrapolateData;
class odpKTensorSet;

//
// SECTION: Class definition
//

typedef float odmScalar;

/**
 * Scalar data set.
 */

class odpKScalarSet : public odpKDataSet
{

public: // Exported methods

	/// Constructors
	odpKScalarSet(odmPositionEnm format = odm_NODAL,
		int size = 0,
		float initVal = shp_NotSuppliedReal32,
		resFieldCompletenessEnm completeness = res_FIELD_FULL,
		odmElementClassMap* emp = NULL
	);

	/// Set the value of an entry in the set
	void setScalar(int index, float v) 
	{
		float* ptr = getValPtr(index);
		if (ptr) *ptr = v;
	}

	/// Returns an entry from the set
	bool getScalar(int index, float& v) const 
	{
		const float* ptr = getValuePtr(index);
		if (ptr) 
		{
			v = *ptr;
			return true;
		}
		v = m_initialValue;
		return false;
	}

	/// Returns an entry from the set
	float operator[](int index) const 
	{
		const float* ptr = getValuePtr(index);
		return ptr ? *ptr : m_initialValue;
	}


	/// Returns a copy of this object
	odmDataSet* deepCopy() const;

	void xformCsys(
		const odmFrame* frame,
		const odmVariable& var,
		const odiKElementClassListInElementDataShortcut* eClassListSC = NULL
	) 
	{
		// do nothing
	}

	void xformCsysClass(
		const odmFrame* frame,
		const odmVariable& var,
		int eClass
	) 
	{
		// do nothing
	}

	/// Returns all element values and corresponding labels; to be used
	/// as a temporary workaround to provide averaging capability for DDAM.
	void getElementScalarsAndLabels(
		cowListFloat*& valueArray,
		cowListInt& labelArray,
		int& numValues,
		bool skipSolids
	) const;

	/// Returns the values at the first numNodes nodes of a given element face
	float* getFaceNodeScalars(int eClass,
		int elementInClass,
		int elementFace,
		const int* localElementNodeId,
		const int* globalNodeId,
		int numNodes,
		unsigned int& average,
		bool allValues) const;

	/// Returns the values at the first numNodes nodes of a given element face edge
	float* getElementEdgeScalars(int eClass,
		int elementInClass,
		int elementFace,
		int faceEdge,
		const int* localElementNodeId,
		const int* globalNodeId,
		int numNodes,
		unsigned int& averaged,
		bool allValues) const;

	/// Returns the value for a given face, of a given element
	float getFaceScalar(int eClass,
		int elementInClass,
		int elementFace) const;

	void takeAbsoluteValue();
	void permuteValues(const cowListInt& permuteArray);
	void dump(const QString& lbl) const;
	virtual bool getIntegers(const bmeFEMElemList& activeElems,
		omiBlkBitVect&) const;

public: // Non-exported methods

	/// construct an element nodal scalar set
	void extrapolate(const odmVariable& variable,
		const odmInstance& inst,
		odmDataSet** outSet) const;

	/// Set dataset from a resScalarFlt
	void setElemScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		int eClass,
		bool extrapRequired,
		const bmeFEMElemList* elist);
	void setElemScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		int eClass,
		odmExtrapolateData* extrapData,
		const bmeFEMElemList* elist,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);
	void setNodeScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		const bmeFEMNodeList* nlist);

	/// Destructor
	virtual ~odpKScalarSet();

	/// Populate dataset
	bool setData(const resFieldFrame& fieldFrame,
		const odmVariable& variable,
		const odmInstance& inst,
		int locIndex,
		const odiKElementClassShortcut eClassSC,
		int eClassIndex,
		bool extrapRequired,
		const bmeFEMElemList* elist);

	bool setData(const resFieldFrame& fieldFrame,
		const odmVariable& variable,
		const odmInstance& inst,
		const odiCCategoryDesc* catDesc,
		const odiKElementClassShortcut eClassSC,
		int eClassIndex,
		bool extrapRequired,
		int* criticalPlies);

	void buildElementClassMap(
		const bmeMesh* mesh,
		odmPositionEnm pos,
		bool includeFaceNodes
	);

	void average(
		const odmVariable& variable,
		const odmInstance& inst,
		const bmeFEMElemList* excludedElems,
		const bmeFEMElemList* xfemElems,
		const odmDataSet* lsData,
		odmDataSet** outSet,
		bool
	);

	void averageSurface(const odmVariable& variable,
		const bmeFEMElemList* excludedElems,
		const odmInstance& inst);

	void averageFaceCenter(const odmInstance& inst, double cmp);
	void averageFaceCenterByRegion(const odmInstance& inst,
		double cmp,
		const bmeFEMElemList& elemList);

	void processDiscontinuities(const odmVariable& variable, const odmInstance& inst,
		odmDataSet** outSet);

	void xformRigid(const odmFrame* frame, const odmVariable& var);

	void computeRMSMises(int numModes, const resMatrixFlt* matdata,
		odpKTensorSet* stress_set, float** stress_vals,
		const bmeFEMNodeList* activeNodes,
		const bmeFEMElemList* activeElems,
		bool rms_flag);

protected:
	void setFullScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance&,
		int num,
		int eClass,
		odmExtrapolateData* extrapData);

	void setPartialElemScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		int num,
		int eClass,
		odmExtrapolateData* extrapData,
		const bmeFEMElemList* activeElements);

	void setPartialNodeScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		int num,
		const odmInstance& inst,
		const bmeFEMNodeList* nodeList);

	void setFullScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance&,
		int num,
		int eClass,
		odmExtrapolateData* extrapData,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);

	void setPartialElemScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		int num,
		int eClass,
		odmExtrapolateData* extrapData,
		const bmeFEMElemList* activeElements,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);

	//Nodal data will do complex computation on read
	void setNodalComplexScalarData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		int num);

	void setSurfaceData(const odmVariable& variable,
		const resScalarFlt* resScalar,
		const odmInstance& inst,
		int eClass,
		const odiKElementClassShortcut eClassSC,
		const bmeFEMElemList* elist);

private:

	/// Copy constructor
	odpKScalarSet(const odpKScalarSet& copy);

	/// Assignment operator (unimplemented)
	odpKScalarSet& operator=(const odpKScalarSet& rhs);

};

#endif // #ifndef odmScalarSet_h