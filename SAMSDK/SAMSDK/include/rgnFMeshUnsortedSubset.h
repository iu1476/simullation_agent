#ifndef rgnFMeshUnsortedSubset_h
#define rgnFMeshUnsortedSubset_h

#include <bmeBlkBitVect.h>
#include <rgnFMeshSubset.h>

class rgnFMeshUnsortedSubset : public rgnFMeshSubset
{
public:
	rgnFMeshUnsortedSubset(bmeCType = BmeNone, int = -1, gdySurfType = gdy_INVALID_SURF);
	rgnFMeshUnsortedSubset(const rgnFMeshUnsortedSubset&);
	virtual ~rgnFMeshUnsortedSubset();

public:
	rgnFMeshUnsortedSubset& operator=(const rgnFMeshUnsortedSubset&);

public:
	virtual rgnFMeshSubset* Copy() const;
	virtual bool Unsorted() const;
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
	rgnFMeshUnsortedSubset(const clsReadVisitor&);
	virtual void DBWrite(const clsWriteVisitor&) const;
	static void InitializeMetadata(clsClassRegistrar&);

private:
	omuVarrayInt _ids; // 24
	gdySurfType _surfType; // 56, 14
	int currentIndex; // 60, 15
	clsUid m_ClsUid; // 64, 64
	clsUid m_IdArrayClsUid; // 72
};

#endif