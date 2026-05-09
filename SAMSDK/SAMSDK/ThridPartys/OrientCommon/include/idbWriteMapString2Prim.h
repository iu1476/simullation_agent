#ifndef idbWriteMapString2Prim_h
#define idbWriteMapString2Prim_h

// Begin local includes

#include <clsWriteMapString2Prim.h>

// End local includes

class QString;
class bioOfilter;

template <class T, class A, class I>
class idbWriteMapString2Prim : public clsWriteMapString2Prim<T>
{
public:

	idbWriteMapString2Prim(bioOfilter&);
	virtual ~idbWriteMapString2Prim();


	virtual void Write(const QString& key, const T& data);
	virtual bool NeedsDeletion() const;

private:

	// Data members
	A m_Array; // 8, 1
	bioOfilter& ofilt; // 32, 4

private:
	// Disabled.
	idbWriteMapString2Prim<T, A, I>& operator= (const idbWriteMapString2Prim<T, A, I>&);
	idbWriteMapString2Prim(const idbWriteMapString2Prim<T, A, I>&);
};

#endif