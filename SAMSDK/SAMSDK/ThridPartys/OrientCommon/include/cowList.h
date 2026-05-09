/* -*- mode: c++ -*- */
#ifndef cowList_h
#define cowList_h

///////////////////////////////////////////////////////////////////////////////
//
// Description:
//
//    The cowList class template provides an expandable list interface with 
//    blocked array performance. 
//

//
// Begin local includes
//

#include <cowCounter.h>

//
// Forward Declarations
//
template <class Item> class cowListIter;


//
// Class definition
//

// A picture is worth lotsa comments:

/*
   Box #1           Box #2     Box #3        Box #4
+-----------+
|cowList   |   
+-----------+   +--->+-+    +-------------+
|blockLimit |   |   0|*+--->|cowListBlock|
|blockSize  |   |    +-+    +-------------+
|array      +---+   1|*+    |blockSize    |  +-+
+-----------+        +-+    +T*           +->|T|0
                    2|*+    +-------------+  +-+
                     +-+                     |T|1
                    3|*+                     +-+
                     +-+                     |T|2
                    4|*+                     +-+
                     +-+                     |T|3
                    5|*+                     +-+
                     +-+                     |T|4
                     +.+                     +-+
         blockLimit-1|*|                     |T|blockSize-1
                     +-+                     +-+
*/

// Box #2 will grow vertically as needed. Box #4 is fixed in length
// (and == blockSize). Each cowListBlock (#3) is lazily allocated
// and then pointed to by a slot in Box #2. When Box #2 is copied, the
// new slots point to the old blocks until a Get is done, and then the
// block is copied.

//
// cowListBlock HELPER CLASS: this holds the array of T's
//

template <class Item>
class cowListBlock : public cowCounter
{
public:

    cowListBlock(int sz);

    ~cowListBlock();

    // mutator
    Item& Get(int i) { return arr[i]; }

    // accessor
    const Item& ConstGet(int i) const { return arr[i]; }
    const Item* Items() const { return arr; }

private:
    Item      *arr;

    cowListBlock(const cowListBlock<Item>&);
    cowListBlock<Item>& operator=(const cowListBlock<Item>&);
};


// The following are necesary to avoid conflict with short list constructors.
enum cowListConstruct { cowEstimateLength };
enum cowListFill { cowFill };

//
// This is the REAL CLASS you want to use
//

template <class Item>
class cowList
{
    friend class cowListIter<Item>;

public:
    // Default constructor allocates nothing. Avoid it unless your list will 
    // always be small. 
    inline cowList();

    // This is the preferred constructor. Be generous in your estimate. A
    // block length of roughly 1/16th of your estimate will be calculated.
    inline cowList(cowListConstruct, int);

    // This is constructor initializes the list a uniform value. 
    inline cowList(cowListFill, int length, const Item& item = Item());

    // Initialize with a native array. The second argument will be taken as
    // the estimated length, if none is provided.
    inline cowList(const Item* C_arr, int C_arrLen, int estimate = 0);

    // Short list constructors -- for very short lists.
    inline cowList(const Item&);
    inline cowList(const Item&, const Item&);
    inline cowList(const Item&, const Item&, const Item&);
    inline cowList(const Item&, const Item&, const Item&, const Item&);
    inline cowList(const Item&, const Item&, const Item&, const Item&, const Item&);

    // The Big Three must be implemented explicitly.
    ~cowList();
    cowList(const cowList<Item>&);
    cowList<Item>& operator=(const cowList<Item>&);

    // Member Fuctions:

    // Release everthing -- revert to default object.
    cowList<Item>&    Clear() { return Resize(0); }

    // Adding
    cowList<Item>&    Append(const Item& item); 
    cowList<Item>&    Concatenate(const cowList<Item>& lst);
    cowList<Item>&    InsertIndex(int, const Item&);
    cowList<Item>&    Prepend(const Item& item); 
    cowList<Item>&    Fill(int length, const Item& item = Item()); 

