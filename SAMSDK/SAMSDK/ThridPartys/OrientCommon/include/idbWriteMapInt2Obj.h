#ifndef idbWriteMapInt2Obj_h
#define idbWriteMapInt2Obj_h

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

// End local includes
class idbMementoWrite;
class clsClassRegistrar;
class bioOfilter;

typedef idbMementoWrite* idbMementoWriteP;
COWMAP_ITER_DECL(int, idbMementoWriteP, int2MementoWriteMap);

class idbWriteMapInt2Obj : public clsWriteMapInt2Obj
{
public:

	idbWriteMapInt2Obj(bioOfilter&, const clsClassRegistrar&);
	virtual ~idbWriteMapInt2Obj();


	virtual clsMementoWrite* MakeWriteObj(const int& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const int& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const int& key, typTypeTag cid);

	virtual bool NeedsDeletion() const;

private:

	// Data members
	bioOfilter& ofilt; // 8, 1
	int2MementoWriteMap mementoMap; // 16
	const clsClassRegistrar& reg; // 40, 5

private:
	// Disabled.
	idbWriteMapInt2Obj& operator= (const idbWriteMapInt2Obj&);
	idbWriteMapInt2Obj(const idbWriteMapInt2Obj&);
};

#endif