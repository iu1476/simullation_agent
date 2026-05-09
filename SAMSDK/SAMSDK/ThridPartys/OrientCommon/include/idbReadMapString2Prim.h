#ifndef idbReadMapString2Prim_h
#define idbReadMapString2Prim_h

// Begin local includes

#include <QString>
#include <clsReadMapString2Prim.h>

// End local includes
class bioIfilter;

template <class T, class A, class I>
class idbReadMapString2Prim : public clsReadMapString2Prim<T>
{
public:

	idbReadMapString2Prim(bioIfilter&);
	virtual ~idbReadMapString2Prim();

	virtual int Size(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual QString ReadKey(void);

private:

	// Data members
	A m_Array; // 8, 1
	T m_Data; // 24
	QString m_Key; // 40, 5; 48, 6
	bioIfilter& ifilt; // 56, 7
	I* iter; // 64, 8
	int m_size; // 72, 18
	bool first; // 76

private:
	// Disabled.
	idbReadMapString2Prim<T, A, I>& operator= (const idbReadMapString2Prim<T, A, I>&);
	idbReadMapString2Prim(const idbReadMapString2Prim<T, A, I>&);

};

#endif