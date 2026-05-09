/* -*- mode: c++ -*- */
#ifndef uddUserXYData_h
#define uddUserXYData_h

//
// Begin local includes
//
#include <BasicConstants.h>
#include <clsxo1DArrayList.h>
#include <cowArrayCOW.h>
#include <QString>
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <clsxp1DArrayListInt.h>
#include <uddEnums.h>
#include <cowListListFloat.h>

//
// Section: Forward declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class omuPrimitive;
class pntPrettyPrint;
class omiBlkBitVect;

struct uddPairEntry
{
	float x;
	float y;

	uddPairEntry();
	uddPairEntry(const float, const float);
	static typTypeTag TypeId();
	virtual typTypeTag DynTypeId() const;
	static void* Ctor(clsReadVisitor& rv);
	uddPairEntry(const clsReadVisitor& rv);
	virtual void DBWrite(const clsWriteVisitor& wv) const;
	static void InitializeMetadata(clsClassRegistrar& reg);

private:
	clsUid m_ClsUid;
};

//COW_LIST_DECL(uddPairEntry, uddPairList);
CLSxo1DARRAYLIST_DECL(uddPairEntry, uddPairList);

// 
// Class: uddUserXYData
// 

class uddUserXYData
{
public:
	uddUserXYData(uint size = 0);
	uddUserXYData(const QString& name, uint size = 0);
	uddUserXYData(const uddUserXYData& copy);
	~uddUserXYData();

	// Assignment operator
	const uddUserXYData& operator=(const uddUserXYData&);

	// Access methods
	const QString& DataName() const { return dataName; }
	int Size() const { return dataList.Length(); }
	uddXYSourceTypeEnm SourceType() const { return sourceType; }
	const QString& SourceFileName() const { return sourceFileName; }
	const QString& SourceDesc() const { return sourceDescription; }
	const QString& ContentDesc() const { return contentDescription; }
	const QString& PositionDesc() const { return positionDescription; }
	const QString& XAxisLabel() const { return xAxisLabel; }
	const QString& YAxisLabel() const { return yAxisLabel; }
	const QString& LegendLabel() const { return legendLabel; }
	float X(int index) const { return dataList.ConstGet(index).x; }
	float Y(int index) const { return dataList.ConstGet(index).y; }
	const uddPairEntry& DataPairEntry(uint index) const { return dataList.ConstGet(index); }
	const uddPairList& DataList() const { return dataList; }
	bool HasDataPair(float x, float y) const;
	bool IsScalar() const { return isScalar; }
	float Scalar() const { return scalar; }
	const cowListInt& duplicateLocations() const { return duplicateLoc; }

	static const char* setValuesCmd();
	static const char* addDataCmd();
	static const char* nameCmd();
	static const char* dataCmd();
	static const char* fileNameCmd();
	static const char* sourceTypeCmd();
	static const char* sourceDescriptionCmd();
	static const char* contentDescriptionCmd();
	static const char* positionDescriptionCmd();
	static const char* descriptionCmd();
	static const char* xValuesLabelCmd();
	static const char* yValuesLabelCmd();
	static const char* legendLabelCmd();

	// Helper function
	QString Description(bool summary = false) const;
	bool IsDeletedFlag() const { return isDeletedFlag; }
	cowListListFloat ListListData() const;
	void SetListListData(const cowListListFloat& dataIn);
	void SetDuplicateLoc(const cowListInt& dup);

	// Set Methods
	void SetDataName(const QString& name) { dataName = name; }
	void SetSourceType(uddXYSourceTypeEnm src) { sourceType = src; }
	void SetSourceFileName(const QString& src) { sourceFileName = src; }
	void SetSourceDesc(const QString& desc) { sourceDescription = desc; }
	void SetContentDesc(const QString& desc) { contentDescription = desc; }
	void SetPositionDesc(const QString& desc) { positionDescription = desc; }
	void SetXAxisLabel(const QString& label) { xAxisLabel = label; }
	void SetYAxisLabel(const QString& label) { yAxisLabel = label; }
	void SetLegendLabel(const QString& label) { legendLabel = label; }
	void AppendDataEntry(float x, float y) {
		dataList.Append(uddPairEntry(x, y));
	}
	void AppendDataEntry(const uddPairEntry& e) {
		dataList.Append(e);
	}

	void SetIsScalar(bool flag) { isScalar = flag; }
	void SetScalar(float number) { scalar = number; }
	void SetDataList(const uddPairList& dataIn) { dataList = dataIn; }

	void Clear() { dataList.Clear(); }
	void SetIsDeletedFlag(bool in) { isDeletedFlag = in; }

