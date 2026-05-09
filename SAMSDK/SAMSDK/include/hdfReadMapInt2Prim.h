#ifndef hdfReadMapInt2Prim_h
#define hdfReadMapInt2Prim_h

// Begin local includes

#include <hdf5.h>
#include <clsReadMapInt2Prim.h>
// End local includes

template <class T, class A, class I>
class hdfReadMapInt2Prim : public clsReadMapInt2Prim<T>
{
public:

	hdfReadMapInt2Prim(const hid_t&);
	virtual ~hdfReadMapInt2Prim();

	virtual int Size(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual int ReadKey(void);

private:

	// Data members
	A m_Array; // 8, 1
	T m_Data; // 24
	int m_Key; // 40, 5; 48, 6
	I* iter; // 64, 8
	int m_size; // 72, 18
	bool first; // 76

private:
	// Disabled.
	hdfReadMapInt2Prim<T, A, I>& operator= (const hdfReadMapInt2Prim<T, A, I>&);
	hdfReadMapInt2Prim(const hdfReadMapInt2Prim<T, A, I>&);

};

#endif