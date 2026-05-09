#ifndef idbWriteListPrim_h
#define idbWriteListPrim_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//
//  Class template for writing lists of  primitive types: bool,
//  int, uint, float, double,  string (specialized).
//  The template specification incluses the primitive type, and a collection type for the primitive
//  i.e. int, and cowListInt
//
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <clsWriteListPrim.h>

// End local includes

class bioOfilter;

template <class T, class A>
class idbWriteListPrim : public clsWriteListPrim<T>
{
public:

	idbWriteListPrim(bioOfilter&, int col);
	virtual ~idbWriteListPrim();

	virtual void Write(const T& data);
	virtual void Write(const T* data, int size = 1);
	virtual bool NeedsDeletion() const;

private:

	// Data members
	A m_Array; // 8
	bioOfilter& ofilt; // 40, 5
	int m_col; // 48, 12

private:
	// Disabled.
	idbWriteListPrim<T, A>& operator= (const idbWriteListPrim<T, A>&);
	idbWriteListPrim(const idbWriteListPrim<T, A>&);
};

#endif