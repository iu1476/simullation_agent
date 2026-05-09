#ifndef rgnFMeshSubset_h
#define rgnFMeshSubset_h

#include <omiBlkBitVect.h>
#include <omuVarrayInt.h>
#include <bmeTypes.h>
#include <gdyTypes.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward Declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

class rgnFMeshSubset
{
public:
	rgnFMeshSubset(bmeCType = BmeNone, int = -1);
	rgnFMeshSubset(const rgnFMeshSubset&);
	virtual ~rgnFMeshSubset();

public:
	rgnFMeshSubset& operator=(const rgnFMeshSubset&);

public:
	virtual rgnFMeshSubset* Copy() const = 0;
	virtual bool Unsorted() const ;
	virtual gdySurfType SurfType() const = 0;
	virtual bool ContextMatches(const rgnFMeshSubset&);
	virtual uint Length() const = 0;
	virtual void GetIds(omiBlkBitVect&) = 0;
	virtual void GetIds(omuVarrayInt&) = 0;
	virtual bool Add(const omuVarrayInt&) = 0;
	virtual bool Add(const omiBlkBitVect&) = 0;
	virtual bool Remove(const omiBlkBitVect&) = 0;
	virtual void ClearIds() = 0;

public:
	bmeCType CType() const { return bmeCType(_cType);  }
	uint InstId() const { return _instId;  }
	virtual void SetInstId(int);

public:
	virtual bool First(uint&) = 0;
	virtual bool Next(uint&) = 0;
public:

	virtual typTypeTag DynTypeId() const;

	static typTypeTag TypeId();

	// Messaging/Database interface
	rgnFMeshSubset(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:
	int _cType; // 8, 2
	int _instId; // 12, 3
	clsUid m_ClsUid; // 16
};

#endif