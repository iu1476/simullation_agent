/* -*- mode: c++ -*- */
#ifndef odmVariable_h
#define odmVariable_h
//
// SECTION: System includes
//

//
// Begin local includes
//
#include <odmKey.h>
#include <odmKeyRef.h>
#include <odmCsysKey.h>
#include <odmRegionKey.h>
#include <odiCOdmEnum.h>
#include <odiCVariableSelection.h>
#include <utfResEnum.h>
#include <odiCEnums.h>
#include <cowList.h>

//
// SECTION: Forward declarations
//
class odmVariable;
class omiBlkBitVect;
class bmeFEMListSet;
class bmeFEMElemList;
class bmeFEMNodeList;


enum odmXfemTypeEnm 
{
	odm_XFEM_NONE,
	odm_XFEM_PLUS,
	odm_XFEM_MINUS
};

//
// SECTION: Class definition
//

class odmVariableRef : public odmKeyRef
{
public:
	odmVariableRef() {}
	virtual ~odmVariableRef();

	///Constructor: the odmVariable argument should never be on the stack:
	/// i.e. var should always be allocated with a "new"
	odmVariableRef(odmVariable* var) :
		odmKeyRef(reinterpret_cast<odmKey*>(var)) {};

	odmVariableRef(const odmVariableRef& ref) :
		odmKeyRef(ref) {}

	const odmVariable* ConstVariable() const
	{
		return reinterpret_cast<const odmVariable*>(ConstKey());
	}

	odmVariable* MutableVariable()
	{
		return reinterpret_cast<odmVariable*>(MutableKey());
	}

};


class odmVariable : public odmKey
{
public:
	///Default Constructor: 
	/// do not use on the stack if to be stored in a odmVariableRef
	odmVariable();

	/// Constructor: 
	/// do not use on the stack if to be stored in a odmVariableRef
	odmVariable(odmKeyTypeEnm keyType,
		const odiCVariableSelection& odbField);

	/// Constructor: 
	/// do not use on the stack if to be stored in a odmVariableRef
	odmVariable(const odiCVariableSelection& odbField,
		bool average,
		odmAveragingRegionsEnm avgRegionType,
		float avgRegionFeatAng,
		float avgCriteria,
		odmComputationMethodEnm computeMthd,
		resComplexDisplayEnm numForm,
		float angle,
		odiCTransformTypeEnm xfmType,
		bool rigidXfm,
		const odmCsysKeyRef& csysRef,
		odmPositionEnm position,
		odmDataTypeEnm dataType,
		resCoordSystemEnm csys,
		const odmRegionKeyRef& regionRef,
		bool avgOnlyDisplayed,
		int numInst = -1,
		const omiBlkBitVect* activeInstances = 0,
		bmeFEMListSet** activeItems = 0);

	/// Copy Constructor: 
	/// do not use on the stack if to be stored in a odmVariableRef
	odmVariable(const odmVariable&);
	virtual ~odmVariable();

	odmVariable& operator=(const odmVariable&);
	bool operator==(const odmVariable&) const;
	bool operator!=(const odmVariable&) const;
	virtual int operator-(const odmVariable& rhs) const;

	int Compare(const odmKey& rhs) const;
	bool IsNull() const;
	odmKey* DeepCopy() const;

	bool useAveragedValues() const;
	bool isTensor() const;
	bool isExtrapRequired() const;
	bool isContactStatus() const;

