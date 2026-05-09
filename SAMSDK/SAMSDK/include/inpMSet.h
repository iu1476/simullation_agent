/*   -*- mode: c++ -*-   */
#ifndef inpMSet_h
#define inpMSet_h
// Includes

// Forward declarations

class inpMIdMap;
class inpMSortedSet;
class aioistream;
class aioostream;

// Begin local includes

#include <cowListInt.h>
#include <cowListString.h>
#include <cowMap.h>
#include <cowMapInt2String.h>
#include <cowMapString2ListInt.h>
#include <inpMOmiSet.h>
#include <cowArrayCOW.h>
#include <inpMUtils.h>

// Class definitions

///////////////////////////////////////////////////////////////////////////////
enum inpMSetTypeFlag { USER, INTERNAL, INTERNAL_PRE_SET, INTERNAL_MEMBERS };

struct inpMStringIntPair
{
    QString name;
    int id;
};

COWLIST_DECL(inpMStringIntPair, inpMStringIntPairList);

/////////////////////////////////////////////////////////////////
// Shawn's vision of recursive unsorted set

enum inpMSetTypeEnm
{
    inpM_BASE_SET,
    inpM_INTEGER_SET,
    inpM_SET_NAME_PAIR,
    inpM_UNSORTED_SET,
    inpM_SORTED_SET
};

class inpMBaseSet
{
public:
    virtual ~inpMBaseSet() {}
    virtual void Print(aioostream&) const = 0;
    virtual inpMBaseSet* Copy() const = 0;
    virtual void Add(const inpMBaseSet&) = 0;
    virtual void Add(const inpMOmiSet&);
    virtual void Add(const QString& instanceName,
        const inpMBaseSet&) = 0;
    virtual void Add(const cowListInt&) = 0;
    virtual void Add(const QString& instanceName,
        const cowListInt&) = 0;
    virtual void Add(const QString& instanceName,
        const inpMOmiSet&);
    virtual void Add(int) = 0;
    virtual void Add(const QString& instanceName, int) = 0;
    virtual bool Remove(const int id) = 0;
    virtual void Renumber(const inpMIdMap&, bool inverse = false) = 0;
    bool IsPicked() const { return (setTypeFlag != USER ? true : false); }
    inpMSetTypeFlag SetType() const { return setTypeFlag; }
    virtual bool IsUnsorted() const = 0;
    virtual cowListInt ConstGetIds() const = 0;
    virtual cowListInt ConstGetTopLevelIds() const = 0;
    virtual cowListInt ConstGetSecondLevelIds(const QString&
        instanceName) const = 0;
    cowListInt ConstGetAssemblyLevelIds() const {
        return ConstGetTopLevelIds();
    }
    virtual cowMapString2ListInt ConstGetInstanceIdsMap() const = 0;
    virtual void Cleanup(const inpMIdMap&) = 0;
    void Merge(const inpMBaseSet& set) { Add(set); }
    void InsertDuplicateOffsetIds(int offset, int repeatCount) {}
    virtual void ChangeInstanceName(const QString& from,
        const QString& to) = 0;
    virtual bool IsEmpty() const = 0;

    static inpMSetTypeEnm TypeId() { return inpM_BASE_SET; }
    virtual inpMSetTypeEnm DynTypeId() const { return inpMBaseSet::TypeId(); }
    virtual cowListString GatherRootLevelInstanceNames() const = 0;
    virtual inpMSortedSet GetSortedSetEquivalent() const = 0;

    void AssignSetType(inpMSetTypeFlag flag) { setTypeFlag = flag; }

    void SetImported() { _imported = true; }
    bool IsImported() const { return _imported; }

    virtual void RemoveQuotes() = 0;

protected:
    inpMBaseSet() : _imported(false) {}

    bool _imported;
    inpMSetTypeFlag setTypeFlag;
};

