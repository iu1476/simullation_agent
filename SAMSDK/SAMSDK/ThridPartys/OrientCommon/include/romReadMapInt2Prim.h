#ifndef romReadMapInt2Prim_h
#define romReadMapInt2Prim_h

// Begin local includes

#include <clsReadMapInt2Prim.h>

// End local includes

class romTransporter;
class rfmHandle;

template <class T, class A>
class romReadMapInt2Prim : public clsReadMapInt2Prim<T>
{
public:

	romReadMapInt2Prim(romTransporter& transporter, const rfmHandle& handle);
	virtual ~romReadMapInt2Prim();

	virtual int Size(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual int ReadKey(void);

private:

	// Data members
	A m_Array;
	T m_Data;
	int m_Key;

private:
	// Disabled.
	romReadMapInt2Prim<T, A>& operator= (const romReadMapInt2Prim<T, A>&);
	romReadMapInt2Prim(const romReadMapInt2Prim<T, A>&);

};

#endif