	// Access methods
	odmPositionEnm getDisplayOutputPosition() const { return static_cast<odmPositionEnm>(m_displayDataFlags & odm_POSITION_MASK); }
	odmDataTypeEnm getDisplayDataType() const { return static_cast<odmDataTypeEnm>(m_displayDataFlags & odm_TYPE_MASK); }
	bool getAverage() const { return m_displayDataFlags & odm_AVERAGE; }
	resCoordSystemEnm getCoordSystem() const { return m_coordSystem; }
	odmAveragingRegionsEnm getAverageRegionType() const { return static_cast<odmAveragingRegionsEnm>(m_displayDataFlags & odm_AVERAGING_MASK); }
	float getAverageRegionFeatureAngle() const { return m_averageRegionFeatAng; }
	bool getUseRegions() const { return !(m_displayDataFlags & odm_NO_REGION_BOUNDARIES); }
	bool getAverageAcrossRegions() const { return m_displayDataFlags & odm_NO_REGION_BOUNDARIES; }
	float getAverageCriteria() const { return m_averageCriteria; }
	odmComputationMethodEnm getComputeAlgorithm() const { return m_computeAlgorithm; }
	shpExtrapolationMethodEnm getExtrapolationMethod() const { return m_extrapolationMethod; }
	resComplexDisplayEnm getComplexDisplay() const { return m_complexDisplay; }
	float getComplexAngle() const { return m_complexAngle; }
	resSectionResultsEnm getSectionResults() const { return m_sectionResults; }
	odmEnvelopeOperatorEnm getEnvelopeOperator() const { return m_envelopeOperator; }
	odmEnvelopeDataLocationEnm getEnvelopeDataLocation() const { return m_envelopeDataLocation; }
	bool getContourCriticalPlies() const { return m_contourCriticalPlies; }
	int getFreeBodyNforc() const { return m_freeBodyNforc; }
	odiCTransformTypeEnm getXformType() const { return m_xformType; }
	bool getRigidXform() const { return m_rigidXform; }
	bool getXformOnDeformed() const { return m_xformOnDeformed; }
	const odmCsysKeyRef& getCsysRef() const { return m_csysRef; }
	const odmRegionKeyRef& getRegionDefinition() const { return m_regionRef; }
	bool hasUserDefinedRegions() const { return m_displayDataFlags & (odm_ELEMENT_SETS | odm_DISPLAY_GROUPS); }
	bool getAverageOnlyDisplayed() const { return m_displayDataFlags & odm_AVERAGE_DISPLAYED_ONLY; }
	bool getComputeMidFace() const { return m_displayDataFlags & odm_COMPUTE_MID_FACE_VALS; }
	odmComplexEnm getComplexType() const { return static_cast<odmComplexEnm>(m_displayDataFlags & odm_COMPLEX_MASK); }
	odmDataQualifiersEnm getDataQualifier() const { return static_cast<odmDataQualifiersEnm>(m_displayDataFlags & odm_DATA_QUALIFIER_MASK); }
	const omiBlkBitVect* getActiveInstances() const { return m_activeInstances; }
	const bmeFEMElemList* getActiveElements(int idx) const;
	const bmeFEMNodeList* getActiveNodes(int idx) const;

	// Mutate methods

	void setVariableSelection(const odiCVariableSelection& varSel)
	{
		m_variableSelection = varSel;
	}
	void setDisplayOutputPosition(odmPositionEnm p) { m_displayDataFlags &= ~odm_POSITION_MASK; m_displayDataFlags |= p; }
	void setDisplayDataType(odmDataTypeEnm t) { m_displayDataFlags &= ~odm_TYPE_MASK; m_displayDataFlags |= t; }

	// set position and datatype from res enums
	void setDisplayOutputPosition(resOutputPositionEnm p);
	void setDisplayDataType(resDataTypeEnm type);