class inpMIntegerSet : public inpMBaseSet
{
public:
    inpMIntegerSet(const cowListInt&);
    inpMIntegerSet(aioistream&);
    virtual void Print(aioostream&) const;
    virtual inpMBaseSet* Copy() const;
    virtual void Add(const inpMBaseSet&);
    virtual void Add(const QString& instanceName,
        const inpMBaseSet&);
    virtual void Add(const cowListInt&);
    virtual void Add(const QString& instanceName,
        const cowListInt&);
    virtual void Add(int);
    virtual void Add(const QString& instanceName, int);
    virtual bool Remove(const int id);
    virtual void Renumber(const inpMIdMap&, bool inverse = false);
    virtual bool IsUnsorted() const { return true; }
    virtual cowListInt ConstGetIds() const;
    virtual cowListInt ConstGetTopLevelIds() const;
    virtual cowListInt ConstGetSecondLevelIds(const QString&
        instanceName) const;
    virtual cowMapString2ListInt ConstGetInstanceIdsMap() const;
    virtual void Cleanup(const inpMIdMap&);
    virtual void ChangeInstanceName(const QString& from,
        const QString& to) {}
    virtual bool IsEmpty() const;

    static inpMSetTypeEnm TypeId() { return inpM_INTEGER_SET; }
    virtual inpMSetTypeEnm DynTypeId() const {
        return inpMIntegerSet::TypeId();
    }
    virtual cowListString GatherRootLevelInstanceNames() const;
    virtual inpMSortedSet GetSortedSetEquivalent() const;

    virtual void RemoveQuotes() {};

private:
    cowListInt ids;
};

COWARRAYCOW2_DECL(inpMBaseSet, cowVirtual);

class inpMSetNamePair : public inpMBaseSet
{
public:
    inpMSetNamePair(const QString&, const inpMBaseSet&);
    inpMSetNamePair(aioistream&);
    virtual void Print(aioostream&) const;
    virtual inpMBaseSet* Copy() const;
    virtual void Add(const inpMBaseSet&);
    virtual void Add(const QString& instanceName,
        const inpMBaseSet&);
    virtual void Add(const cowListInt&);
    virtual void Add(const QString& instanceName,
        const cowListInt&);
    virtual void Add(int);
    virtual void Add(const QString& instanceName, int);
    virtual bool Remove(const int id);
    virtual void Renumber(const inpMIdMap&, bool inverse = false);
    virtual bool IsUnsorted() const { return true; }
    virtual cowListInt ConstGetIds() const;
    virtual cowListInt ConstGetTopLevelIds() const;
    virtual cowListInt ConstGetSecondLevelIds(const QString&
        instanceName) const;
    virtual cowMapString2ListInt ConstGetInstanceIdsMap() const;
    virtual void Cleanup(const inpMIdMap&);
    virtual void ChangeInstanceName(const QString& from,
        const QString& to);
    virtual bool IsEmpty() const;

    static inpMSetTypeEnm TypeId() { return inpM_SET_NAME_PAIR; }
    virtual inpMSetTypeEnm DynTypeId() const {
        return inpMSetNamePair::TypeId();
    }
    virtual cowListString GatherRootLevelInstanceNames() const;
    virtual inpMSortedSet GetSortedSetEquivalent() const;

    virtual void RemoveQuotes() 
    {
        instanceName = inpMUtils::RemoveQuotes(instanceName);
        set.Get().RemoveQuotes();
    };

private:
    QString instanceName;
    inpMBaseSetCOW set;
};

COWLIST_DECL(inpMBaseSetCOW, inpMBaseSetList);

