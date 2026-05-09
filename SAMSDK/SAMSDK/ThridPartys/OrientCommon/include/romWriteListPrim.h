#ifndef romWriteListPrim_h
#define romWriteListPrim_h

// Begin local includes

#include <clsWriteListPrim.h>
#include <rfmHandle.h>
// End local includes

class romTransporter;

template <class T, class A>
class romWriteListPrim : public clsWriteListPrim<T>
{
public:
	romWriteListPrim(romTransporter& transporter);
	romWriteListPrim(romTransporter& transporter, rfmHandle);
	virtual ~romWriteListPrim();

	
	inline rfmHandle Handle(void) { return m_Array.Handle(); };

	virtual void Write(const T& data);
	virtual void Write(const T* data, int size = 1);

private:

	// Data members
	A m_Array;

private:
	// Disabled.
	romWriteListPrim<T, A>& operator= (const romWriteListPrim<T, A>&);
	romWriteListPrim(const romWriteListPrim<T, A>&);
};

#endif