#ifndef idbReadListPrim_h
#define idbReadListPrim_h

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

// End local includes

class bioIfilter;

template <class T, class A>
class idbReadListPrim : public clsReadListPrim<T>
{
public:

	idbReadListPrim(bioIfilter&);
	virtual ~idbReadListPrim();

	virtual int Size(void);
	virtual int Columns(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual int Read(T* data, int size);

private:

	// Data members
	A m_Array; // 8
	T m_Data; // 40, 5; 48, 6
	int m_Columns; // 56, 14
	int m_index; // 60, 15
	bioIfilter& ifilt; // 64, 8
	int m_size; // 72, 18

private:
	// Disabled.
	idbReadListPrim<T, A>& operator= (const idbReadListPrim<T, A>&);
	idbReadListPrim(const idbReadListPrim<T, A>&);

};

#endif