class inpMUnsortedSet : public inpMBaseSet
{
    friend class inpMSortedSet;
public:
    inpMUnsortedSet() {}
    inpMUnsortedSet(const cowListInt&);
    inpMUnsortedSet(const inpMSortedSet&);
    inpMUnsortedSet(aioistream&);
    virtual void Print(aioostream&) const;
    virtual inpMBaseSet* Copy() const;
    virtual void Add(const inpMBaseSet&);
    virtual void Add(const inpMOmiSet&);
    virtual void Add(const QString& instanceName,
        const inpMBaseSet&);
    virtual void Add(const cowListInt&);
    void Add(const inpMUnsortedSet&);
    void Add(const QString& instanceName,
        const inpMUnsortedSet&);
    virtual void Add(const QString& instanceName,
        const cowListInt&);
    virtual void Add(const QString& instanceName,
        const inpMOmiSet&);
    virtual void Add(int);
    virtual void Add(const QString& instanceName, int);
    virtual bool Remove(const int id);
    virtual void Renumber(const inpMIdMap&, bool inverse = false);
    virtual bool IsUnsorted() const { return true; }
    virtual cowListInt ConstGetIds() const;
    virtual cowListInt ConstGetTopLevelIds() const;
    virtual cowListInt ConstGetSecondLevelIds(const QString&
        instanceName) const;
    virtual cowMapString2ListInt ConstGetInstanceIdsMap() const;
    virtual void Cleanup(const inpMIdMap&);
    virtual void ChangeInstanceName(const QString& from,
        const QString& to);
    virtual bool IsEmpty() const;

    static inpMSetTypeEnm TypeId() { return inpM_UNSORTED_SET; }
    virtual inpMSetTypeEnm DynTypeId() const {
        return inpMUnsortedSet::TypeId();
    }
    virtual cowListString GatherRootLevelInstanceNames() const;
    virtual inpMSortedSet GetSortedSetEquivalent() const;

    virtual void RemoveQuotes() {
        for (int i = 0; i < list.Length(); i++)
            list.Get(i).Get().RemoveQuotes();
    };

private:
    inpMBaseSetList list;
};

/////////////////////////////////////////////////////////////////

COWARRAYCOW_DECL(inpMSortedSet);
COWMAP_SORTED_ITER_DECL(QString, inpMSortedSetCOW, inpMMapString2SortedSet);
typedef cowConstMapIterator<QString, inpMSortedSetCOW> inpMMapString2SortedSetIT;

class inpMSortedSet : public inpMBaseSet
{
public:
    inpMSortedSet() {}
    inpMSortedSet(aioistream&);
    inpMSortedSet(const cowListInt&);
    inpMSortedSet(const inpMUnsortedSet&);
    inpMSortedSet(const inpMOmiSet&);
    virtual void Print(aioostream&) const;
    virtual inpMBaseSet* Copy() const;
    virtual void Add(const inpMBaseSet&);
    virtual void Add(const inpMOmiSet&);
    virtual void Add(const QString& instanceName,
        const inpMBaseSet&);
    virtual void Add(const cowListInt&);
    void Add(const inpMSortedSet& set);
    void Add(const QString& instanceName,
        const inpMSortedSet& set);
    virtual void Add(const QString& instanceName,
        const cowListInt&);
    virtual void Add(const QString& instanceName,
        const inpMOmiSet&);
    virtual void Add(int);
    virtual void Add(const QString& instanceName, int);
    virtual bool Remove(const int id);
    virtual void Renumber(const inpMIdMap& idMap, bool inverse = false);
    virtual bool IsUnsorted() const { return false; }
    virtual cowListInt ConstGetIds() const;
    virtual cowListInt ConstGetTopLevelIds() const;
    virtual cowListInt ConstGetSecondLevelIds(const QString&
        instanceName) const;
    virtual cowMapString2ListInt ConstGetInstanceIdsMap() const;
    virtual void Cleanup(const inpMIdMap& idMap);
    virtual void ChangeInstanceName(const QString& from,
        const QString& to);

    const inpMOmiSet& ConstGetIdsGrid() const { return idsGrid; }
    const inpMMapString2BlkBitVect& ConstGetInstance2IdGridMap() const {
        return instanceIdsMap;
    }
    const inpMMapString2SortedSet& ConstGetInstanceMap() const {
        return instanceMap;
    }
    bool IsEmpty() const;
    int SmallestID() const;

