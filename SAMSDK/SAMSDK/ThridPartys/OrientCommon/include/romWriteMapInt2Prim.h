#ifndef romWriteMapInt2Prim_h
#define romWriteMapInt2Prim_h

// Begin local includes

#include <clsWriteMapInt2Prim.h>
#include <rfmHandle.h>

// End local includes

class romTransporter;

template <class T, class A>
class romWriteMapInt2Prim : public clsWriteMapInt2Prim<T>
{
public:

	romWriteMapInt2Prim(romTransporter& transporter);
	romWriteMapInt2Prim(romTransporter& transporter, rfmHandle);
	virtual ~romWriteMapInt2Prim();

	inline rfmHandle Handle(void) { return m_Array.Handle(); };

	virtual void Write(const int& key, const T& data);

private:

	// Data members
	A m_Array;

private:
	// Disabled.
	romWriteMapInt2Prim<T, A>& operator= (const romWriteMapInt2Prim<T, A>&);
	romWriteMapInt2Prim(const romWriteMapInt2Prim<T, A>&);
};

#endif