    // Removing
    cowList<Item>&    RemoveIndex(int index);
    cowList<Item>&    RemoveLast()  { return RemoveIndex(length - 1); }
    cowList<Item>&    RemoveFirst() { return RemoveIndex(0); }
    Item Pop();

    // Queries
    int   Length() const { return length; }
    bool  IsEmpty() const { return length == 0; }

    // Protection

    // This method throws an exception if the index is out-of-range.
    inline int CheckIndex(int index) const;

    // Accessors

    // Assert that the member exists.
    const Item&  ConstGet(int i) const { return UncheckedConstGet(CheckIndex(i)); }
    const Item&  First() const { return ConstGet(0); }
    const Item&  Last()  const { return ConstGet(length-1); }

    // Assume that the member exists.
    // Use with CAUTION.
    inline const Item& UncheckedConstGet(int i) const;

    // The index operator is provided for syntactic convenience.
    const Item& operator[](int i) const { return ConstGet(i); }

    // Mutator
    Item& Get(int i);

    // The Resize method will expand or shrink the list. Expansion will do no
    // more than to increase the number of pointers to blocks. Shrinking will
    // destroy any items between the new and old length, and release any empty
    // blocks.
    cowList<Item>& Resize(int newSize);

    // This method is provided for the corresponding constructor. It behaves
    // like an assignment if called directly.
    cowList<Item>& SetFromArray(const Item* C_arr, int C_arrLen);

    // Like Python slice. end can be > length; it will be adjusted
    // The output includes start, but *not* end
    cowList<Item> Slice(int start, int end) const;

    // Return a copy of the arraylist as a native C array. Also
    // returns length of the new C array as an inout.
    //
    // WARNING: Caller *must* delete!
    Item* GetCArray(int &len) const;


    // Equality Methods. The following methods require == operators 
    // on the template parameter.
    //
    // To instantiate these members include cow_ListEquality.T
    //
    bool IsMember(const Item &) const; // true iff item == an item in list.
    cowList<Item>& RemoveMember(const Item& key); // remove first item that == key.
    int FindMember(const Item&)  const;

    // The IsEqual method returns true iff each item AND order are equal.
    // Inline Equality and Inequality operators are provided for syntactic 
    // convenience.
    //
    bool IsEqual(const cowList<Item>&) const;

    // Conditional append
    cowList<Item>&  AppendUnlessMember(const Item&);


    // The Difference method computes the disjunction between two sets. An
    // object is in the resulting list if and only if it is in this list,
    // but not in the argument list. This method produces a new list.
    // An inline operator- is provided for syntactic convenience.
    //
    cowList<Item> Difference(const cowList<Item>&) const;

    // Comparison Methods. The following methods require == operators and
    // operator < on the template parameter.
    //
    // To instantiate these members include cow_ListCompare.T
    //
    cowList<Item>& Sort(); // Sort the list in acsending order.

private:

    int  length;
    int  blockLimit;
    int  blockShift;
    int  start;
    cowCounter   *refCount;
    cowListBlock<Item> **array;

    // Helpers
    void CopyArray();
    void Initialize(int);
    void InitializeBlock(const Item*,int,int);
    void IsolateRange(int,int);
    void Prefix();
    void RaiseOutOfRange(int) const;
    void Isolate(int index) { IsolateRange(index,index); }
    inline Item& UncheckedGet(int i);
    inline void  Put(int, const Item&);
    inline void  Destroy(int);

    // private member used in the sort algorithm. Done as a member so that
    // the template does not have to be instantiated separately
    static int SortCmp(const void *, const void *); 
};


//
// List Iterator
//
template <class Item>
class cowListIter
{
public:
    // Constructors & Destructors
    cowListIter(const cowList<Item>&);

    // Member Fuctions:

    bool NotDone() const { return arrayIndex < arrayRange; }
    bool IsDone() const { return ! NotDone(); }

    // Accessing
    const Item& CurrentItem() const { return items[itemIndex]; }

    // return the array index of the current item
    int ArrayIndex() const { return arrayIndex-array.start; }


