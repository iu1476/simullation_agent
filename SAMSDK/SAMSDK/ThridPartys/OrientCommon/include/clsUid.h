#ifndef clsUid_h
#define clsUid_h

// Begin local includes

// End local includes

class clsUidCatalogEntry;

class clsUid
{
public:
	clsUid();
	clsUid(const clsUid& uid);
	clsUid(clsUidCatalogEntry* entry);

	~clsUid();

	static clsUid AllocateUid();

	void NewUid();

	clsUid& operator=(const clsUid& rhs);

	inline clsUidCatalogEntry* GetCatalogEntry() const { return m_Entry; };

private:
	clsUidCatalogEntry* m_Entry;
};

#endif