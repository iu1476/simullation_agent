#ifndef hdfWriteMapString2Obj_h
#define hdfWriteMapString2Obj_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <clsWriteMapString2Obj.h>
#include <cowMap.h>
#include <hdf5.h>
// End local includes
class hdfMementoWrite;
class clsClassRegistrar;

class hdfWriteMapString2Obj : public clsWriteMapString2Obj
{
public:

	hdfWriteMapString2Obj(const hid_t&, const clsClassRegistrar&);
	virtual ~hdfWriteMapString2Obj();


	virtual clsMementoWrite* MakeWriteObj(const QString& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const QString& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const QString& key, typTypeTag cid);

	virtual bool NeedsDeletion() const;

private:

	// Data members
	hid_t group_id;
	const clsClassRegistrar& reg;

private:
	// Disabled.
	hdfWriteMapString2Obj& operator= (const hdfWriteMapString2Obj&);
	hdfWriteMapString2Obj(const hdfWriteMapString2Obj&);
};

#endif