    cowListIter<Item>&  First();
    cowListIter<Item>&  Next();

// Data Members:
protected:

    cowList<Item> array;
    const Item* items;
    int arrayRange;
    int blockSize;
    int arrayIndex; // index within the array [<arrayRange]
    int itemIndex;  // index within the block [<blockSize]
};


//
// Inlines
//


///////////////////////////////////////////////////////////////////////////////
// Constructors
//

template<class Item>
inline
cowList<Item>::cowList()
{
    Initialize(0);
}

template<class Item>
inline
cowList<Item>::cowList(cowListConstruct, int sz)
{
    Initialize(sz);
}

template<class Item>
inline
cowList<Item>::cowList(cowListFill, int sz, const Item& item)
{
    Initialize(sz);
    Fill(sz, item);
}

template<class Item>
inline
cowList<Item>::cowList(const Item* C_arr, int C_arrLen, int estimate)
{
    Initialize(estimate ? estimate : C_arrLen);
    SetFromArray(C_arr, C_arrLen);
}

template<class Item>
inline
cowList<Item>::cowList(const Item& i1)
{
    Initialize(1);
    Append(i1);
}

template<class Item>
inline
cowList<Item>::cowList(const Item& i1, const Item& i2)
{
    Initialize(2);
    Append(i1).Append(i2);
}

template<class Item>
inline
cowList<Item>::cowList(const Item& i1, const Item& i2, const Item& i3)
{
    Initialize(3);
    Append(i1).Append(i2).Append(i3);
}

template<class Item>
inline
cowList<Item>::cowList(const Item& i1, const Item& i2, const Item& i3,
                         const Item& i4)
{
    Initialize(4);
    Append(i1).Append(i2).Append(i3).Append(i4);
}

template<class Item>
inline
cowList<Item>::cowList(const Item& i1, const Item& i2, const Item& i3,
                         const Item& i4, const Item& i5)
{
    Initialize(5);
    Append(i1).Append(i2).Append(i3).Append(i4).Append(i5);
}

template <class Item>
inline int cowList<Item>::CheckIndex(int i) const
{
    if (0 > i || i >= length)
        RaiseOutOfRange(i);
    return i;
}

template <class Item>
inline const Item& cowList<Item>::UncheckedConstGet(int i) const
{
    int k = start+i;
    int block = k >> blockShift;
    int index = k - (block << blockShift);

    return array[block]->ConstGet(index);
}

// Inline global operators. These must be global operators, rather
// than methods, to avoid explicit instantiation problems with the
// Intel compiler.

template <class Item>
inline bool operator==(const cowList<Item>& a, const cowList<Item>& b)
{
    return a.IsEqual(b);
}

template <class Item>
inline bool operator!=(const cowList<Item>& a, const cowList<Item>& b)
{
    return ! a.IsEqual(b);
}

template <class Item>
inline cowList<Item> operator-(const cowList<Item>& a, const cowList<Item>& b)
{
    return a.Difference(b);
}


//
// Instantiation macros
//

//
// Instantiate the list template over item using the given name
//
#define COWLIST_DECL(ITEM,NAME)\
typedef cowListBlock<ITEM> NAME ## Blk;\
typedef cowList<ITEM> NAME;\
typedef cowListIter<ITEM> NAME ## IT;

//
// The COW_LIST_ITER_* macros never behaved differently than the
// COW_LIST_* macros. They are maintained for temporary compatiblity.
//
#define COWLIST_ITER_DECL(ITEM,NAME)\
COWLIST_DECL(ITEM,NAME)


//
// Explicit instantiators for the template
//
//
#define COWLIST_IMPL(ITEM,NAME)\
template class cowListBlock<ITEM>;\
template class cowList<ITEM>;\
template class cowListIter<ITEM>;

#define COWLIST_ITER_IMPL(ITEM,NAME)\
COWLIST_IMPL(ITEM,NAME)


#endif  // #ifdef cow_List_h
