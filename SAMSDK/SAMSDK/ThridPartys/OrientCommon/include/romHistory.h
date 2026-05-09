#ifndef romHistory_h
#define romHistory_h

// Begin local includes

#include <clsPTrie.h>

#include <clsUid.h>
#include <cowList.h>

#include <romCidOid.h>

// End local includes

class romHistoryEntry;
typedef romHistoryEntry* romHistoryEntryPtr;

CLS_PTRIE_DECL(romCidOid, romHistoryEntryPtr, romCidOid::KeySize, romCidOid2EntryMap);
CLS_PTRIE_ITER_DECL(romCidOid, romHistoryEntryPtr, romCidOid::KeySize, romCidOid2EntryMapIT);
COWLIST_DECL(clsUid, clsListUid);

class romHistory
{
public:
	romHistory();

	virtual ~romHistory();

	romHistoryEntry* MakeEntry(const clsUid& uid, typTypeTag cid, int oid);
	romHistoryEntry* MakePermanentEntry(const clsUid& uid, typTypeTag cid, int oid);

	romHistoryEntry* GetEntry(const clsUid& uid);
	romHistoryEntry* GetEntry(typTypeTag cid, int oid);

	void MapRemove(typTypeTag cid, int oid);

	void ClearRecordedState();

private:
	int m_CleanupGuard; // 8, 2

	romCidOid2EntryMap m_CidOid2EntryMap; // 16
	clsListUid m_PermanentUidList; // 48
};

#endif