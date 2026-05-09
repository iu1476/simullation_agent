/* -*- mode: c++ -*- */
#ifndef mdlRepositoryTemplates_h
#define mdlRepositoryTemplates_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: mdlRepositoryTemplates.h
// 
// Purpose:
//
// Two templates are provided for "standard" implementations of repositories
// these should be used when the implementation is appropriate. 
//     1. mdlMapOfCowsRepository<T>: a repository that uses a cow_map as
//                                    underlying implementation data struct.
//                                    The map holds cows in this case.
//     2. mdlIDRepository<T>:  a repository that uses a two cow_maps to
//                              map from name to id and id to object.
//                              This type of repository is used when 
//                              clients wish to hold references to the object
//                              by an identifier that does not change when
//                              the object is renamed.
// 
// Since each repository must be savable in the database, we include the
// database interface
//

//
// Forward Declarations
//
class clsReadVisitor;
class clsWriteVisitor;

template <class Key, class Value>
class mdlMapOfCowsRepositoryIT;

// Includes

// Begin local includes
#include <typTypeTag.h>
#include <mdlExtension.h>
#include <mdlRepository.h>
#include <cowCountedHld.h>
#include <cowCopy.h>
#include <cowBtreeUtils.h>
#include <clsTypeAdapter.h>
#include <clsClassRegistrar.h>
#include <clsxcBtree.h>
#include <clsxoBtree.h>
#include <clsxpBtreeString2Uint.h>
#include <clsIntCOW.h>
#include <clsUid.h>

/////////////////////////////////////////////////
///
///  mdl_MapOfCowsRepository
///
///     a name to object mapping repository. A cow_String is the 
///     key to the map. In this way the mdl_MapOfCowsRepository is said to
///     name the cows that it holds.

template <class Key, class Value>
class mdlMapOfCowsRepository : public mdlRepository
{
public:

    mdlMapOfCowsRepository();
    ~mdlMapOfCowsRepository();

    // Interface

    bool Remove(const Key&);
    bool Insert(const Key&, const Value&);
    bool Insert(const Key&, Value*); // adopt insert method
    bool IsMember(const Key&) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    cowBtree<Key, cowArrayCOW<Value, cowVirtual<Value> > >& GetMap();
    const cowBtree<Key, cowArrayCOW<Value, cowVirtual<Value> > >& ConstGetMap() const;

    Value& Get(const Key&);
    const Value& ConstGet(const Key&) const;

    const cowList<Key>& Keys() const;

    virtual mdlExtension* Copy() const;

    // Timestamp
    void UpdateTimeStamp();
    double GetTimeStamp() const { return _timestamp; }

private:
    clsxcBtree<Key, cowArrayCOW<Value, cowVirtual<Value> >, Value > map;

    double _timestamp;
    mutable cowList<Key> keys;
    mutable bool recalcKeys;
public:
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    friend class mdlMapOfCowsRepositoryIT<Key, Value>;

public:
    mdlMapOfCowsRepository(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();

private:
    static const char* DBClassName();
    clsUid m_ClsUid;
};

// Iterator class to hide the cows

template <class Key, class Value>
class mdlMapOfCowsRepositoryIT
{
public:

    mdlMapOfCowsRepositoryIT(const mdlMapOfCowsRepository<Key, Value>&);

    void First() { iter.First(); }
    void Next() { iter.Next(); }
    bool IsDone() const { return iter.IsDone(); }

