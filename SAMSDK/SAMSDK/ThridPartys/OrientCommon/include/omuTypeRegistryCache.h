/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_TypeRegistryCache.h
// 
// Description:
//
//     This class maps Type names to Python type objects via the
//         omu_TypeRegistryPtr which is an abstract interface to the
//         pyo_TypeRegistryPtr class.
//
//     The cache is added to by the pyo_TypeRegistry class.
//     Items are never deleted from the cache.
//
//     The cache is located in omu so that omu_InterfaceObj classes
//         can determine if a specific type name is registered.
//
//     This class is a singleton.
//

#ifndef omuTypeRegistryCache_h
#define omuTypeRegistryCache_h

//
//Begin Local Includes
//
#include <omiSingleton.h>
#include <omuTypeRegistryPtr.h>


class omuTypeRegistryCache : public omiSingleton<omuTypeRegistryCache>
{
public:
    ~omuTypeRegistryCache();

    ////////////////////
    // Test membership
    bool IsMember(const QString& typeName) const
    { return typeObjectCache.IsMember(typeName); }

    // Add the name to the cache, with a NULL ptr value
    bool RegisterTypeName(const QString &typeName);
    
private:
    friend class omiSingleton<omuTypeRegistryCache>;
    friend class pyoTypeRegistry;
  
    omuTypeRegistryCache();
    
    ////////////////////
    // dictionary of name: omu_TypeRegistryPtr*
    cowBtreeString2TypePtr typeObjectCache;

    ////////////////////
    // Lookup a value:
    const omuTypeRegistryPtr* ConstGet(const QString &key) const
    { return typeObjectCache.ConstGet(key); }
    
    ////////////////////
    // Insert a value:
    bool Insert(const QString &key, omuTypeRegistryPtr *pPtr)
    { return typeObjectCache.InsertUnlessMember(key, pPtr); }

    void ClearCache();
};
    
#endif // omu_TypeRegistryCache_h

