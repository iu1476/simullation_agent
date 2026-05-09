#ifndef idbWriteMapInt2Prim_h
#define idbWriteMapInt2Prim_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//
//  Class template for writing integer based maps of  primitive types: 
//  int, uint, float, double,  string (specialized).
//  The template specification incluses the primitive type, a collection type for the primitive
//  and an iterator over the collection i.e. int, cow_MapInt2Int, and cow_MapInt2IntIT
//
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <clsWriteMapInt2Prim.h>

// End local includes

class bioOfilter;

template <class T, class A, class I>
class idbWriteMapInt2Prim : public clsWriteMapInt2Prim<T>
{
public:

	idbWriteMapInt2Prim(bioOfilter&);
	virtual ~idbWriteMapInt2Prim();

	virtual void Write(const int& key, const T& data);
	virtual bool NeedsDeletion() const;

private:

	// Data members
	A m_Array;
	bioOfilter& ofilt; // 32

private:
	// Disabled.
	idbWriteMapInt2Prim<T, A, I>& operator= (const idbWriteMapInt2Prim<T, A, I>&);
	idbWriteMapInt2Prim(const idbWriteMapInt2Prim<T, A, I>&);
};

#endif