	void setAverage(bool a) { (a && OutputPosition() != res_UNIQUE_NODAL) ? m_displayDataFlags |= odm_AVERAGE : m_displayDataFlags &= ~odm_AVERAGE; }
	void setCoordSystem(resCoordSystemEnm c) { m_coordSystem = c; }
	void setAverageRegionType(odmAveragingRegionsEnm r) { m_displayDataFlags &= ~odm_AVERAGING_MASK; if (OutputPosition() != res_UNIQUE_NODAL)m_displayDataFlags |= r; }
	void setAverageRegionFeatureAngle(float a) { m_averageRegionFeatAng = a; }
	void setAverageCriteria(float a) { if (OutputPosition() != res_UNIQUE_NODAL)m_averageCriteria = a; }
	void setComputeMidFace(bool a) { a ? m_displayDataFlags |= odm_COMPUTE_MID_FACE_VALS : m_displayDataFlags &= ~odm_COMPUTE_MID_FACE_VALS; }
	void setComputeAlgorithm(odmComputationMethodEnm c) { m_computeAlgorithm = c; }
	void setExtrapolationMethod(shpExtrapolationMethodEnm c) { m_extrapolationMethod = c; }
	void setNumericForm(resComplexDisplayEnm c, float a) { m_complexDisplay = c; m_complexAngle = a; }
	void setComplexDisplay(resComplexDisplayEnm c) { m_complexDisplay = c; }
	void setComplexAngle(float a) { m_complexAngle = a; }
	void setSectionResults(resSectionResultsEnm s) { m_sectionResults = s; }
	void setEnvelopeOperator(odmEnvelopeOperatorEnm e) { m_envelopeOperator = e; }
	void setEnvelopeDataLocation(odmEnvelopeDataLocationEnm e) { m_envelopeDataLocation = e; }
	void setContourCriticalPlies(bool b) { m_contourCriticalPlies = b; }
	void setFreeBodyNforc(int b) { m_freeBodyNforc = b; }
	void setXformType(odiCTransformTypeEnm x) { m_xformType = x; }
	void setRigidXform(bool a) { m_rigidXform = a; }
	void setCsysRef(const odmCsysKeyRef& d) { m_csysRef = d; }
	void setRegionDefinition(const odmRegionKeyRef& r) { m_regionRef = r; }
	void setAverageOnlyDisplayed(bool a,
		int numInst = -1,
		const omiBlkBitVect* activeInstances = 0,
		bmeFEMListSet** activeItems = 0);
	void setActiveItems(int numInst,
		const omiBlkBitVect& activeInstances,
		bmeFEMListSet** activeItems);

	void CheckConsistency();
	///Returns a description of the key as a QString
	virtual QString DescribeKey(int level, int shift) const;

	const odiCVariableSelection& getVariableSelection() const
	{
		return m_variableSelection;
	}

	//wrappers for odiCVariableSelection const accessors
	// Access methods
	const QString& VariableLabel() const
	{
		return m_variableSelection.VariableLabel();
	}

	resOutputPositionEnm OutputPosition() const
	{
		return m_variableSelection.OutputPosition();
	}

	resDataTypeEnm DataType() const
	{
		return m_variableSelection.DataType();
	}

	resStorageTypeEnm StorageType() const
	{
		return m_variableSelection.StorageType();
	}

	calCVariableRefinementTypeEnm RefinementType() const
	{
		return m_variableSelection.RefinementType();
	}

	const QString& RefinementLabel() const
	{
		return m_variableSelection.RefinementLabel();
	}

	unsigned int RefinementIndex() const
	{
		return m_variableSelection.RefinementIndex();
	}

	bool UseLocationData() const
	{
		return m_variableSelection.UseLocationData();
	}

	const odiCCategorySpec* const* CategorySpec() const
	{
		return m_variableSelection.CategorySpec();
	}

	int NumCategorySpec() const
	{
		return m_variableSelection.NumCategorySpec();
	}

	const QString& PlyName() const
	{
		return m_variableSelection.PlyName();
	}

	bool IsComplex() const
	{
		return m_variableSelection.IsComplex();
	}

	float MinClamp() const
	{
		return m_variableSelection.MinClamp();
	}

	// odiCVariableSelection Mutate methods
	void SetVariableLabel(const QString& varLabel)
	{
		m_variableSelection.SetVariableLabel(varLabel);
	}

	void SetOutputPosition(const resOutputPositionEnm pos)
	{
		m_variableSelection.SetOutputPosition(pos);
	}

	void SetDataType(const resDataTypeEnm type)
	{
		m_variableSelection.SetDataType(type);
	}

	void SetStorageType(const resStorageTypeEnm type)
	{
		m_variableSelection.SetStorageType(type);
	}

	void SetRefinement(const calCVariableRefinementTypeEnm refType,
		const QString& refLabel,
		const uint refIndex)
	{
		m_variableSelection.SetRefinement(refType, refLabel, refIndex);
	}

	void SetComplex(const resPairEnm complexEnm)
	{
		m_variableSelection.SetComplex(complexEnm);
	}

