#ifndef odbSubField_h
#define odbSubField_h
///////////////////////////////////////////////////////////
//
// name : odbSubField
//
// description: Used by odbField Class 
// Manage - a single field from the DDB
// - creates the fieldValues for this field
// 
// 


// Begin local includes
#include <odbFieldValue.h>
#include <odbFieldValueList.h>
#include <odbAssembly.h>
// End local includes

// Forward declarations
class ddbScalarFloat;
class ddbScalarDouble;
class ddbVectorFloat;
class ddbVectorDouble;
class ddbMatrixFloat;
class ddbMatrixDouble;
class ddbTensorFloat;
class ddbTensorDouble;
class ddbQuaternionFloat;
class ddbQuaternionDouble;
class ddbField;
class resFieldDescription;
COWCOW_DECL(ddbField);
class ddbFieldDescription;
COWCOW_DECL(ddbFieldDescription);

class odbSubField
{
public:

private:
	int Key; // 0, 0
	QString Label; // 8, 1; 16, 2
	ddbFieldCOW DdbField; // 24, 3; 32, 4
	ddbFieldDescriptionCOW FieldDescript; // 40, 5; 48, 6
	ddbAssemblyCOW RootAssy; // 56, 7; 64, 8
	int NumValues; // 72, 18
	odbEnum::odbDataTypeEnum MasterDataType; // 76, 19
	int ElementClassIndex; // 80, 20
	int MeshIndex;// 84, 21
	cowListInt subIndices; // 88, 22
	//
	int DdbFieldSize() const;

	// Store a ddb set to allow reusing the set
	// when computing a field from subset indices
	ddbSetCOW sourceSet; //120

	cowListInt GetFieldLabelsSubset(
		const cowListInt& dataIndices,
		const int& numValsPerEl,
		const odbEnum::odbResultPositionEnum& dataPos
	) const;
	// caller is responsible for deleting pointers returned by the following two methods
	int* GetFieldLabels(int& numLabels) const;
	int* GetElementNodalNodeLabels(int& numLabels,
		const cowListInt& elementIndicesInClass) const;

	void GetNodalValuesSubset(const ddbField& field,
		const cowListInt& dataIndices,
		float* data,
		cowListInt& labels,
		float* conjugateData,
		const int& numValPerEl,
		const odbEnum::odbResultPositionEnum& dataPos,
		float*& coordSystem) const;
	void GetElementNodalValuesSubset(const ddbField& field,
		const cowListInt& dataIndices,
		float* data,
		cowListInt& labels,
		float* conjugateData,
		const int& numValPerEl,
		const odbEnum::odbResultPositionEnum& dataPos,
		float*& coordSystem) const;
	void GetElementCentroidValuesSubset(const ddbField& field,
		const cowListInt& dataIndices,
		float* data,
		cowListInt& labels,
		float* conjugateData,
		const int& numValPerEl,
		const odbEnum::odbResultPositionEnum& dataPos,
		float*& coordSystem) const;
	void GetIntegrationPointsValuesSubset(const ddbField& field,
		const cowListInt& dataIndices,
		float* data,
		cowListInt& labels,
		float* conjugateData,
		const int& numValPerEl,
		const odbEnum::odbResultPositionEnum& dataPos,
		float*& coordSystem) const;

