#ifndef hdfReadListPrim_h
#define hdfReadListPrim_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//
//  Class template for reading lists of  primitive types: bool,
//  int,  float, double, uint, string (specialized).
//  The template specification incluses the primitive type, and a collection type for the primitive
//  i.e. int, and cowListInt
//   
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <clsReadListPrim.h>
#include <hdf5.h>
// End local includes

template <class T>
class hdfReadListPrim : public clsReadListPrim<T>
{
public:

	hdfReadListPrim(const hid_t& id);
	virtual ~hdfReadListPrim();

	virtual int Size(void);
	virtual int Columns(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual int Read(T* data, int size);

private:

	// Data members
	T* m_Array; // 8
	int m_Columns; // 56, 14
	int m_index; // 60, 15
	hid_t data_id; // 64, 8
	int m_size; // 72, 18

private:
	// Disabled.
	hdfReadListPrim<T>& operator= (const hdfReadListPrim<T>&);
	hdfReadListPrim(const hdfReadListPrim<T>&);

};

#endif