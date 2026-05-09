#ifndef hdfWriteMapString2Prim_h
#define hdfWriteMapString2Prim_h

// Begin local includes

#include <clsWriteMapString2Prim.h>
#include <hdf5.h>
// End local includes

class QString;

template <class T, class A, class I>
class hdfWriteMapString2Prim : public clsWriteMapString2Prim<T>
{
public:

	hdfWriteMapString2Prim(const hid_t&);
	virtual ~hdfWriteMapString2Prim();


	virtual void Write(const QString& key, const T& data);
	virtual bool NeedsDeletion() const;

private:

	// Data members
	A m_Array; // 8, 1
	hid_t group_id; // 32, 4

private:
	// Disabled.
	hdfWriteMapString2Prim<T, A, I>& operator= (const hdfWriteMapString2Prim<T, A, I>&);
	hdfWriteMapString2Prim(const hdfWriteMapString2Prim<T, A, I>&);
};

#endif