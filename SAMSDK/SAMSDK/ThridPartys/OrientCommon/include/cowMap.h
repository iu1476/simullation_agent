/* -*- mode: c++ -*- */
#ifndef cowMap_h
#define cowMap_h

//
// Includes
//
#include <assert.h>

// Begin local includes
#include <cowCOW.h>

//
// Forward declarations
//
template <class Key, class Value>
class cowConstMapIterator;

template <class Key, class Value>
class cowConstMapSortedIt;

//
// Class definition
//

/////////////////////////////////////////////
// DNOTE: This class represent a Many:One cowMap.
/////////////////////////////////////////////

template <class Key, class Value>
struct cowMapNode
{
public:
    Key           key;
    Value         val;
    typedef cowCOW<cowMapNode<Key, Value>, cowDirect<cowMapNode<Key, Value> > > NodePtr;
    NodePtr    l;
    NodePtr    r;

    inline cowMapNode(const Key&, const Value&);
};


template <class Key, class Value>
class cowMap
{
public:
    inline cowMap();

    ////////////////////
    // Basic
    bool Remove(const Key&);
    bool Insert(const Key&, const Value&);

    ////////////////////
    // Lookup a value:
    const Value& ConstGet(const Key&) const;

    ////////////////////
    // Access a value
    Value& Get(const Key&);

    ////////////////////
    // Test membership
    bool IsMember(const Key&) const;

    // Return Size of Map
    int  Size() const { return size; }

    // Is Map empty?
    inline bool IsEmpty() const;

    // Clear the Map
    inline void Clear();

private:

    typedef cowCOW<cowMapNode<Key, Value>, cowDirect<cowMapNode<Key, Value> > > NodePtr;
    NodePtr head;
    int  size;

    friend class cowConstMapIterator<Key, Value>;
    friend class cowConstMapSortedIt<Key, Value>;

};

template <class Key>
inline bool cowMapBit(const Key& key, int b);

//
// Const Iterator over Map
// NOT SAFE to change Map while iterating over it!
//
template <class Key, class Value>
class cowConstMapIterator
{
public:

    inline cowConstMapIterator(const cowMap<Key, Value>& m);
    ~cowConstMapIterator();

    void   First();

    void   Next() {
        if (!IsDone())
            index++;
    }

    bool   IsDone() const {
        assert(nodes && "Need to call First() on iterator.");
        return bool(nodes[index] == 0);
    }

    const Value& CurrentValue() const {
        assert(nodes && "Need to call First() on iterator.");
        return nodes[index]->val;
    }

    const Key& CurrentKey() const {
        assert(nodes && "Need to call First() on iterator.");
        return nodes[index]->key;
    }

private:
    // copy-constructor and assignment operator would be tricky, and
    // they don't seem very useful. So, wait until somebody needs them.
    //
    cowConstMapIterator(const cowConstMapIterator<Key, Value>&);
    cowConstMapIterator<Key, Value>&
        operator=(const cowConstMapIterator<Key, Value>&);

    typedef cowCOW<cowMapNode<Key, Value>,
        cowDirect<cowMapNode<Key, Value> > > NodePtr;

    // buildup a list of nodes to iterate over; 
    // recursively used by First()
    void Nodes(const NodePtr&, int&);

    cowMap<Key, Value>          map;
    int                          index;
    cowMapNode<Key, Value>** nodes;
};

//
// Const SORTED Iterator over Map
// NOT SAFE to change Map while iterating over it!
//

template <class Key, class Value>
class cowConstMapSortedIt
{
public:

    // Sort order
    enum SortOrderEnm { ASCENDING, DESCENDING, CUSTOM };

    // Default ctor uses the default ascending SortCmp routine
    inline cowConstMapSortedIt(const cowMap<Key, Value>& m);

    // Let's you choose a DESCENDING sort
    inline cowConstMapSortedIt(const cowMap<Key, Value>& m,
        SortOrderEnm s);

    // This ctor allows you to pass a custom compare routine which
    // will be used when sorting
    inline cowConstMapSortedIt(const cowMap<Key, Value>& m,
        int (*cmpFun)(const void*, const void*));

    ~cowConstMapSortedIt();

    void   First();

    void   Next() {
        if (!IsDone())
            index++;
    }

    bool   IsDone() const {
        assert(nodes && "Need to call First() on iterator.");
        return bool(nodes[index] == 0);
    }

    const Value& CurrentValue() const {
        assert(nodes && "Need to call First() on iterator.");
        return nodes[index]->val;
    }

    const Key& CurrentKey() const {
        assert(nodes && "Need to call First() on iterator.");
        return nodes[index]->key;
    }

    // The Ascending comparison function. Specialize this if you
    // need to sort in some other fashion. Done as a member so
    // that the template does not have to be instantiated
    // separately
    static int AscSortCmp(const void* a, const void* b);

