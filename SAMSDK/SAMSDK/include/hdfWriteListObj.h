#ifndef hdfWriteListObj_h
#define hdfWriteListObj_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
// Modification history:
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <clsWriteListObj.h>
#include <cowList.h>
#include <hdf5.h>

// End local includes
class hdfMementoWrite;
class clsClassRegistrar;

class hdfWriteListObj : public clsWriteListObj
{
public:

	hdfWriteListObj(const hid_t&, const clsClassRegistrar&, int col);
	virtual ~hdfWriteListObj();


	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(typTypeTag cid);

	virtual bool NeedsDeletion() const;

private:

	// Data members
	hid_t group_id; // 8, 1
	const clsClassRegistrar& reg; // 48, 6
	int m_col; // 56, 14
	int index;

private:
	// Disabled.
	hdfWriteListObj& operator= (const hdfWriteListObj&);
	hdfWriteListObj(const hdfWriteListObj&);
};

#endif