/*   -*- mode: c++ -*-   */
#ifndef inpMIdMap_h
#define inpMIdMap_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: inpMIdMap.h
//

// Includes

// Forward declarations

class inpMIdMap;
class aioistream;
class aioostream;

// Begin local includes

#include <cowListInt.h>
#include <cowListString.h>
#include <cowMap.h>
#include <cowIntTableInt.h>

// Macros

COWCOW_DECL(inpMIdMap);
COWMAP_ITER_DECL(QString, inpMIdMapCOW, inpMMapString2IdMap);

// Class definition

struct inpMInstanceMaps
{
    cowIntTableInt global2Local;
    cowIntTableInt local2Global;

    inpMInstanceMaps() {}
    inpMInstanceMaps(aioistream&, bool noRenumbering);
    inpMInstanceMaps(const inpMIdMap&);
    void Print(aioostream&, bool noRenumbering) const;
};

COWMAP_SORTED_ITER_DECL(QString, inpMInstanceMaps, inpMMapString2InstanceMaps);
typedef cowConstMapIterator<QString, inpMInstanceMaps> inpMMapString2InstanceMapsIT;

// This is an imitation cow map. It contains a real cow map for
// storing the instance level inpMInstanceMaps, as well as a top
// level inpMInstanceMaps for storing the assembly level one.
class inpMInstanceIdMaps
{
    friend class inpMInstanceIdMapsSIT;
    friend class inpMInstanceIdMapsIT;
public:
    inpMInstanceIdMaps() {};

    int Size() const { return idMap.Size(); }
    void Insert(const QString& name, const inpMInstanceMaps& imap) {
        idMap.Insert(name, imap);
    }
    void Remove(const QString& name) { idMap.Remove(name); }
    bool IsMember(const QString& name) const {
        return idMap.IsMember(name);
    }
    inpMInstanceMaps& Get(const QString& name) {
        return idMap.Get(name);
    }
    const inpMInstanceMaps& ConstGet(const QString& name) const {
        return idMap.ConstGet(name);
    }
    inpMInstanceMaps& Get() { return remap; }
    const inpMInstanceMaps& ConstGet() const { return remap; }

    void RemoveQuotes();

private:
    inpMMapString2InstanceMaps idMap;
    inpMInstanceMaps remap;
};

// imitation iterator for imitation cow map
class inpMInstanceIdMapsSIT
{
public:
    inpMInstanceIdMapsSIT(const inpMInstanceIdMaps& instIdMap) :
        iter(instIdMap.idMap) {}

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentKey(); }
    const inpMInstanceMaps& CurrentValue() const {
        return iter.CurrentValue();
    }

private:
    inpMMapString2InstanceMapsSIT iter;
};

class inpMInstanceIdMapsIT
{
public:
    inpMInstanceIdMapsIT(const inpMInstanceIdMaps& instIdMap) :
        iter(instIdMap.idMap) {}

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentKey(); }
    const inpMInstanceMaps& CurrentValue() const {
        return iter.CurrentValue();
    }

private:
    inpMMapString2InstanceMapsIT iter;
};


class inpMIdMap
{
public:

    inpMIdMap();
    inpMIdMap(const inpMInstanceIdMaps&);

    const inpMIdMap& ConstGet(const cowListString& instancePath) const;
    const inpMIdMap& ConstGet(const QString& instanceName) const;
    int ConstGet(int id) const;
    const cowIntTableInt& ConstGetMap() const { return remap; }

    void Insert(const QString& instanceName, const inpMIdMap& map)
    {
        idMap.Insert(instanceName, map);
    }
    void Insert(int i, int j) { remap.Insert(i, j); }

    bool IsMember(const QString& instanceName) const {
        return idMap.IsMember(instanceName);
    }
    bool IsMember(int i) const { return remap.IsMember(i); }

    int NumberIds() const;
    cowListString Instances() const;

    void Renumber(int*, int nids) const;
    cowListInt Renumber(const cowListInt&,
        bool inverse = false) const;
    cowListInt CleanupAndRenumber(const cowListInt&,
        bool inverse = false) const;
    cowListInt Cleanup(const cowListInt&) const;

    void Print(aioostream&, bool noRenumbering) const;
    void Merge(const inpMIdMap&);
    int LargestId() const;
    int SmallestId() const;
    void InsertDuplicateOffsetIds(int offset, int repeatCount);

private:

    inpMMapString2IdMap idMap;
    cowIntTableInt remap;
};

#endif