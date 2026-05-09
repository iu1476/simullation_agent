#ifndef idbWriteMapString2Obj_h
#define idbWriteMapString2Obj_h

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

// End local includes
class idbMementoWrite;
class clsClassRegistrar;
class bioOfilter;

typedef idbMementoWrite* idbMementoWriteP;
COWMAP_ITER_DECL(QString, idbMementoWriteP, string2MementoWriteMap);

class idbWriteMapString2Obj : public clsWriteMapString2Obj
{
public:

	idbWriteMapString2Obj(bioOfilter&, const clsClassRegistrar&);
	virtual ~idbWriteMapString2Obj();


	virtual clsMementoWrite* MakeWriteObj(const QString& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const QString& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const QString& key, typTypeTag cid);

	virtual bool NeedsDeletion() const;

private:

	// Data members
	bioOfilter& ofilt;
	string2MementoWriteMap mementoMap;
	const clsClassRegistrar& reg;

private:
	// Disabled.
	idbWriteMapString2Obj& operator= (const idbWriteMapString2Obj&);
	idbWriteMapString2Obj(const idbWriteMapString2Obj&);
};

#endif