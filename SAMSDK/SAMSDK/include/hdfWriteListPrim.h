#ifndef hdfWriteListPrim_h
#define hdfWriteListPrim_h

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
#include <hdf5.h>
// End local includes


template <class T, class A>
class hdfWriteListPrim : public clsWriteListPrim<T>
{
public:

	hdfWriteListPrim(const hid_t&, int col);
	virtual ~hdfWriteListPrim();

	virtual void Write(const T& data);
	virtual void Write(const T* data, int size = 1);
	virtual bool NeedsDeletion() const;

private:

	// Data members
	A m_Array; // 8
	int m_col; // 48, 12
	hid_t group_id;

private:
	// Disabled.
	hdfWriteListPrim<T, A>& operator= (const hdfWriteListPrim<T, A>&);
	hdfWriteListPrim(const hdfWriteListPrim<T, A>&);
};

#endif