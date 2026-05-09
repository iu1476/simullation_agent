/* -*- mode: c++ -*- */
#ifndef odiCVariableSelection_h
#define odiCVariableSelection_h

// Begin local includes
#include <BasicConstants.h>
#include <odiCEnums.h>
#include <utfResEnum.h>

// SECTION: Forward declarations
class odiCCategorySpec;
class omuPrimTuple;

// SECTION: Class definition
class odiCVariableSelection
{
public:
	odiCVariableSelection();
	odiCVariableSelection(const QString& variableLabel,
		const resOutputPositionEnm outputPosition,
		const resDataTypeEnm dataType,
		const resStorageTypeEnm storageType,
		const calCVariableRefinementTypeEnm refinementType,
		const QString& refinementLabel,
		const uint refinementIndex,
		const bool isComplex = false,
		float minClamp = -FLT_MAX,
		float maxClamp = FLT_MAX,
		bool isDerived = false);
	odiCVariableSelection(const odiCVariableSelection&);
	virtual ~odiCVariableSelection();

	odiCVariableSelection& operator=(const odiCVariableSelection&);

	bool operator==(const odiCVariableSelection&) const;
	bool operator!=(const odiCVariableSelection&) const;
	bool operator<(const odiCVariableSelection& rhs) const;
	bool operator>(const odiCVariableSelection& rhs) const;
	int operator-(const odiCVariableSelection& rhs) const;

	// Access methods
	const QString& VariableLabel() const { return variableLabel; }
	resOutputPositionEnm OutputPosition() const { return outputPosition; }
	resDataTypeEnm DataType() const { return dataType; }
	resStorageTypeEnm StorageType() const { return storageType; }
	calCVariableRefinementTypeEnm RefinementType() const { return refinementType; }
	const QString& RefinementLabel() const { return refinementLabel; }
	uint RefinementIndex() const { return refinementIndex; }
	bool UseLocationData() const { return numCatSpec > 0; }
	bool ShowDifferentLocations() const;
	const odiCCategorySpec* const* CategorySpec() const { return categorySpec; }
	int NumCategorySpec() const { return numCatSpec; }
	const QString& PlyName() const { return plyName; }
	bool IsComplex() const { return isComplex; }

	float MinClamp() const { return minClamp; }
	float MaxClamp() const { return maxClamp; }
	bool IsDerived() const { return isDerived; }

	bool IsNull() const { return variableLabel.isEmpty(); }

	// Mutate methods
	void SetVariableLabel(const QString& varLabel) { variableLabel = varLabel; }
	void SetOutputPosition(const resOutputPositionEnm pos) { outputPosition = pos; }
	void SetDataType(const resDataTypeEnm type) { dataType = type; }
	void SetStorageType(const resStorageTypeEnm type) { storageType = type; }
	void SetRefinement(const calCVariableRefinementTypeEnm refType,
		const QString& refLabel,
		const uint refIndex);

	// the pointer is adopted
	void AdoptCategorySpec(odiCCategorySpec**& catSpec, int num);
	void CopyCategorySpec(const odiCVariableSelection& copy);
	void CopyCategorySpec(const odiCCategorySpec* const* catSpecs, int num, const QString& ply);
	void CopyCategorySpec(const odiCCategorySpec* catSpec, int num);
	int CompareCategorySpec(const odiCVariableSelection& copy) const;
	int CompareCategorySpec(const odiCCategorySpec* const* catSpecs, int num, const QString& ply) const;

	void SetComplex(const resPairEnm complexEnm) { isComplex = complexEnm; }
	void SetDerived(bool flag) { isDerived = flag; }

	// Methods for packing/unpacking a tuple.
	omuPrimTuple* PackTuple() const;
	static odiCVariableSelection UnpackTuple(omuPrimTuple& variableTuple);

	// Debug methods
	QString Print() const;

protected:

private:
	void ClearCategorySpec();

	QString variableLabel; // 8, 1; 16, 2
	resOutputPositionEnm outputPosition; // 24, 6
	resDataTypeEnm dataType; // 28, 7
	resStorageTypeEnm storageType; // 32, 8
	calCVariableRefinementTypeEnm refinementType; // 36, 9
	QString refinementLabel; // 40, 5; 48, 6
	uint refinementIndex; // 56, 14

	// This is needed because even though category data may be supplied
	// it may not be needed.
	odiCCategorySpec** categorySpec; // 64, 8
	int numCatSpec; // 72, 18
	QString plyName; // 80, 10; 88, 11

	bool isComplex; // 96
	float minClamp; // 100, 25
	float maxClamp; // 104, 26
	bool isDerived; // 108
};

//
// SECTION: Inlines
//

inline void odiCVariableSelection::SetRefinement(
	const calCVariableRefinementTypeEnm refType,
	const QString& refLabel,
	const uint refIndex
)
{
	refinementType = refType;
	refinementLabel = refLabel;
	refinementIndex = refIndex;
}

#endif /* odiCVariableSelection_h */