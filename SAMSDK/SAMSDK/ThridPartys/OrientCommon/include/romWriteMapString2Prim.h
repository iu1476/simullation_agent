#ifndef romWriteMapString2Prim_h
#define romWriteMapString2Prim_h

// Begin local includes

#include <clsWriteMapString2Prim.h>
#include <rfmHandle.h>

// End local includes

class QString;
class romTransporter;

template <class T, class A>
class romWriteMapString2Prim : public clsWriteMapString2Prim<T>
{
public:

	romWriteMapString2Prim(romTransporter& transporter);
	romWriteMapString2Prim(romTransporter& transporter, rfmHandle);
	virtual ~romWriteMapString2Prim();

	inline rfmHandle Handle(void) { return m_Array.Handle(); };

	virtual void Write(const QString& key, const T& data);

private:

	// Data members
	A m_Array;

private:
	// Disabled.
	romWriteMapString2Prim<T, A>& operator= (const romWriteMapString2Prim<T, A>&);
	romWriteMapString2Prim(const romWriteMapString2Prim<T, A>&);
};

#endif