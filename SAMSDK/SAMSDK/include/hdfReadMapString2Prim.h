#ifndef hdfReadMapString2Prim_h
#define hdfReadMapString2Prim_h

// Begin local includes

#include <QString>
#include <hdf5.h>
#include <clsReadMapString2Prim.h>
// End local includes

template <class T, class A, class I>
class hdfReadMapString2Prim : public clsReadMapString2Prim<T>
{
public:

	hdfReadMapString2Prim(const hid_t&);
	virtual ~hdfReadMapString2Prim();

	virtual int Size(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual QString ReadKey(void);

private:

	// Data members
	A m_Array; // 8, 1
	T m_Data; // 24
	QString m_Key; // 40, 5; 48, 6
	I* iter; // 64, 8
	int m_size; // 72, 18
	bool first; // 76

private:
	// Disabled.
	hdfReadMapString2Prim<T, A, I>& operator= (const hdfReadMapString2Prim<T, A, I>&);
	hdfReadMapString2Prim(const hdfReadMapString2Prim<T, A, I>&);

};

#endif