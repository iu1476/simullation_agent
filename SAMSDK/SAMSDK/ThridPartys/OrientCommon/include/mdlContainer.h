#ifndef mdlContainer_h
#define mdlContainer_h

// Begin local includes
#include <cowArrayCOW.h>
#include <cowArrayCOW.h>
#include <cowMap.h>
#include <cowList.h>
#include <cowMapUtils.h>

// Forward declarations
template <class Key, class Value> class mdlContainerIT;

template <class Key, class Value> class mdlContainer
{
public:
    mdlContainer();
    ~mdlContainer();

    // Interface
    bool Remove(const Key&);
    bool Insert(const Key&, const Value&);
    bool Insert(const Key&, Value*); // Adopt insert method
    bool IsMember(const Key&) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    Value& Get(const Key&);
    const Value& ConstGet(const Key&) const;

    cowList<Key> Keys() const;

    cowMap<Key, cowArrayCOW<Value, cowVirtual<Value> > >& GetMap();
    const cowMap<Key, cowArrayCOW<Value, cowVirtual<Value> > >& ConstGetMap() const;

    friend class mdlContainerIT<Key, Value>;

private:
    cowMap<Key, cowArrayCOW<Value, cowVirtual<Value> > > map;
};

template <class Key, class Value> class mdlContainerIT
{
public:
    mdlContainerIT(const mdlContainer<Key, Value>&);
    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const Key& CurrentKey() const { return iter.CurrentItem(); }
    const Value& CurrentValue() const { return m.ConstGet(iter.CurrentItem()); }
private:
    cowListIter<Key> iter;
    const mdlContainer<Key, Value> m;
};

// Macros for instantiation
#define MDLCONTAINER_DECL(KEY,TYPE,NAME) \
COWMAP_ITER_DECL(KEY,TYPE ## COW,NAME ## MAP);\
COWLIST_ITER_DECL(TYPE ## COW, NAME ## COWLIST);\
typedef mdlContainer<KEY,TYPE> NAME;\
typedef mdlContainerIT<KEY,TYPE> NAME ## IT;

#define MDLCONTAINER_IMPL(KEY,TYPE,NAME) \
COWLIST_ITER_IMPL(TYPE ## COW,NAME ## COWLIST);\
COWMAP_ITER_IMPL(KEY,TYPE ## COW,NAME ## MAP);\
COWMAPUTILS_IMPL(KEY,TYPE ## COW);\
template class mdlContainer<KEY,TYPE>;\
template class mdlContainerIT<KEY,TYPE>;

#endif