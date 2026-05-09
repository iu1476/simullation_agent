#ifndef rfmTableRepr_h
#define rfmTableRepr_h

#include <utlBtreeString2Int.h>
#include <cowListString.h>

#include <rfmTableMetadata.h>
#include <rfmRow.h>
#include <rfmRowRepr.h>
#include <rfmIOBuffer.h>
#include <rfmSpaceRepr.h>

class rfmDatabaseRepr;
class rfmStringManager;

class rfmTableRepr
{
public:
	rfmTableRepr(rfmDatabaseRepr& db, const QString& name); // create
	rfmTableRepr(rfmDatabaseRepr& db, rfmHandle handle); // open
	virtual ~rfmTableRepr();

public:
	rfmHandle Handle() const;

	int Length() const;
	int Location() const;
	void Seek(int rowIndex);
	void Truncate(int length);

	int Flush();
	int Snap();
	int GetFlushCount() const;

	void Extend(int rowCount);

	int RowSize() const;
	rfmType Type(const QString& name) const;
	int Index(const QString& name) const;

	const rfmTableMetadata& TableMetadata() const;

	const rfmMapName2FieldMetadata& GetFieldMap() const;

	const rfmFieldMetadata& GetFieldMD(const rfmFieldHandle& fieldHandle);

	int RowExists(int rowIndex = -1);
	rfmRow ReadRow(int rowIndex = -1);
	rfmRow UpdateRow(int rowIndex = -1);
	rfmRow NewRow();

	cowListString GetObjStatistics() const;
	size_t SpaceLength() const;
	size_t SpaceAllocation() const;

	int CopyAllowed(const rfmTableRepr& source) const;
	void Append(const rfmTableRepr& source);

	rfmStringManager& StringManager() const;

	int Offset(int pos);
	int Position(const rfmFieldHandle& fieldHandle);

private:
	void Setup();

	void LoadCache(int rowIndex);
	void CullCache();

	void FlushOrCull(int);

private:
	rfmDatabaseRepr& m_DatabaseRepr; // 0, 
	const rfmTableMetadata* m_TableMD; // 8, 1
	int m_NumFields;	// 16, 4
	int m_Location; // 20, 5
	int m_Length; // 24, 6
	int m_Threshold; // 28, 7
	bool dirty; // 32, 32
	int m_NumBits; // 36, 9
	int m_RowSize; // 40, 10
	int* m_FieldOffsets; // 48, 6
	utlBtreeString2Int m_FieldName2IndexMap; // 56, 7; 64, 8; 68, 17
	int* m_FieldIndexArray; // 72, 9
	rfmSpaceReprTP m_IOS; // 80, 10
	rfmIOBuffer m_IOBuffer; // 88
	int m_FlushCount; // 160, 40
	int m_DatabaseFlushCount; // 164, 41
	int m_HeaderQuantum;
	int m_HeaderLength;
	int m_CurrentThreshold; // 176, 44
	// todo, int 180, 45?
	// todo, int 184, 46
	int m_NextRowIndex;
	rfmInt2RowReprPtrMap m_RowReprMap; // 192, 24
};

#endif // !rfmTableRepr_h
