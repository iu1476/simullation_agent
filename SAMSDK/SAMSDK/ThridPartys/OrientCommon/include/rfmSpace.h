#ifndef rfmSpace_h
#define rfmSpace_h

// begin local includes
#include <cowCountedHld.h>
#include <rfmHandle.h>
// end local includes

class rfmSpaceRepr;
COWCOUNTEDHLD_DECL(rfmSpaceRepr, rfmSpaceReprPtr);

class rfmSpace
{
public:
	rfmSpace(rfmSpaceRepr* repr) : m_Repr(repr) {};
	virtual ~rfmSpace();

	rfmHandle Handle() const;

	int ReadOnly() const;

	size_t Length() const;
	void Seek(const size_t location);
	void Truncate(size_t length);

	size_t Location() const;
	void Flush();
	void Extend(const size_t increment);

	int Read(char* data, int count);
	int Write(const char* data, int count);

	int ReadInt();
	void WriteInt(int data);

	size_t Allocation() const;

	rfmSpaceRepr* Repr() { return m_Repr.GetPtr(); };
	const rfmSpaceRepr* Repr() const { return &m_Repr.GetRef(); };

private:
	rfmSpaceReprPtr m_Repr;
};

#endif