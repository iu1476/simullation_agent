#ifndef odmKeyRefCacheTree_h
#define odmKeyRefCacheTree_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <omiBtree.h>
#include <odmKeyRef.h>

enum odmCacheTypeEnm
{
    odm_PRIMARY_CACHE,
    odm_DEFORMATION_CACHE,
    odm_CUT_CACHE,
    odm_ALL_CACHE
};


//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//
class odmCacheCounts
{
public:
    odmCacheCounts();
    ~odmCacheCounts() {}
    odmCacheCounts(const odmCacheCounts& copy);
    odmCacheCounts& operator =(const odmCacheCounts& rhs);
    int incrementCount(odmCacheTypeEnm typ);
    int decrementCount(odmCacheTypeEnm typ);
    void zeroCount(odmCacheTypeEnm typ);
    int cacheCount(odmCacheTypeEnm typ) const;
    void markForDeletion() { m_cacheCounts[odm_ALL_CACHE] = -1; }
    bool isMarkedForDeletion() const
    {
        return m_cacheCounts[odm_ALL_CACHE] == -1;
    }
private:
    int m_cacheCounts[odm_ALL_CACHE + 1];
    void ZeroCounts();
};

OMIBTREE_DECL(odmKeyRef, odmCacheCounts, odmKeyRefCacheTree);

#endif // #ifndef odmKeyRefCacheTree_h