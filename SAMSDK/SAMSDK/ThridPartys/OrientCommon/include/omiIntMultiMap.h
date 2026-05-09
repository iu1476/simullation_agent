#ifndef omiIntMultiMap_h
#define omiIntMultiMap_h

#pragma warning (disable: 4584)

//Begin Local Includes
#include <omiIntTable.h>

// Forward Declarations
template <class T>
struct cowDirect;

template <class T>
class omiIntMultiMapIterator;

template <class T>
class omiIntMultiMap;

//Class Definition
template <class T>
struct omiIntMultiMapLink
{
    T value;
    omiIntMultiMapLink<T>* next;
};

template <class T>
class omiIntMultiMapLinkBlock
{
public:
    omiIntMultiMapLinkBlock(int blocksize) :
        linkBlock(new omiIntMultiMapLink<T>[blocksize]),
        nextBlock(0)
    {
    }

    ~omiIntMultiMapLinkBlock()
    {
        if (linkBlock) delete[] linkBlock;
    }
    omiIntMultiMapLink<T>* linkBlock; // 0, 0
    omiIntMultiMapLinkBlock<T>* nextBlock; // 8, 1
};

template <class T>
class omiIntMultiMap : private omiIntTable<void*>
{
    friend class omiIntMultiMapIterator<T>;
    friend struct cowDirect<omiIntMultiMap<T> >;

    typedef omiIntMultiMapLinkBlock<T> LinkArray;
    typedef omiIntTable<void*> KeyIntTable;


public:

    typedef omiIntMultiMapLink<T>* LinkPtr;

    omiIntMultiMap();

    virtual ~omiIntMultiMap();

    //insert key,value pair regardless of other existing identical pairs
    bool Insert(int, const T&);

    //insert key,value pair only if the pair is unique
    bool InsertUnique(int key, const T& value)
    {
        if (IsMember(key, value)) return false;
        return Insert(key, value);
    }

    //Expose the private IsMember function of the Inherited omiIntTable
    bool IsMember(int key) const { return KeyIntTable::IsMember(key); }

    //does a specific key,value pair exist
    bool IsMember(int, const T&) const;

    //remove all entries for a given key
    bool Remove(int);

    //remove a specific key,value entry
    bool Remove(int, const T&);

    //remove all entries
    void Clear();

    //get first value for a given key (const), returns null if not found
    LinkPtr ConstGetFirst(int key) const
    {
        return (LinkPtr)KeyIntTable::ConstGet(key);
    }

    //get first value for a given key (non-const), returns null if not found
    LinkPtr GetFirst(int key)
    {
        return (LinkPtr)KeyIntTable::Get(key);
    }

    int Size() const { return (int)multiMapSize; }

    bool IsEmpty() const { return multiMapSize == 0; }

    const KeyIntTable& KeyTable() const { return *this; }

    //sort values for each key based on the input compar function
    // compar returns an int which is less than, equal to or greater than 0
    // based on whether the first T is less than, equal to or greater than the second
    // BEWARE:  This is using an insertion sort scheme which assumes small (<<50) values/key!!!!!!
    void SortValues(int (*compar)(const T&, const T&));

    //Values are stored in a blocked allocation structure.  Remove will automatically call this
    //when the allocated space > 50% empty due to removals.  Because the values are appended to
    //the internal storage area based on insertion order, calling CompressValues() will also reorder
    //the internal storage based on keys (SortValues will do this too).  If traversal of the Map
    //is performance critical for multiple traversals, this operation may be advantageous.
    void CompressValues();

    //Deep copy of the map
    omiIntMultiMap<T>* Copy() const;

private:

    unsigned int multiMapSize; // 28, 7
    unsigned int maxLinkCount; // 32, 8
    LinkArray* firstLinkBlock; // 40, 5
    int currentLinkCount; // 48, 12
    LinkPtr currentLink; // 56, 7

    static int DefaultCompare(const T&, const T&);
protected:
    omiIntMultiMap(const omiIntMultiMap<T>&);
};


template <class T>
class omiIntMultiMapIterator
{
public:
    typedef omiIntMultiMapLink<T>* LinkPtr;

    omiIntMultiMapIterator(const omiIntMultiMap<T>& table);

    ~omiIntMultiMapIterator();

    void First();

    void Next()
    {
        currentLink = currentLink->next;
        if (!currentLink)
        {
            keyIter.Next();
            if (!keyIter.IsDone())
                currentLink = (LinkPtr)multiMap.ConstGet(keyIter.CurrentKey());
        }
    }

    const T& CurrentValue() const
    {
        return currentLink->value;
    }

    int CurrentKey() const
    {
        return keyIter.CurrentKey();
    }

    bool IsDone() const
    {
        return (currentLink == 0) && keyIter.IsDone();
    }

private:
    omiIntTableIterator<void*> keyIter; // 0, 0
    LinkPtr currentLink; // 144, 18
    const omiIntMultiMap<T>& multiMap; // 152, 19
};

#define OMIINTMULTIMAP_IMPL( VALUE, NAME ) \
template struct omiIntMultiMapLink<VALUE>; \
template class omiIntMultiMap<VALUE>; \
template class omiIntMultiMapIterator<VALUE>; 

#define OMIINTMULTIMAP_DECL( VALUE, NAME ) \
typedef omiIntMultiMap<VALUE> NAME;    \
typedef omiIntMultiMapLink<VALUE> NAME ## Link;    \
typedef omiIntMultiMapIterator<VALUE> NAME ## IT;

#endif