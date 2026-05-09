#ifndef hdfWriteMapInt2Obj_h
#define hdfWriteMapInt2Obj_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <clsWriteMapInt2Obj.h>
#include <cowMap.h>
#include <hdf5.h>

// End local includes
class hdfMementoWrite;
class clsClassRegistrar;

class hdfWriteMapInt2Obj : public clsWriteMapInt2Obj
{
public:

	hdfWriteMapInt2Obj(const hid_t&, const clsClassRegistrar&);
	virtual ~hdfWriteMapInt2Obj();


	virtual clsMementoWrite* MakeWriteObj(const int& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const int& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const int& key, typTypeTag cid);

	virtual bool NeedsDeletion() const;

private:

	// Data members
	hid_t group_id; // 8, 1
	const clsClassRegistrar& reg; // 40, 5

private:
	// Disabled.
	hdfWriteMapInt2Obj& operator= (const hdfWriteMapInt2Obj&);
	hdfWriteMapInt2Obj(const hdfWriteMapInt2Obj&);
};

#endif