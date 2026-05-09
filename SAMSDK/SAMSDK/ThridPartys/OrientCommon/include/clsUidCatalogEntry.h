#ifndef clsUidCatalogEntry_h
#define clsUidCatalogEntry_h

// Begin local includes
#include <clsHistoryEntry.h>
// End local includes

class clsUidCatalogEntry
{
public:
    // When is use
    void InitInUse();

    void RaiseRefCnt();
    int LowerRefCnt();

    inline clsHistoryEntry* GetHistoryList() { return &m_Entry; };

    // When on free list
    void SetNext(clsUidCatalogEntry* next);
    clsUidCatalogEntry* GetNext() const;

private:
    union
    {
        int m_ReferenceCount;
        clsUidCatalogEntry* m_Next;
    }
    m_U;

    clsHistoryEntry m_Entry;
};

#endif