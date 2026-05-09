#ifndef rfmTable_h
#define rfmTable_h

// begin local includes
#include <cowCountedHld.h>
#include <cowListString.h>
#include <rfmType.h>
#include <rfmMapName2FieldMetadata.h>
#include <rfmRow.h>
// end local includes

class rfmTableMetadata;
class rfmFieldMetadata;
class rfmStringManager;

class rfmTableRepr;
COWCOUNTEDHLD_DECL(rfmTableRepr, rfmTableReprPtr);

class rfmTable
{
public:
	rfmTable() : m_Repr(0) {};
	rfmTable(rfmTableRepr* repr) : m_Repr(repr) {};
	virtual ~rfmTable();
	rfmHandle Handle() const;

	int Length() const;
	int Location() const;
	void Seek(int rowIndex);
	void Truncate(int length);

	int Flush();
	int Snap();
	int GetFlushCount() const;

	// Number of rows total.  I.e. extend from beginning of table.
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

	int CopyAllowed(const rfmTable& source) const;
	void Append(const rfmTable& source);

	rfmStringManager& StringManager() const;

	operator bool() const { return m_Repr.HasValue(); };

private:
	rfmTableReprPtr m_Repr;
};

#endif