	void GetValuesByDataTypeSubset(const ddbField& field,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;

	void GetScalarValuesSubset(const ddbField& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices) const;
	void GetFloatScalarValuesSubset(const ddbScalarFloat& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices) const;
	void GetDoubleScalarValuesSubset(const ddbScalarDouble& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices) const;

	void GetVectorValuesSubset(const ddbField& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void GetFloatVectorValuesSubset(const ddbVectorFloat& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void GetDoubleVectorValuesSubset(const ddbVectorDouble& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;

	void GetMatrixValuesSubset(const ddbField& f,
		float* data,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void GetFloatMatrixValuesSubset(const ddbMatrixFloat& f,
		float* data,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void GetDoubleMatrixValuesSubset(const ddbMatrixDouble& f,
		float* data,
		const cowListInt& dataIndices,
		float*& coordSystem) const;

	void GetTensorValuesSubset(const ddbField& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void GetFloatTensorValuesSubset(const ddbTensorFloat& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void GetDoubleTensorValuesSubset(const ddbTensorDouble& f,
		float* data,
		float* conjugateData,
		const cowListInt& dataIndices,
		float*& coordSystem) const;

	void SetFloatLCSSubset(const ddbQuaternionFloat& q,
		const cowListInt& dataIndices,
		float*& coordSystem) const;
	void SetDoubleLCSSubset(const ddbQuaternionDouble& q,
		const cowListInt& dataIndices,
		float*& coordSystem) const;


	// create ddb field from data
	void SetData(const odbSequenceInvariant& validInvar,
		odbEnum::odbResultPositionEnum position,
		const ddbPartInstance& instance,
		const bool& engineeringTensor,
		const cowListInt& labels,
		const int& dataWidth,
		const int& dataLength,
		const float* data,
		const float* conjugateData,
		const odbSectionPoint& sectionPoint,
		const float* coordSystem,
		const odbSequenceString& compLabels = odbSequenceString());
	void SetData(const odbSequenceInvariant& validInvar,
		odbEnum::odbResultPositionEnum position,
		const ddbPartInstance& instance,
		const bool& engineeringTensor,
		const ddbSet& set,
		int subSetIndex,
		const int& dataWidth,
		const int& dataLength,
		const float* data,
		const float* conjugateData,
		const odbSectionPoint& sectionPoint,
		const float* coordSystem,
		const odbSequenceString& compLabels = odbSequenceString());

	//
	void CreateFieldValuesSubset(const cowListInt& dataIndices,
		float* data,
		cowListInt& labels,
		float* conjugateData,
		const int& numValPerEl,
		const odbEnum::odbResultPositionEnum& dataPos,
		float*& coordSystem) const;

	// to create new ddb field
	resFieldDescription* CreateFieldDescriptionForData(
		const odbSequenceInvariant& validInvar,
		odbEnum::odbResultPositionEnum position,
		const ddbPartInstance& instanceIn,
		const ddbSet& set,
		int subSetIndex,
		int numData,
		const odbSectionPoint& secPoint,
		const float* coordSystem,
		resFieldDescription*& resOrient,
		const odbSequenceString& compLabels = odbSequenceString());
	void CheckDataLen(resFieldDescription* fieldD,
		int dataLen);
	ddbField WriteData(resFieldDescription* fieldD,
		const int& dataSize,
		const float* data);
	ddbField WriteOrientation(resFieldDescription* fieldD,
		int numData,
		const float* coordSystem);
	ddbField WriteScalarData(resFieldDescription* fieldD,
		const int& dataSize,
		const float* data);
	ddbField WriteScalarData(resFieldDescription* fieldD,
		const odbSequenceSequenceFloat& data);
	ddbField WriteVectorData(resFieldDescription* fieldD,
		const int& dataSize,
		const float* data);
	ddbField WriteMatrixData(resFieldDescription* fieldD,
		const int& dataSize,
		const float* data);
	ddbField WriteTensorData(resFieldDescription* fieldD,
		const int& dataSize,
		const float* data);

public: // undocumented and unsupported
	odbSubField();

	odbSubField(
		int key,
		const ddbField& field,
		const ddbAssembly& assy,
		odbEnum::odbDataTypeEnum masterDataType
	);

	odbSubField(
		const QString& label,
		const ddbAssembly& assy,
		odbEnum::odbDataTypeEnum masterDataType
	);

	// member access
	int key() const;
	int Size() const;
	inline cowListInt getSubsetIndices() const;
	inline void setSubsetIndices(const cowListInt&);
	odbEnum::odbResultPositionEnum position() const;
	odbSectionPoint sectionPoint() const;
	odbEnum::odbDataTypeEnum type() const;
	odbSequenceInvariant validInvariants() const;
	odbEnum::odbDataTypeEnum masterType() const;
	void SetMasterType(odbEnum::odbDataTypeEnum type);
	void updateSubField();

	ddbSetCOW getSourceSet() const { return sourceSet; }
	ddbFieldDescription fieldDescription() const;
	ddbField field() const;
	const ddbAssembly& Assembly() const;
	ddbPartInstance PartInstance() const;
	ddbSet set() const;
	int setIndex() const;
	//
	cowListInt subsetIndices(const odbSet& set) const;
	cowListInt subsetIndicesFromElementLabels(
		const cowListInt& elementLabels) const;
	cowListInt subsetIndicesFromNodeLabels(
		const cowListInt& nodeLabels) const;

	//
	odbSubField SubFieldFromDataIndices(
		const cowListInt& dataIndices) const;
	odbSubField SubFieldFromDataIndices(
		const cowListInt& dataIndices,
		odbEnum::odbResultPositionEnum) const;

	// Set the region name and type to allow fetching this region
	// from the odb file instead of creating a new set
	void SetSet(const ddbSet& set) { sourceSet = ddbSetCOW(set); }

	// outdated
	QString setName() const;
	odbEnum::odbSetTypeEnum setType() const;
};

inline cowListInt odbSubField::getSubsetIndices() const
{
	return subIndices;
}

inline void odbSubField::setSubsetIndices(const cowListInt& subIndexList)
{
	subIndices = subIndexList;
}

#endif // odbSubField_h