	int CompareCategorySpec(odiCCategorySpec**& catSpecList,
		int numCatSpec,
		const QString& plyName) const;
	int CompareCategorySpec(const odmVariable*) const;
	void CopyCategorySpec(const odiCVariableSelection& varSel);
	void CopyCategorySpec(const odiCCategorySpec* const* catSpecs, int num,
		const QString& ply);
	void CopyCategorySpec(const odiCCategorySpec* catSpec, int num);

	void setAsStatusVariable(float statusMin, float statusMax,
		bool statusInside, bool accountForExcludedElems);

	bool accountForExcludedElems() const { return m_accountForExcludedElems; }

	bool isStatusButNullVariable() const {
		return (KeyType() == odm_STATUS_KEY && IsNull());
	}

	void StatusValues(float& statusMin, float& statusMax,
		bool& statusInside) const
	{
		statusMin = m_statusMin; statusMax = m_statusMax;
		statusInside = m_statusInside;
	}

	void setXfemType(odmXfemTypeEnm xfemTyp)
	{
		m_xfemType = xfemTyp;
	}

	odmXfemTypeEnm XfemType() const { return m_xfemType; }

	void setXfemVariable(const odmVariableRef& xfemvar)
	{
		m_xfemVarRef = xfemvar;
	}

	const odmVariableRef& xfemVariableRef() const { return m_xfemVarRef; }

	//set associated status variable if needed (for non-status variable)
	const odmVariableRef& statusVariableRef() const { return m_statusVarRef; }

	void setStatusVariable(const odmVariableRef& statusvar)
	{
		m_statusVarRef = statusvar;
	}

	void setPlyLocForLabel(int val) { m_plyLocForLabel = val; }
	int getPlyLocForLabel() const { return m_plyLocForLabel; }

private:

	void deleteActiveItems();
	void copyActiveItems(int numInst,
		const omiBlkBitVect* activeInstances,
		bmeFEMElemList** const* activeElements,
		bmeFEMNodeList** const* activeNodes);

private:
	odmComputationMethodEnm m_computeAlgorithm; // 32, 8
	shpExtrapolationMethodEnm m_extrapolationMethod;
	resComplexDisplayEnm m_complexDisplay; // 36, 9
	resCoordSystemEnm m_coordSystem; // 40, 10
	odiCTransformTypeEnm m_xformType; // 44, 11
	bool m_rigidXform; // 48
	bool m_xformOnDeformed; // 49
	float m_averageRegionFeatAng; // 52, 13
	float m_averageCriteria; // 56, 14
	float m_complexAngle; // 60, 15
	float m_statusMin; // 64, 16
	float m_statusMax; // 68, 17
	bool m_statusInside; // 72
	bool m_accountForExcludedElems; // 73
	resSectionResultsEnm m_sectionResults; // 76, 19
	odmEnvelopeOperatorEnm m_envelopeOperator; // 80, 20
	odmEnvelopeDataLocationEnm m_envelopeDataLocation; // 84, 21
	bool m_contourCriticalPlies; // 88
	unsigned int m_freeBodyNforc; // 92, 23
	unsigned int m_displayDataFlags; // 96, 24
	int m_numInstances; // 100, 25 remove this when variables are managed by the model
	omiBlkBitVect* m_activeInstances; // 104, 13
	bmeFEMElemList** m_activeElements; // 112, 14
	bmeFEMNodeList** m_activeNodes; // 120, 15
	odmCsysKeyRef m_csysRef; // 128
	odmRegionKeyRef m_regionRef; // 144
	odiCVariableSelection m_variableSelection; // 160
	//XFEM descriptors
	odmXfemTypeEnm m_xfemType; // 272, 68
	odmVariableRef m_xfemVarRef; // 280 PHILSM and U-P
	//Status variable (if needed to scope min/max and averaging domain)
	odmVariableRef m_statusVarRef; // 296

	int m_plyLocForLabel; // 312, 78

};

COWLIST_ITER_DECL(odmVariableRef, odmVariableRefList);

#endif /* odmVariable_h */