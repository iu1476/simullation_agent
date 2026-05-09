#ifndef hdfWriteMapInt2Prim_h
#define hdfWriteMapInt2Prim_h

// Begin local includes

#include <clsWriteMapInt2Prim.h>
#include <hdf5.h>
// End local includes


template <class T, class A, class I>
class hdfWriteMapInt2Prim : public clsWriteMapInt2Prim<T>
{
public:

	hdfWriteMapInt2Prim(const hid_t&);
	virtual ~hdfWriteMapInt2Prim();


	virtual void Write(const int& key, const T& data);
	virtual bool NeedsDeletion() const;

private:

	// Data members
	A m_Array; // 8, 1
	hid_t group_id; // 32, 4

private:
	// Disabled.
	hdfWriteMapInt2Prim<T, A, I>& operator= (const hdfWriteMapInt2Prim<T, A, I>&);
	hdfWriteMapInt2Prim(const hdfWriteMapInt2Prim<T, A, I>&);
};

#endif