#ifndef rfmArray_h
#define rfmArray_h

// begin local includes
#include <cowListString.h>

#include <rfmType.h>
#include <rfmHandle.h>
#include <rfmArrayReprPtr.h>
// end local includes

class rfmDatabase;
class rfmArrayRepr;

template <class T, rfmType C> class rfmArray
{
public:
	rfmArray() : m_Repr(0) {};
	rfmArray(rfmArrayRepr* repr) : m_Repr(repr) {};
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

	int CopyAllowed(const rfmArray<T, C>& source) const;
	void Append(rfmArray<T, C>& source);

	int Write(const T* data, int rowCount);
	int Read(T* data, int rowCount);

	/* todo
	static rfmHandle CreateCopy(rfmDatabase& outDb, rfmDatabase& inDb, rfmHandle handle);
	*/
private:
	rfmArrayReprPtr m_Repr;
};

#endif