    const Key& CurrentKey() const { return iter.CurrentItem(); }
    const Value& CurrentValue() const { return m.ConstGet(iter.CurrentItem()); }

private:
    cowListIter<Key> iter;
    const mdlMapOfCowsRepository<Key, Value> m;
};


// Macros for instantiation of the Repositories

#define MDLMAP_OF_COWS_REPOSITORY_DECL(KEY,TYPE,NAME)          \
    CLSxcBTREE_DECL(KEY,TYPE ## COW,TYPE,NAME ## BTREE);       \
    COWLIST_ITER_DECL(TYPE ## COW,NAME ## COWLIST);            \
    typedef mdlMapOfCowsRepository<KEY,TYPE> NAME;             \
    typedef mdlMapOfCowsRepositoryIT<KEY,TYPE> NAME ## IT;     \
    template <> const char *mdlMapOfCowsRepository<KEY,TYPE>::DBClassName(); 


// The instantiation of cow_List was added solely because we chose to 
// instantiate the cow_Keys and cow_Values functions together. We will rectify 
// this when we eliminate cow_List. 
// 
#define MDLMAP_OF_COWS_REPOSITORY_IMPL(KEY,TYPE,NAME)                  \
    template <> typTypeTag                                             \
    mdlMapOfCowsRepository<KEY,TYPE>::TypeId()                         \
    {                                                                   \
        return TYP_TIX_ ## NAME;                                        \
    }                                                                   \
    template <> const char *mdlMapOfCowsRepository<KEY,TYPE>::DBClassName() \
    {                                                                   \
        return #NAME;                                                   \
    }                                                                   \
    COWLIST_ITER_IMPL(TYPE ## COW,NAME ## COWLIST);                    \
    CLSxcBTREE_IMPL(KEY,TYPE ## COW,TYPE,NAME ## BTREE);               \
    COWBTREEUTILS_IMPL(KEY,TYPE ## COW);                               \
    template class mdlMapOfCowsRepository<KEY,TYPE>;                   \
    template class mdlMapOfCowsRepositoryIT<KEY,TYPE>;                 \
    template class clsAbsTypeAdapter<NAME>;                            \
    template class clsTypeAdapter<NAME>



/////////////////////////////////////////////////
///
///  mdl_IDRepository
///
///      a name to id to object mapping repository. Each object in the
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
class mdlIDRepository : public mdlRepository
{
    typedef mdlIDRepository<Key, Value> MyClass;
public:
    // Constructors, Destructor
    mdlIDRepository() :lastID(0), recalcKeys(true), recalcIds(true) {};    // nothing to do in the constructor 
    ~mdlIDRepository();

    //
    // Interface
    //
    bool Remove(const Key&);
    bool Insert(const Key&, const Value&);
    bool IsMember(const Key&) const;
    bool IsMember(uint) const;
    bool IsEmpty() const;
    void Clear();
    int Size() const;

    Value& Get(const Key&);
    const Value& ConstGet(const Key&) const;

    Value& Get(uint);
    const Value& ConstGet(uint) const;

    bool Rename(const Key& oldKey, const Key& newKey);

    uint GetID(const Key&) const; // get ID from Key
    const Key& GetKey(uint) const; // get key from ID

    uint NextID() const { return (lastID + 1); } // id for next insert

    const cowList<Key>& Keys() const;
    cowList<Value> Values() const { return cowBtreeUtils<uint, Value>::cowValues(IDToObj); }
    const cowList<uint>& IDs() const;

    virtual mdlExtension* Copy() const;

protected:
    clsxpBtreeString2Uint   nameToID;
    clsxoBtree<uint, Value>  IDToObj;
    uint lastID;

public:
    // Messaging/database interface
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    mdlIDRepository(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();

private:
    static const char* DBClassName();
    clsUid m_ClsUid;
    mutable cowList<Key> keys;
    mutable cowList<uint> ids;
    mutable bool recalcKeys;
    mutable bool recalcIds;
};


// Macros for instantiation of the Repositories
//
#define MDLIDREPOSITORY_DECL(KEY,TYPE,NAME)            \
    CLSxoBTREE_DECL(uint,TYPE,NAME ## BTREE);        \
    typedef mdlIDRepository<KEY,TYPE> NAME;

#define MDLIDREPOSITORY_IMPL(KEY,TYPE,NAME)                            \
    template <> typTypeTag                                             \
    mdlIDRepository<KEY,TYPE>::TypeId()                                \
    {                                                                   \
        return TYP_TIX_ ## NAME;                                        \
    }                                                                   \
    template <> const char *mdlIDRepository<KEY,TYPE>::DBClassName()   \
    {                                                                   \
        return #NAME;                                                   \
    }                                                                   \
    CLSxoBTREE_IMPL(uint,TYPE,NAME ## BTREE);                        \
    COWBTREEUTILS_IMPL(uint,TYPE);                                   \
    template class mdlIDRepository<KEY,TYPE>;                       \
    template class clsAbsTypeAdapter<NAME>;                         \
    template class clsTypeAdapter<NAME>;

#endif  // mdl_RepositoryTemplates_h
