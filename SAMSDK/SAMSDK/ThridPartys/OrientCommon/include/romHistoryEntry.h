#ifndef romHistoryEntry_h
#define romHistoryEntry_h

// Begin local includes

#include <typTypeTag.h>

#include <clsHistoryEntry.h>
#include <clsCtorDtorDefs.h>
#include <clsIntCOW.h>
#include <clsUid.h>

#include <romCOW.h>

// End local includes

typedef int romInt;
ROMCOW_DECL(romInt);

class romHistory;

class romHistoryEntry : public clsHistoryEntry
{
public:
	romHistoryEntry(romHistory& history, const clsUid& uid, typTypeTag cid, int oid);

	virtual ~romHistoryEntry();

	clsUid GetUid() const;
	inline int GetOid(void) const { return m_Oid; };
	inline typTypeTag GetCid(void) const { return m_Cid; };

	inline romHistory* GetHistoryPtr() const { return &m_History; };

	inline bool IsRecorded() const { return m_Recorded; }
	inline void SetRecorded(bool v) { m_Recorded = v; }

private:
	romHistory& m_History; // 24, 3

	clsUidCatalogEntry* m_CatalogEntry; // 32, 4

	int m_Oid; // 40, 10
	typTypeTag m_Cid; // 44, 11

	bool m_Recorded; // 48

	// Disabled.
	romHistoryEntry& operator= (const romHistoryEntry&);
	romHistoryEntry(const romHistoryEntry&);
};

#endif