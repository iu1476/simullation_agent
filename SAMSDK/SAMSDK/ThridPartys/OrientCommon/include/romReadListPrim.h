#ifndef romReadListPrim_h
#define romReadListPrim_h

#include <clsReadListPrim.h>

// End local includes

class romTransporter;
class rfmHandle;

template <class T, class A>
class romReadListPrim : public clsReadListPrim<T>
{
public:

	romReadListPrim(romTransporter& transporter, const rfmHandle& handle, int columns = 1);
	virtual ~romReadListPrim();

	virtual int Size(void);
	virtual int Columns(void);
	virtual int Next(void);
	virtual T   Read(void);
	virtual int Read(T* data, int size);

private:

	// Data members
	A m_Array;
	T m_Data;
	int m_Columns;

private:
	// Disabled.
	romReadListPrim<T, A>& operator= (const romReadListPrim<T, A>&);
	romReadListPrim(const romReadListPrim<T, A>&);

};

#endif