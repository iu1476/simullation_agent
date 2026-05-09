#ifndef bmeBlkBitVect_h
#define bmeBlkBitVect_h

#include <cowCOW.h>
#include <omiBlkBitVect.h>
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward Declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

class bmeBlkBitVect : public omiBlkBitVect
{

public:
	bmeBlkBitVect();
	bmeBlkBitVect(const bmeBlkBitVect&);

public:
	virtual bmeBlkBitVect* Copy() const;

public:

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();

	// Messaging/Database interface
	bmeBlkBitVect(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

	static void* Ctor(clsReadVisitor& rv);
	static void CowDtor(clsIntCOW* cow);

private:
	clsUid m_ClsUid;
	clsUid m_BitVecStrClsUid;
};

COWCOW2_DECL(bmeBlkBitVect, cowVirtual);

#endif // !bmeBlkBitVect_h
