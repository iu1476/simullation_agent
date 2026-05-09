/*   -*- mode: c++ -*-   */
#ifndef inpMSetMap_h
#define inpMSetMap_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: inpMSetMap
//

// Includes

// Forward declarations

class inpMIdMap;
class inpMSetMap;
class inpMSetMapSIT;
class aioistream;

// Begin local includes

#include <inpMSet.h>
#include <cowListString.h>
#include <cowMap.h>

// Map definitions

COWMAP_SORTED_ITER_DECL(int, inpMSetMap, inpMMapInt2SetMap);

// Class definitions

///////////////////////////////////////////////////////////////////////////////

COWCOW_DECL(inpMSetMap);
COWMAP_SORTED_ITER_DECL(QString, inpMSetMapCOW, inpMMapString2SetMap);
typedef cowConstMapIterator<QString, inpMSetMapCOW> inpMMapString2SetMapIT;

class inpMSetMap
{
public:

    inpMSetMap();
    inpMSetMap(const inpMBaseSetMap&);
    inpMSetMap(aioistream&);
    void Print(aioostream&) const;
    bool HasInstance(const QString& instName) const {
        return instanceMap.IsMember(instName);
    }
    const inpMSetMap& ConstGet(const QString& instName) const {
        return instanceMap.ConstGet(instName).ConstGet();
    }
    const inpMSetMap& ConstGetDefault(const QString& instName, const inpMSetMap& defaultMap) const {
        if (instanceMap.IsMember(instName))
            return instanceMap.ConstGet(instName).ConstGet();
        else
            return defaultMap;
    }
    const inpMBaseSetMap& ConstGetMap() const {
        return sets;
    }
    const inpMMapString2SetMap& ConstGetInstanceMap() const {
        return instanceMap;
    }
    bool IsEmpty() const;
    cowListString Instances() const;

    const inpMBaseSet& ConstGetSet(const QString& setName) const;
    const inpMBaseSet& ConstGetNestedSet(
        const QString& instanceName,
        const QString& setName) const;

    const inpMBaseSetMap& ConstGetSetMap() const {
        return ConstGetMap();
    }
    const inpMBaseSetMap& ConstGetNestedSetMap(
        const QString& instanceName) const {
        return ConstGet(instanceName).ConstGetMap();
    }

    void InsertSet(const QString& setName,
        const inpMBaseSet&);
    void InsertNestedSet(const QString& instanceName,
        const QString& setName,
        const inpMBaseSet&);
    void InsertNestedSetMap(const QString& instanceName,
        const inpMBaseSetMap&);

    bool HasSet(const QString& setName) const {
        return sets.IsMember(setName);
    }
    bool HasNestedSet(const QString& instanceName,
        const QString& setName) const;

    bool RemoveSet(const QString& setName);
    bool RemoveNestedSet(const QString& instanceName,
        const QString& setName);

    void Renumber(const inpMIdMap&, bool inverse = false);

    cowListString Cleanup(const inpMIdMap&);
    void CleanupShowWarning(const inpMIdMap&);

    void Merge(const inpMSetMap&);
    void MergeSet(const QString& setName,
        const inpMBaseSet&);
    void MergeNestedSet(const QString& instanceName,
        const QString& setName,
        const inpMBaseSet&);
    void InsertDuplicateOffsetIds(int offset, int repeatCount);
    void ChangeInstanceName(const QString& from, const QString& to);
    bool SearchAssemblyAndInstancesForSet(const QString& setName,
        QString& instanceName) const;
    void DeleteAllSetsExceptThoseListed(const cowListString&);

    void RemoveQuotes();

private:
    // internal helper functions
    inpMSetMap& Get(const QString& instName) {
        return instanceMap.Get(instName).Get();
    }
    inpMBaseSet& GetSet(const QString& setName) {
        return sets.Get(setName);
    }
    inpMBaseSetMap& GetMap() {
        return sets;
    }
    void Insert(const QString& setName, const inpMBaseSet& set) {
        sets.Insert(setName, set);
    }
    void Insert(const QString& instName, const inpMBaseSetMap& map) {
        inpMSetMapCOW ptr = new inpMSetMap(map);
        instanceMap.Insert(instName, ptr);
    }

    // data members
    inpMBaseSetMap sets;
    inpMMapString2SetMap instanceMap;

};
#endif