    static inpMSetTypeEnm TypeId() { return inpM_SORTED_SET; }
    virtual inpMSetTypeEnm DynTypeId() const {
        return inpMSortedSet::TypeId();
    }
    virtual cowListString GatherRootLevelInstanceNames() const;
    virtual inpMSortedSet GetSortedSetEquivalent() const;

    virtual void RemoveQuotes();

private:
    inpMOmiSet idsGrid; // 16
    inpMMapString2BlkBitVect instanceIdsMap; // 32
    inpMMapString2SortedSet instanceMap; // 56
};

/////////////////////////////////////////////////////////////////

inpMBaseSetCOW CreateSet(bool pickedSet, bool unsorted = false);
inpMBaseSetCOW CreateSet(const inpMSetTypeFlag setTypeFlag = USER,
    bool unsorted = false);
inpMBaseSetCOW CreateSet(aioistream&, bool unsorted = false);
inpMBaseSetCOW CreateSet(const cowListInt& ids,
    bool pickedSet, bool unsorted = false);
inpMBaseSetCOW CreateSet(const cowListInt& ids,
    const inpMSetTypeFlag setTypeFlag = USER,
    bool unsorted = false);
inpMBaseSetCOW CreateSet(const inpMBaseSet& set);

////////////////////////////////////////////////////////////

// Since inpMBaseSet is an abstract class, a cowMap cannot
// be formed directly.  The following is a behavioral imitation.
COWMAP_SORTED_ITER_DECL(QString, inpMBaseSetCOW, inpMMapString2BaseSetCOW);
typedef cowConstMapIterator<QString, inpMBaseSetCOW> inpMMapString2BaseSetCOWIT;

class inpMBaseSetMapSIT; // Forward declaration
class inpMBaseSetMapIT;

class inpMBaseSetMap
{
    friend class inpMBaseSetMapSIT;
    friend class inpMBaseSetMapIT;
public:
    inpMBaseSetMap() {};
    int Size() const { return map.Size(); }
    void Insert(const QString& name, const inpMBaseSet& set) {
        map.Insert(name, set);
    }
    void Remove(const QString& name) { map.Remove(name); }
    bool IsMember(const QString& name) const { return map.IsMember(name); }
    inpMBaseSet& Get(const QString& name) { return map.Get(name).Get(); }
    const inpMBaseSet& ConstGet(const QString& name) const {
        return map.ConstGet(name).ConstGet();
    }

private:
    inpMMapString2BaseSetCOW map;
};

// The following imitation iterators are needed because
// inpMBaseSetMap is not a real cowMap.
class inpMBaseSetMapSIT
{
public:
    inpMBaseSetMapSIT(const inpMBaseSetMap& setMap) : iter(setMap.map) {}
    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentKey(); }
    const inpMBaseSet& CurrentValue() const {
        return iter.CurrentValue().ConstGet();
    }
private:
    inpMMapString2BaseSetCOWSIT iter;
};

class inpMBaseSetMapIT
{
public:
    inpMBaseSetMapIT(const inpMBaseSetMap& setMap) : iter(setMap.map) {}
    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const QString& CurrentKey() const { return iter.CurrentKey(); }
    const inpMBaseSet& CurrentValue() const {
        return iter.CurrentValue().ConstGet();
    }
private:
    inpMMapString2BaseSetCOWIT iter;
};

/////////////////////////////////////////////////////////////////
// numerically sorted iterator: instances are sorted in ascending order
// based on the smallest ID in each instance
class inpMMapString2SortedSetNSIT
{
public:
    inpMMapString2SortedSetNSIT(const inpMMapString2SortedSet&);
    ~inpMMapString2SortedSetNSIT();
    void First();
    void Next();
    bool IsDone() const;
    const QString& CurrentKey() const;
    inpMSortedSetCOW CurrentValue() const;

private:
    inpMMapString2SortedSet newMap;
    inpMMapString2SortedSetIT* ptr2Iterator;
};

#endif
