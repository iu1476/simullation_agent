/* -*- mode: c++ -*- */
#ifndef mdlIdRepositoryOfCows_h
#define mdlIdRepositoryOfCows_h

template <class Key, class Value>
class mdlIdRepositoryOfCowsIT;

// Includes

// Begin local includes
#include <typTypeTag.h>
#include <mdlExtension.h>
#include <mdlRepository.h>
#include <cowArrayCOW.h>
#include <cowBtree.h>
#include <cowBtreeUtils.h>
#include <cowBtreeUint2Uint.h>
#include <cowCountedHld.h>
#include <cowCopy.h>
#include <cowCOW.h>
#include <cowList.h>
#include <clsxcBtree.h>
#include <clsxpBtreeString2Uint.h>

/////////////////////////////////////////////////
///
///  mdlIdRepositoryOfCows
///
///      a name to id to object btreeing repository. Each object in the
///      repository has both an ID and a name. Either key can be used
///      to retreive an instance of the object. In this type of repository
///      the name of an object is allowed to change without changing the ID
///      of the object. This feature is used to support renamin instances
///      without having to "re-wire" objects which hold references by ID. The
///      ID of an object cannot be changed.
///
///      The standard repository interface is implemented by this 
///      repository, and this is the interface that is exported to python.
///
///      This design allows the client of an object to decide if a reference
///      to an object is hard (holds by ID) or soft (holdes by name).
template <class Key, class Value>
class mdlIdRepositoryOfCows : public mdlRepository
{
public:
    // Constructors, Destructor
    mdlIdRepositoryOfCows() :lastID(0) {};    // nothing to do in the constructor 
    ~mdlIdRepositoryOfCows();

    //
    // Interface
    //
    virtual bool Remove(const Key&);
    virtual bool Insert(const Key&, const Value&);
    virtual bool Insert(const Key&, Value*);  //adopt insert method
    virtual bool IsMember(const Key&) const;
    virtual bool IsMember(uint) const;
    virtual bool IsEmpty() const;
    virtual void Clear();
    virtual int Size() const;

    virtual Value& Get(const Key&);
    virtual const Value& ConstGet(const Key&) const;

    virtual Value& Get(uint);
    virtual const Value& ConstGet(uint) const;

    virtual bool Rename(const Key& oldKey, const Key& newKey);

    virtual uint GetID(const Key&) const; // get ID from Key
    virtual Key GetKey(uint) const;    // get key from ID

    uint NextID() const { return (lastID + 1); } // id for next insert

    virtual cowList<Key> Keys() const { return cowBtreeUtils<Key, uint>::cowKeys(nameToID.ConstMap()); }
    virtual cowList<cowArrayCOW<Value, cowVirtual<Value> > > Values() const;
    virtual cowList<uint> IDs() const { return cowBtreeUtils<Key, uint>::cowValues(nameToID.ConstMap());}
    virtual mdlExtension* Copy() const;

protected:
    clsxpBtreeString2Uint nameToID; // 24
    clsxcBtree<uint, cowArrayCOW<Value, cowVirtual<Value> >, Value > IDToObj; // 48
    uint lastID; // 88, 22

public:
    // Messaging/database interface
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    friend class mdlIdRepositoryOfCowsIT<Key, Value>;

public:

    // DDB interface
    mdlIdRepositoryOfCows(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();

private:

    static const char* DBClassName();
    clsUid m_ClsUid;
};

// Iterator class to hide the cows

template <class Key, class Value>
class mdlIdRepositoryOfCowsIT
{
public:

    mdlIdRepositoryOfCowsIT(const mdlIdRepositoryOfCows<Key, Value>& map);

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const Key& CurrentKey() const { return iter.CurrentItem(); }
    const Value& CurrentValue() const { return m.ConstGet(iter.CurrentItem()); }

private:

    cowListIter<Key> iter;
    const mdlIdRepositoryOfCows<Key, Value> m;
};


// Macros for instantiation of the Repositories
#define MDLIDREPOSITORY_OFCOWS_DECL(KEY,TYPE,NAME)            \
    CLSxcBTREE_DECL(uint,TYPE ## COW, TYPE, NAME ## BTREE); \
    COWLIST_ITER_DECL(TYPE ## COW,NAME ## COWLIST);           \
    typedef mdlIdRepositoryOfCows<KEY,TYPE> NAME;             \
    typedef mdlIdRepositoryOfCowsIT<KEY,TYPE> NAME ## IT


#define MDLIDREPOSITORY_OFCOWS_IMPL(KEY,TYPE,NAME)            \
    template <> typTypeTag                                    \
    mdlIdRepositoryOfCows<KEY,TYPE>::TypeId()                 \
    {                                                          \
        return TYP_TIX_ ## NAME;                               \
    }                                                          \
    template <> const char *                                   \
    mdlIdRepositoryOfCows<KEY,TYPE>::DBClassName()            \
    {                                                          \
        return #NAME;                                          \
    }                                                          \
    COWLIST_ITER_IMPL(TYPE ## COW,NAME ## COWLIST);           \
    CLSxcBTREE_IMPL(uint,TYPE ## COW,TYPE,NAME ## BTREE);   \
    COWBTREEUTILS_IMPL(uint,TYPE ## COW);                   \
    template class mdlIdRepositoryOfCows<KEY,TYPE>;           \
    template class mdlIdRepositoryOfCowsIT<KEY,TYPE>;           \
    template class clsAbsTypeAdapter<NAME>;                   \
    template class clsTypeAdapter<NAME>;


#endif  // #ifdef mdl_IdRepositoryOfCows_h