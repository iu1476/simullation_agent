#ifndef odbSequence_T
#define odbSequence_T

#include <odbSequence.h>

template <class ITEM, class LIST>
odbSequence<ITEM, LIST>::odbSequence()
{
    // do nothing
}

template <class ITEM, class LIST>
odbSequence<ITEM, LIST>::odbSequence(const LIST& copy)
    :   LIST(copy)
{
    // do nothing
}

template <class ITEM, class LIST>
odbSequence<ITEM, LIST>::odbSequence(const ITEM* array, int arrayLen)
    :   LIST(array, arrayLen, 0)
{
    // do nothing
}

template <class ITEM, class LIST>
odbSequence<ITEM, LIST>::odbSequence(int size)
    :   LIST(cowEstimateLength, size)
{
    // do nothing
}

template <class ITEM, class LIST>
int odbSequence<ITEM, LIST>::size() const
{
    return Length();
}

template <class ITEM, class LIST>
int odbSequence<ITEM, LIST>::allocatedSize() const
{
    return (Length() + 15) & 0xFFFFFFF0;
}

template <class ITEM, class LIST>
bool odbSequence<ITEM, LIST>::isEmpty() const
{
    return LIST::IsEmpty();
}

// Grow sequence to *at least* the passed in size
template <class ITEM, class LIST>
bool odbSequence<ITEM, LIST>::grow(int newSize)
{
    LIST::Resize(newSize);
    return true;
}

template <class ITEM, class LIST>
void odbSequence<ITEM, LIST>::append(const ITEM& item)
{
    LIST::Append(item);
}

template <class ITEM, class LIST>
void odbSequence<ITEM, LIST>::append(const odbSequence& list)
{
    LIST::Concatenate(list);
}

template <class ITEM, class LIST>
bool odbSequence<ITEM, LIST>::isMember(const ITEM& item) const
{
    return IsMember(item);
}

template <class ITEM, class LIST>
int odbSequence<ITEM, LIST>::findFirst(const ITEM& item) const
{
    int idx = LIST::FindMember(item);

    if (idx < 0)
        return Length();
    else
        return idx;
}

template <class ITEM, class LIST>
bool odbSequence<ITEM, LIST>::isEqual(const odbSequence& rhs) const
{
    return LIST::IsEqual(rhs);
}

template <class ITEM, class LIST>
ITEM& odbSequence<ITEM, LIST>::get(int i)
{
    return (ITEM&)LIST::Get(i);
}

template <class ITEM, class LIST>
const ITEM& odbSequence<ITEM, LIST>::constGet(int i) const
{
    return (const ITEM&)LIST::ConstGet(i);
}

template <class ITEM, class LIST>
const ITEM& odbSequence<ITEM, LIST>::operator[](int i) const
{
    ITEM item;
    const_cast<odbSequence<ITEM, LIST>*>(this)->Fill(i + 1, item);
    return (const ITEM&)LIST::ConstGet(i);
}


template <class ITEM, class LIST>
odbSequence<ITEM, LIST> odbSequence<ITEM, LIST>::slice(int first, int last) const
{
    return LIST::Slice(first, last);
}

template <class ITEM, class LIST>
bool odbSequence<ITEM, LIST>::insert(int i, const ITEM& item)
{
    LIST::InsertIndex(i, item);
    return true;
}

template <class ITEM, class LIST>
bool odbSequence<ITEM, LIST>::remove(int i)
{
    LIST::RemoveIndex(i);
    return true;
}

template <class ITEM, class LIST>
void odbSequence<ITEM, LIST>::clearAll()
{
    LIST::Clear();
}

#endif