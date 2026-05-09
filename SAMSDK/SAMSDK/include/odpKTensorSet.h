#ifndef odmTensorSet_h
#define odmTensorSet_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odpKDataSet.h>
#include <resFieldFrame.h>

//
// SECTION: Forward declarations
//
class odpKScalarSet;
class odpKQuaternionSet;
class odmInstance;
class odmExtrapolateData;
class bmeFEMElemList;
class bmeFEMNodeList;

//
// SECTION: Class definition
//

/**
 * Tensor data set.
 */

class odpKTensorSet : public odpKDataSet
{

public: // Exported methods

	/// Constructor
	odpKTensorSet(
		odmPositionEnm format = odm_NODAL,
		int size = 0,
		float initVal = shp_NotSuppliedReal32,
		resFieldCompletenessEnm completeness = res_FIELD_FULL
	);

	odpKTensorSet(
		const odpKScalarSet& scalarSet,
		const odpKScalarSet& scalarSet2,
		const odpKScalarSet& scalarSet3,
		const odpKScalarSet& scalarSet4,
		const odpKScalarSet& scalarSet5,
		const odpKScalarSet& scalarSet6
	);

	/// Returns a tensor from the set
	bool getTensor(int dataIndex, int eClass, float* t) const;

	/// Make a copy of this dataset
	odmDataSet* deepCopy() const;

	/// Empty the dataset 
	void setClassEmpty(int ec);
	void setEmpty();

	/// Returns the width.
	/// Index is either region index, element class index or node ID depending on the format of the dataset
	int getDataWidth(int index) const;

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

	void average(
		const odmVariable& variable,
		const odmInstance& inst,
		const bmeFEMElemList* excludedElems,
		const bmeFEMElemList* xfemElems,
		const odmDataSet* lsData,
		odmDataSet** outSet,
		bool
	);

	bool asPrincipal() const { return m_asPrincipal; }
	void setAsPrincipal();

	void xformCsys(const odmFrame* frame,
		const odmVariable& var,
		const odiKElementClassListInElementDataShortcut* eClassListSC = NULL);

	void xformCsysClass(const odmFrame* frame,
		const odmVariable& var,
		int eClass);

	void xformToGlobal();
	void xformToGlobalClass(int eClass);

	/// Destructor
	virtual ~odpKTensorSet();

	/// create a scalar set ready for output from this
	virtual odmDataSet* buildScalarSet(
		const odmVariable& variable,
		bool encompassAllComponentsInvariants = false,
		bool allocateAll = false) const;

	static void compute3dPrincipal(
		const float* tensor,
		bool isEng,
		double* prin
	);

	static void transform2d(const double* quat,
		bool isEngTensor,
		double* tensor);

	static void transform3d(const double* quat,
		bool isEngTensor,
		double* tensor);

	const unsigned int* getTensorTypeFlags() const { return m_tensorTypeFlags; }
	void setTensorTypeFlags(unsigned int* flags);
	void setRegion(const odmRegion* rgn);

protected:
	/// Populate dataset
	void setTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance& inst,
		int eClass,
		bool extrapRequired,
		const bmeFEMElemList* elist);

	void setPlanarTensorData(
		const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance&,
		int num,
		int eClass,
		odmExtrapolateData* extrapData, 
		bool
	);

	void setSurfaceTensorData(
		const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance&,
		int num,
		int eClass,
		bool has33component,
		odmExtrapolateData* extrapData, 
		bool
	);

	void setFullTensorData(
		const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance&,
		int num,
		int eClass,
		odmExtrapolateData* extrapData,
		bool
	);

	void setPartialTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance& inst,
		int num,
		const bmeFEMElemList* activeElements,
		int eClass,
		bool has33component,
		odmExtrapolateData* extrapData);

	void setTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance& inst,
		int eClass,
		odmExtrapolateData* extrapData,
		const bmeFEMElemList* elist,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);
	void setPlanarTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance&,
		int num,
		int eClass,
		odmExtrapolateData* extrapData,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);
	void setSurfaceTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance&,
		int num,
		int eClass,
		bool has33component,
		odmExtrapolateData* extrapData,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);
	void setFullTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance&,
		int num,
		int eClass,
		odmExtrapolateData* extrapData,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);
	void setPartialTensorData(const odmVariable& variable,
		const resTensorFlt* resTensor,
		const odmInstance& inst,
		int num,
		const bmeFEMElemList* activeElements,
		int eClass,
		bool has33component,
		odmExtrapolateData* extrapData,
		int locId,
		float* maxThruElem,
		int* critPlyThruElem);

	void computeInvariant(const odmVariable& variable,
		odmDataSet* outSet) const;

	void extractComponent(const odmVariable& variable,
		odmDataSet* outSet) const;

	void computeMaxInPlanePrincipal(
		const odmVariable& variable,
		odpKScalarSet* outSet,
		bool
	) const;

	void computeMinInPlanePrincipal(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computeOutOfPlanePrincipal(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computeMaxPrincipal(
		const odmVariable& variable,
		odpKScalarSet* outSet, 
		bool
	) const;

	void computeMidPrincipal(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computeMinPrincipal(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computeMises(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computeTresca(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computeInv3(const odmVariable& variable,
		odpKScalarSet* outSet) const;

	void computePressure(const odmVariable& variable,
		odpKScalarSet* outSet) const;


private:
	/// Copy constructor
	odpKTensorSet(const odpKTensorSet& copy);

	/// Assignment operator (unimplemented)
	odpKTensorSet& operator=(const odpKTensorSet& rhs);

	unsigned int buildComputeFlags(const odmVariable& variable,
		bool encompassAllComponentsInvariants = false) const;

	void setOrientation();
	void setOrientation(const odmVariable& variable,
		resTensorFlt* resTensor,
		const odmInstance& inst,
		int eClassIndex,
		const bmeFEMElemList* elist,
		bool extrapRequired = false);

	void averageToNodes(const odmVariable& variable,
		const odmInstance& inst,
		const bmeFEMElemList* excludedElems,
		const bmeFEMElemList* xfemElems,
		const odpKScalarSet* lsData,
		const odpKQuaternionSet* avgQuatSet,
		odpKTensorSet** outSet);

	void averageToNodalRegions(const odmVariable& variable,
		const odmInstance& inst,
		const bmeFEMElemList* excludedElems,
		const bmeFEMElemList* xfemElems,
		const odpKScalarSet* lsData,
		const odpKQuaternionSet* avgQuatSet,
		odpKTensorSet** outSet);

protected:
	bool m_asPrincipal; // 400
	// odmDataRefinementEnm 
	unsigned int* m_tensorTypeFlags; // 408, 51 Tensor type of each region or node depending on format of dataset
};


#endif // #ifndef odmTensorSet_h