	// equality methods used before interpolation
	bool IsXEqual(const uddUserXYData&) const;

	// monotonic test methods used before interpolation
	bool IsXMonotonic() const;

	// number methods
	uddUserXYData Add(const uddUserXYData&) const;
	uddUserXYData Sub(const uddUserXYData&) const;
	uddUserXYData Mul(const uddUserXYData&) const;
	uddUserXYData Div(const uddUserXYData&, bool&) const;

	uddUserXYData Add(float) const;
	uddUserXYData Div(float) const;

	uddUserXYData Absolute() const;
	uddUserXYData UnaryNegative() const;

	// sequence methods
	omuPrimitive* Index(int) const;
	uddUserXYData Slice(int, int) const;

	// xyData methods
	uddUserXYData cosXY() const;
	uddUserXYData sinXY() const;
	uddUserXYData tanXY() const;
	uddUserXYData acosXY() const;
	uddUserXYData asinXY() const;
	uddUserXYData atanXY() const;
	uddUserXYData coshXY() const;
	uddUserXYData sinhXY() const;
	uddUserXYData tanhXY() const;

	uddUserXYData logXY() const;
	uddUserXYData log10XY() const;
	uddUserXYData expXY() const;
	uddUserXYData powXY(const uddUserXYData&) const;
	uddUserXYData powXY(float) const;
	uddUserXYData rootXY(float) const;

	uddUserXYData currentMax() const;
	uddUserXYData currentMin() const;
	uddUserXYData currentRng() const;
	uddUserXYData currentAvg() const;

	uddUserXYData maxXY(const uddUserXYData&) const;
	uddUserXYData minXY(const uddUserXYData&) const;
	uddUserXYData maxXY(float) const;
	uddUserXYData minXY(float) const;

	uddUserXYData norXY() const;
	uddUserXYData sqrtXY() const;

	uddUserXYData degreeToRadian() const;
	uddUserXYData radianToDegree() const;

	uddUserXYData diff() const;
	uddUserXYData intg() const;

	uddUserXYData srss(const uddUserXYData&) const;
	uddUserXYData srssInterpolate(const uddUserXYData&) const;

	uddUserXYData combine(const uddUserXYData&) const;
	uddUserXYData append(const uddUserXYData&) const;
	uddUserXYData swap() const;

	uddUserXYData smooth(int) const;

	int lineIntervals() const;

	// Database interface
	virtual uddUserXYData* Copy() const;
	uddUserXYData(const clsReadVisitor& rv);
	static void* Ctor(clsReadVisitor& rv);
	static void CowDtor(clsIntCOW* cow);
	static void InitializeMetadata(clsClassRegistrar& reg);
	virtual void DBWrite(const clsWriteVisitor& wv) const;

	// needed for dynamic casting and repository
	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	// Messaging interface
	static pntPrettyPrint& PrintData(pntPrettyPrint&, const void*);

	// Helper functions to get data other than the name and datapairList
	void SetAllStrings(const uddUserXYData&);

	void ConvertToArray(float*& x, float*& y, omiBlkBitVect& dupLoc) const;

protected:
	// dummy functions
	bool operator==(const uddUserXYData&) const;
	bool operator!=(const uddUserXYData&) const;

	// Data Members:
	QString dataName; // 8, 1; 16, 2
	uddXYSourceTypeEnm sourceType; // 24, 6
	QString sourceFileName; // 32, 4; 40, 5
	QString sourceDescription; // 48, 6; 56, 7
	QString contentDescription; // 64, 8; 72, 9
	QString positionDescription; // 80, 10; 88, 11
	QString xAxisLabel; // 96, 12; 104, 13
	QString yAxisLabel; // 112, 14; 120, 15
	QString legendLabel; // 128, 16; 136, 17
	bool isScalar; // 144
	float scalar; // 148, 37

	uddPairList dataList; // 152
	clsxp1DArrayListInt duplicateLoc; // 200 

	// deleted flag
	bool isDeletedFlag; // 248

private:
	clsUid m_ClsUid; // 256
};

pntPrettyPrint& operator<<(pntPrettyPrint& pp,
	const uddPairEntry& obj);
pntPrettyPrint& operator<<(pntPrettyPrint& pp,
	const uddUserXYData* ptr);
pntPrettyPrint& operator<<(pntPrettyPrint& pp,
	const uddUserXYData& obj);


COWARRAYCOW2_DECL(uddUserXYData, cowVirtual);
COWLIST_DECL(uddUserXYData, uddUserXYDataList);

#endif