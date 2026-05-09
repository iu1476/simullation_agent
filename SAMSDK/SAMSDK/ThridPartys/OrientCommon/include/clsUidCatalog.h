#ifndef clsUidCatalog_h
#define clsUidCatalog_h

// Begin local includes
#include <clsUidCatalogEntry.h>
#include <thrThreadSingleton.h>
// End local includes

// ************************************************************************************************

class clsUidCatalogEntryGroup
{
public:
	clsUidCatalogEntryGroup(clsUidCatalogEntryGroup* next);
	~clsUidCatalogEntryGroup();

	clsUidCatalogEntry* First();


private:
	enum { cls_UidCatalogEntryGroupSize = 2048 };

	clsUidCatalogEntryGroup* m_Next;
	clsUidCatalogEntry m_Array[cls_UidCatalogEntryGroupSize];
};

// ************************************************************************************************

class clsUidCatalog : public thrThreadSingleton<clsUidCatalog>
{
	friend class thrThreadSingleton<clsUidCatalog>;
	friend class thrThrSingletonRegistry;

public:
	~clsUidCatalog();

	clsUidCatalogEntry* AllocateEntry();

	void Free(clsUidCatalogEntry* node);

private:
	clsUidCatalog();

	clsUidCatalogEntryGroup* m_Head;
	clsUidCatalogEntry* m_Free;
};

#endif