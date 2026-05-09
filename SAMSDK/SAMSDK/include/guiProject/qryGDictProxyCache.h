/* -*- mode: c++ -*- */
#ifndef qryGDictProxyCache_h
#define qryGDictProxyCache_h


// Provide a way to never have to create two proxies for the same path

// Notes: - If proxy doesn't yet exist, the client is supposed to create it.
//          First the client calls getProxy, and if the return is NULL, the client
//          creates a new proxy and passes it with setProxy.
//        - The cache deletes the proxy object when no more references exist.
//        - Proxy pointer may be for a class derived from DictProxy.
//        - If an object name present in the path (e.g. Model-1) changes through a 
//          user's rename action, the map will update the key.
//        - releaseProxy's key may be different from setProxy's key if a renamed happened

//
// Includes
//

// Begin local includes
#include <qryGDictProxy.h>
#include <QString>
#include <cowList.h>
#include <omiSingleton.h>
#include <utlBtreeString2Ptr.h>

//
// Forward declarations
//
class qryGContext;

//
// Class definition
//

struct qryGDictProxyCacheStruct
{
    qryGDictProxy* proxy;
    int referenceCount;
};

typedef qryGDictProxyCacheStruct* cacheStructP;
COWLIST_ITER_DECL(cacheStructP, cacheListType)

class qryGDictProxyCache : public omiSingleton<qryGDictProxyCache>
{

    friend class omiSingleton<qryGDictProxyCache>;
    qryGDictProxyCache();
public:

    virtual ~qryGDictProxyCache();

    qryGDictProxy* getProxy(const qryGContext& cacheKey); //Possibly NULL
    void setProxy(qryGDictProxy* value); //Created by client, deleted by cache
    void releaseProxy(qryGDictProxy* value); //use proxy directly to prevent race when context changes

    bool isCached(qryGDictProxy* value) const;

private:

    cacheStructP getCacheEntry(const qryGContext& cacheKey) const;
    cacheStructP getCacheEntry(qryGDictProxy* value) const;

    //Members
    cacheListType proxiesCache;
};

#endif  // #ifdef qryGDictProxyCache_h