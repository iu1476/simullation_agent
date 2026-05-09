/* -*- mode: c++ -*- */
#ifndef odiCCategoryDesc_h
#define odiCCategoryDesc_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <cowMapString2Uint.h>
#include <cowListString.h>
#include <cowListUint.h>

//
// SECTION: Forward declarations
//
class omuPrimTuple;
class odiCCategoryDesc;

//
// SECTION: Class definition for odiCCategoryDescMap
//
// DNOTE: This will be a map from category label to a description object
//

#include <cowMap.h>
COWMAP_ITER_DECL(QString, odiCCategoryDesc, odiCCategoryDescMap);

//
// SECTION: Class definition
//

class odiCCategoryDesc
{
public:
	odiCCategoryDesc();
	odiCCategoryDesc(const QString& categoryLabel,
		const cowMapString2Uint& sectionPointMap,
		const bool allowTopAndBottom,
		const int defaultSectionPoint);
	odiCCategoryDesc(const odiCCategoryDesc&);
	~odiCCategoryDesc();

	odiCCategoryDesc& operator=(const odiCCategoryDesc&);

	bool operator==(const odiCCategoryDesc& rhs) const;
	bool operator!=(const odiCCategoryDesc& rhs) const;
	bool operator<(const odiCCategoryDesc& rhs) const;
	bool operator>(const odiCCategoryDesc& rhs) const;

	// These operators return the category definitions section point
	// index and label. Note that the index is the index into the
	// complete list of section labels (see odiCElementClass),
	// not this class's list of labels.
	int operator[](const QString& sectionPointLabel) const;
	QString operator[](const int sectionPointIndex) const;

	const QString& CategoryLabel() const { return categoryLabel; }
	bool AllowTopAndBottom() const { return allowTopAndBottom; }
	int DefaultSectionPoint() const { return defaultSectionPoint; }

	const cowMapString2Uint& SectionPointMap() const { return sectionPointMap; }

	// Mutator methods
	void SetAllowTopAndBottom(const bool allow) { allowTopAndBottom = allow; }
	void SetDefaultSectionPoint(const int sect) { defaultSectionPoint = sect; }
	void AddSection(const QString& sectionLabel, const uint sectionIndex);
	void RemoveSection(const QString& sectionLabel);

	// These return sorted lists of labels/indices.
	// The map representation is unsorted and should not be used for
	// display purposes (i.e. listing items in the GUI or printing).
	cowListString SectionPointLabels() const;
	cowListUint SectionPointIndices() const;

	// Methods for packing/unpacking a tuple.
	omuPrimTuple* PackTuple() const;
	static omuPrimTuple* PackTupleMap(const odiCCategoryDescMap& catMap);
	static odiCCategoryDesc UnpackTuple(omuPrimTuple& categoryTuple);
	static odiCCategoryDescMap UnpackTupleMap(omuPrimTuple& categoryTuple);

	QString Print() const;

private:
	QString categoryLabel; // 0, 0; 8, 1
	// Section point labels & indices available for this category
	cowMapString2Uint sectionPointMap; // 16
	bool allowTopAndBottom; // 40
	int defaultSectionPoint; // 44, 11
};

#endif /* odiCCategoryDesc_h */