#ifndef rgnFMeshBVSubset_h
#define rgnFMeshBVSubset_h

#include <bmeBlkBitVect.h>
#include <rgnFMeshSubset.h>

class rgnFMeshBVSubset : public rgnFMeshSubset
{
public:
	rgnFMeshBVSubset(bmeCType = BmeNone, int = -1, gdySurfType = gdy_INVALID_SURF);
	rgnFMeshBVSubset(const rgnFMeshBVSubset&);
	virtual ~rgnFMeshBVSubset();

public:
	rgnFMeshBVSubset& operator=(const rgnFMeshBVSubset&);

public:
	virtual rgnFMeshSubset* Copy() const;
	virtual gdySurfType SurfType() const;

	virtual uint Length() const;
	virtual void GetIds(omiBlkBitVect&);
	virtual void GetIds(omuVarrayInt&);

	virtual bool Add(const omuVarrayInt&);
	virtual bool Add(const omiBlkBitVect&);
	virtual bool Remove(const omiBlkBitVect&);
	virtual void ClearIds();

public:
	virtual bool First(uint&);
	virtual bool Next(uint&);

public:

	virtual typTypeTag DynTypeId() const;
	static typTypeTag TypeId();
	
	// Messaging/Database interface
	rgnFMeshBVSubset(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:
	bmeBlkBitVect _ids; // 24
	gdySurfType _surfType; // 88, 22
	omiBlkBitVectTrav* _trav; // 96, 12
	clsUid m_ClsUid; // 104, 104
};

#endif