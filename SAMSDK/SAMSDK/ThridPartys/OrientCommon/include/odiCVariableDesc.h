/* -*- mode: c++ -*- */
#ifndef odiCVariableDesc_h
#define odiCVariableDesc_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <BasicConstants.h>
#include <odiCEnums.h>
#include <utfResEnum.h>

#include <odiCCategoryDesc.h>

#include <QString>
#include <cowMapString2Uint.h>

//
// SECTION: Forward declarations
//
class omuPrimTuple;

//
// SECTION: Class definition
//

class odiCVariableDesc
{
public:
	odiCVariableDesc();
	odiCVariableDesc(const QString& variableLabel,
		const QString& variableDescription,
		const resOutputPositionEnm outputPosition,
		const QString& outputPositionLabel,
		const resDataTypeEnm dataType,
		const QString& dataTypeLabel,
		const resStorageTypeEnm storageType,
		const bool isComplex = false,
		float minClamp = -FLT_MAX,
		float maxClamp = FLT_MAX);
	odiCVariableDesc(const odiCVariableDesc&);
	~odiCVariableDesc();

	odiCVariableDesc& operator=(const odiCVariableDesc&);

	bool operator==(const odiCVariableDesc&) const;
	bool operator!=(const odiCVariableDesc&) const;
	bool operator<(const odiCVariableDesc& rhs) const;
	bool operator>(const odiCVariableDesc& rhs) const;

	// Mutator methods
	void AddInvariant(const QString& invLabel,
		const uint invIndex);
	void AddComponent(const QString& compLabel,
		const uint compIndex);
	// This method will append the specified section definition
	// to the existing map.
	void AddSection(const QString& catLabel,
		const QString& sectionLabel,
		const uint sectionIndex,
		const bool allowTopAndBottom = false,
		const bool useAsDefault = false);

	// Use of this method will completely replace any existing category map.
	void SetCategoryMap(const odiCCategoryDescMap& catMap) { categoryMap = catMap; }
	void SetOutputPosition(resOutputPositionEnm pos) { outputPosition = pos; }
	void SetDataType(resDataTypeEnm typ) { dataType = typ; }
	void SetDerived(bool flag) { isDerived = flag; }

	// Access methods
	const QString& VariableLabel() const { return variableLabel; }
	const QString& VariableDescription() const { return variableDescription; }
	resOutputPositionEnm OutputPosition() const { return outputPosition; }
	const QString& OutputPositionLabel() const { return outputPositionLabel; }
	resDataTypeEnm DataType() const { return dataType; }
	const QString& DataTypeLabel() const { return dataTypeLabel; }
	resStorageTypeEnm StorageType() const { return storageType; }
	const cowListString& InvariantLabel() const { return invariantLabel; }
	const cowListUint& InvariantIndex() const { return invariantIndex; }
	const cowListString& ComponentLabel() const { return componentLabel; }
	const cowListUint& ComponentIndex() const { return componentIndex; }
	const odiCCategoryDescMap& CategoryMap() const { return categoryMap; }
	bool IsCategoryMapEqual(const odiCCategoryDescMap& catMap) const;
	bool IsComplex() const { return isComplex; }

	float MinClamp() const { return minClamp; }

	float MaxClamp() const { return maxClamp; }

	bool IsNull() const { return variableLabel.isEmpty(); }

	bool IsDerived() const { return isDerived; }

	// Methods for packing/unpacking a tuple.
	omuPrimTuple* PackTuple() const;
	static odiCVariableDesc UnpackTuple(omuPrimTuple& variableTuple);

	// Debug methods
	QString Print() const;

protected:

private:
	QString variableLabel; // 0, 0; 8, 1
	QString variableDescription; // 16, 2; 24, 3
	resOutputPositionEnm outputPosition; // 32, 8
	QString outputPositionLabel; // 40, 5; 48, 6
	resDataTypeEnm dataType; // 56, 14
	QString dataTypeLabel; // 64, 8; 72, 9
	resStorageTypeEnm storageType; // 80, 20
	cowListString invariantLabel; // 88
	cowListUint invariantIndex; // 120
	cowListString componentLabel; // 152
	cowListUint componentIndex; // 184
	odiCCategoryDescMap categoryMap; // 216
	bool isComplex; // 240
	bool isDerived; // 241
	float minClamp; // 244, 61
	float maxClamp; // 248, 62
};

//
// SECTION: Class definition for odiCVariableDescList
//
#include <cowList.h>
COWLIST_ITER_DECL(odiCVariableDesc, odiCVariableDescList);

#endif /* odiCVariableDesc_h */