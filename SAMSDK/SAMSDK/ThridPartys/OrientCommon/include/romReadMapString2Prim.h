#ifndef romReadMapString2Prim_h
#define romReadMapString2Prim_h

// Begin local includes

#include <QString>
#include <clsReadMapString2Prim.h>

// End local includes

class romTransporter;
class rfmHandle;

template <class T, class A>
class romReadMapString2Prim : public clsReadMapString2Prim<T>
{
public:

	romReadMapString2Prim(romTransporter& transporter, const rfmHandle& handle);
	virtual ~romReadMapString2Prim();

	virtual int Size(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual QString ReadKey(void);

private:

	// Data members
	A m_Array;
	T m_Data;
	QString m_Key;

private:
	// Disabled.
	romReadMapString2Prim<T, A>& operator= (const romReadMapString2Prim<T, A>&);
	romReadMapString2Prim(const romReadMapString2Prim<T, A>&);

};

#endif