    // The Descending comparison function. Specialize this if you
    // need to sort in some other fashion. Done as a member so
    // that the template does not have to be instantiated
    // separately
    static int DescSortCmp(const void* a, const void* b);

private:
    // copy-constructor and assignment operator would be tricky, and
    // they don't seem very useful. So, wait until somebody needs them.
    //
    cowConstMapSortedIt(const cowConstMapSortedIt<Key, Value>&);
    cowConstMapSortedIt<Key, Value>&
        operator=(const cowConstMapSortedIt<Key, Value>&);

    typedef cowCOW<cowMapNode<Key, Value>,
        cowDirect<cowMapNode<Key, Value> > > NodePtr;

    // buildup a list of nodes to iterate over; 
    // recursively used by First()
    void Nodes(const NodePtr&, int&);

    cowMap<Key, Value>          map;
    int                          index;
    cowMapNode<Key, Value>** nodes;

    // Default is an ascending sort
    SortOrderEnm                 sortOrder;

    // The comparison function to use
    int (*compar)(const void*, const void*);

};


//
// Inlines
//

template <class Key, class Value>
inline cowMapNode<Key, Value>::cowMapNode(
    const Key& k, const Value& v
)
    : key(k), val(v), l(0), r(0)
{ }

template <class Key, class Value>
inline cowMap<Key, Value>::cowMap()
    : head(0), size(0)
{ }

// Is Map empty?
template <class Key, class Value>
inline bool cowMap<Key, Value>::IsEmpty() const
{
    return head.IsNull();
}

template <class Key, class Value>
inline void cowMap<Key, Value>::Clear()
{
    // this should be all that is needed
    head = 0;
    size = 0;
}

template <class Key, class Value>
inline cowConstMapIterator<Key, Value>::cowConstMapIterator(
    const cowMap<Key, Value>& m
)
    : map(m), index(0),
    nodes(0)
{ }

template <class Key, class Value>
inline cowConstMapSortedIt<Key, Value>::cowConstMapSortedIt(
    const cowMap<Key, Value>& m
)
    : map(m), index(0), sortOrder(ASCENDING),
    nodes(0), compar(cowConstMapSortedIt<Key, Value>::AscSortCmp)
{ }

template <class Key, class Value>
inline cowConstMapSortedIt<Key, Value>::cowConstMapSortedIt(
    const cowMap<Key, Value>& m,
    SortOrderEnm s
)
    : map(m), index(0), sortOrder(s),
    nodes(0),
    compar(s == DESCENDING ?
        cowConstMapSortedIt<Key, Value>::DescSortCmp :
        cowConstMapSortedIt<Key, Value>::AscSortCmp)
{ }

template <class Key, class Value>
inline cowConstMapSortedIt<Key, Value>::cowConstMapSortedIt(
    const cowMap<Key, Value>& m,
    int (*cmpFun)(const void*, const void*)
)
    : map(m), index(0), sortOrder(CUSTOM),
    nodes(0), compar(cmpFun)
{ }

//
// The COW_MAP_DECL macro declares a cowMap and 
// forward declares a MapIter. You choose the NAME.
//
// The COW_MAP_ITER_DECL macro declares the cowMap *AND* 
// the Iterator. Use this one if you need an iterator. The iterator
// name is the name you pass, concatenated with 'IT'.
//
// CHOOSE one *OR* the other!
// Use the *_DECL macros in your .h file
//
#define COWMAP_DECL(KEY,VALUE,NAME) \
typedef cowMapNode<KEY,VALUE> NAME ## ND; \
typedef cowConstMapIterator<KEY,VALUE> NAME ## IT; \
typedef cowConstMapSortedIt<KEY,VALUE> NAME ## SIT; \
COWCOW_DECL(NAME ## ND); \
typedef cowMap<KEY,VALUE> NAME;

#define COWMAP_ITER_DECL(KEY,VALUE,NAME) \
COWMAP_DECL(KEY,VALUE,NAME); \
typedef cowConstMapIterator<KEY,VALUE> NAME ## IT;

#define COWMAP_SORTED_ITER_DECL(KEY,VALUE,NAME) \
COWMAP_DECL(KEY,VALUE,NAME); \
typedef cowConstMapSortedIt<KEY,VALUE> NAME ## SIT;

//
// These macros go in the .C file.
//
// CHOOSE one *OR* the other!
// Use the one that matches the _DECL that you chose.
//
// Remember to include cowMap.T!
//
#define COWMAP_IMPL(KEY,VALUE,NAME) \
COWCOW_IMPL(NAME ## ND); \
template class cowMapNode<KEY,VALUE>; \
template class cowMap<KEY,VALUE>;

#define COWMAP_ITER_IMPL(KEY,VALUE,NAME) \
COWMAP_IMPL(KEY,VALUE,NAME); \
template class cowConstMapIterator<KEY,VALUE>;

#define COWMAP_SORTED_ITER_IMPL(KEY,VALUE,NAME) \
COWMAP_IMPL(KEY,VALUE,NAME); \
template class cowConstMapSortedIt<KEY,VALUE>;



#endif  // #ifdef cow_Map_h