#ifndef idbReadMapInt2Prim_h
#define idbReadMapInt2Prim_h

// Begin local includes

#include <clsReadMapInt2Prim.h>

// End local includes
class bioIfilter;

template <class T, class A, class I>
class idbReadMapInt2Prim : public clsReadMapInt2Prim<T>
{
public:

	idbReadMapInt2Prim(bioIfilter&);
	virtual ~idbReadMapInt2Prim();

	virtual int Size(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual int ReadKey(void);

private:

	// Data members
	A m_Array;
	T m_Data;
	int m_Key;
	bioIfilter& ifilt;
	I* iter;
	int m_size;
	bool first;

private:
	// Disabled.
	idbReadMapInt2Prim<T, A, I>& operator= (const idbReadMapInt2Prim<T, A, I>&);
	idbReadMapInt2Prim(const idbReadMapInt2Prim<T, A, I>&);

};

#endif