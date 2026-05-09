#ifndef idbWriteListObj_h
#define idbWriteListObj_h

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

// End local includes
class idbMementoWrite;
class clsClassRegistrar;
class bioOfilter;

typedef idbMementoWrite* idbMementoWriteP;
COWLIST_DECL(idbMementoWriteP, objectWriteMementoList);

class idbWriteListObj : public clsWriteListObj
{
public:

	idbWriteListObj(bioOfilter&, const clsClassRegistrar&, int col);
	virtual ~idbWriteListObj();


	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(typTypeTag cid);

	virtual bool NeedsDeletion() const;

private:

	// Data members
	bioOfilter& ofilt; // 8, 1
	objectWriteMementoList mementoList; // 16
	const clsClassRegistrar& reg; // 48, 6
	int m_col; // 56, 14

private:
	// Disabled.
	idbWriteListObj& operator= (const idbWriteListObj&);
	idbWriteListObj(const idbWriteListObj&);
};

#endif