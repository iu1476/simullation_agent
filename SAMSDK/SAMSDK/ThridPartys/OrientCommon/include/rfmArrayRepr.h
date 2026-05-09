#ifndef rfmArrayRepr_h
#define rfmArrayRepr_h

#include <cowListString.h>

#include <rfmType.h>
#include <rfmIOBuffer.h>
#include <rfmHandle.h>
#include <rfmSpaceRepr.h>

class rfmDatabaseRepr;

class rfmArrayRepr
{
public:

	rfmArrayRepr(rfmDatabaseRepr& db, rfmHandle handle, int extentQuantum = -1, int bufferSize = 0);
	rfmArrayRepr(rfmDatabaseRepr& db, rfmType type, int fieldCount, int extentQuantum = -1, int bufferSize = 0);
	~rfmArrayRepr();

	rfmHandle Handle() const;
	int Length() const;
	int Location() const;
	void Seek(int rowIndex);
	void Truncate(int length);

	int Flush();
	int Snap();

	int FieldCount() const;
	rfmType Type() const;
	int RowSize() const;

	cowListString GetObjStatistics() const;
	size_t SpaceLength() const;
	size_t SpaceAllocation() const;

	int CopyAllowed(const rfmArrayRepr& source) const;
	void Append(rfmArrayRepr& source);

	int ReadArray(int*, int);
	int ReadArray(float*, int);
	int ReadArray(double*, int);
	int ReadArray(QString*, int);

	void WriteArray(const int*, int);
	void WriteArray(const float*, int);
	void WriteArray(const double*, int);
	void WriteArray(const QString*, int);

	/* todo
	static rfmHandle CreateCopy(rfmDatabase& outDb, rfmDatabase& inDb, rfmHandle handle);
	*/
private:
	rfmDatabaseRepr& m_DatabaseRepr; // 0, 0
	rfmSpaceReprTP m_SpaceRepr; // 8, 1
	rfmIOBuffer m_IOBuffer; // 16, 2
	rfmType m_Type; // 88, 22
	int m_FieldCount; // 92, 23
	int m_FlushCount; // 96, 24
	int m_DatabaseFlushCount; // 100, 25
	int m_HeaderQuantum; // 104, 26
	int m_HeaderLength; // 108, 27

};

#endif