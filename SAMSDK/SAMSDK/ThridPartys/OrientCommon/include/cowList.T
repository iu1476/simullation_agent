/* -*- mode: c++ -*- */
#ifndef cowList_T
#define cowList_T

#include <cowList.h>
#include <string.h>
#include <algorithm>
#include <iostream>

template <class Item>
cowListBlock<Item>::cowListBlock(int sz)
	: cowCounter()
{
    if (std::is_pod<Item>::value)
        arr = (Item*)malloc(sizeof(Item) * sz);
    else
        arr = new Item[sz];
}

template <class Item>
cowListBlock<Item>::~cowListBlock()
{
    if (std::is_pod<Item>::value)
        free(arr);
    else
        delete[] arr;
}

template <class Item>
cowList<Item>::~cowList()
{
    if (refCount->Decrement())
    {
        Clear();
        delete refCount;
        refCount = 0;
    }
    else
    {
        length = 0;
        blockShift = 4;
        blockLimit = 0;
        start = 0;
        refCount = 0;
        array = 0;
    }
}

template <class Item>
cowList<Item>::cowList(const cowList<Item>& copy)
{
    // OK
    length = copy.length;
    blockLimit = copy.blockLimit;
    blockShift = copy.blockShift;
    start = copy.start;
    refCount = copy.refCount;
    refCount->Increment();
    array = copy.array;
}

template <class Item>
cowList<Item>& cowList<Item>::operator=(const cowList<Item>& copy)
{
    // OK
    if (this != &copy)
    {
        if (refCount->Decrement())
        {
            Resize(0);
            delete refCount;
        }
        length = copy.length;
        blockLimit = copy.blockLimit;
        blockShift = copy.blockShift;
        start = copy.start;
        refCount = copy.refCount;
        refCount->Increment();
        array = copy.array;
    }

    return *this;
}

template <class Item>
cowList<Item>& cowList<Item>::Append(const Item& item)
{
    // OK
    Resize(length + 1);
    IsolateRange(length, length);

    UncheckedGet(length) = item;

    ++length;

    return *this;
}

template <class Item>
cowList<Item>& cowList<Item>::Concatenate(const cowList<Item>& lst)
{
    // OK
    Resize(length + lst.length);
    if (lst.length > 0)
        IsolateRange(length, length + lst.length - 1);

    for (int i = 0; i < lst.length; ++i)
        UncheckedGet(i + length) = lst.ConstGet(i);

    length += lst.length;

    return *this;
}

template <class Item>
cowList<Item>& cowList<Item>::InsertIndex(int index, const Item& item)
{
    // OK
    if (index == length)
        return Append(item);
    if (!index)
        return Prepend(item);

    CheckIndex(index);

    if (index >= (length - index))
    {
        Resize(length + 1);
        IsolateRange(index, length);
        for (int i = length; i > index; --i)
        {
            UncheckedGet(i) = UncheckedConstGet(i - 1);
        }
    }
    else
    {
        Prefix();
        IsolateRange(-1, index);
        --start;
        for (int i = 0; i < index; ++i)
        {
            UncheckedGet(i) = UncheckedConstGet(i + 1);
        }
    }
    UncheckedGet(index) = item;
    ++length;
    return *this;
}

template <class Item>
cowList<Item>& cowList<Item>::Prepend(const Item& item)
{
    // Todo, --start?
    Prefix();
    IsolateRange(-1, -1);
    --start;
    array[start >> blockShift]->Get((start) - (start >> blockShift << blockShift)) = item;

    ++length;

    return *this;
}

template <class Item>
cowList<Item>& cowList<Item>::Fill(int count, const Item& item)
{
    // OK
    if (count > length)
    {
        Resize(count);
        IsolateRange(length, count - 1);
        for (int i = length; i < count; ++i)
        {
            UncheckedGet(i) = item;
        }
        length = count;
    }
    return *this;
}

// Removing
template <class Item>
cowList<Item>& cowList<Item>::RemoveIndex(int index)
{
    // OK
    CheckIndex(index);

    CopyArray();

    int arrayIndex;
    if (index >= length - index)
    {
        IsolateRange(index, length - 1);
        --length;
        for (int i = index; i < length; ++i)
        {
            UncheckedGet(i) = UncheckedGet(i + 1);
        }
        if ((((1 << blockShift) - 1) & (length + start)) != 0)
            return *this;

        arrayIndex = (length + start) >> blockShift;
    }
    else
    {
        IsolateRange(0, index);
        --length;
        for (int i = index; i > 0; --i)
        {
            UncheckedGet(i) = UncheckedGet(i - 1);
        }
        ++start;
        if ((((1 << blockShift) - 1) & start) != 0)
            return *this;

        arrayIndex = (start - 1) >> blockShift;

    }

    if (arrayIndex >= 0)
    {
        if (array[arrayIndex] && array[arrayIndex]->Decrement())
        {
            delete array[arrayIndex];
        }
        array[arrayIndex] = 0;
    }

    return *this;
}

template <class Item>
Item cowList<Item>::Pop()
{
    // OK
    if (length < 1)
        throw;

    Item item = UncheckedGet(length - 1);
    RemoveIndex(length - 1);
    return item;
}

template <class Item>
Item& cowList<Item>::Get(int i)
{
    // OK
    CheckIndex(i);
    CopyArray();
    IsolateRange(i, i);

    return UncheckedGet(i);
}

template <class Item>
cowList<Item>& cowList<Item>::Resize(int newSize)
{
    // OK
    CopyArray();
    int newCount;
    if (newSize)
        newCount = newSize + start;
    else
        newCount = 0;

    int blockCount = ((1 << blockShift) + newCount - 1) >> blockShift;

    if (newSize < length)
    {
        for (int i = blockCount; i < blockLimit; ++i)
        {
            if (array[i] && array[i]->Decrement())
            {
                delete array[i];
            }
            array[i] = 0;
        }

        if ((newSize + start) < (blockCount << blockShift))
        {
            int lastBlockIndex = blockCount - 1;
            cowListBlock<Item>* arr = array[lastBlockIndex];
            if (array[lastBlockIndex]->References() > 1)
            {
                array[lastBlockIndex]->Decrement();
                array[lastBlockIndex] = new cowListBlock<Item>(1 << blockShift);
                int blockStart = (lastBlockIndex << blockShift) - start;
                int originStart = 0;
                if (blockStart < 0)
                {
                    originStart = - blockStart;
                    blockStart = 0;
                }
                InitializeBlock(&(arr->Get(originStart)), blockStart, newSize - blockStart);
            }
        }
    }
    
    int newShift = blockShift + 4;
    int lastIndex = 0;
    if (newSize)
        newCount = newSize + start;

    int newBlockLimit = 16 * (((1 << newShift) + newCount - 1) >> newShift);
    if (blockLimit != newBlockLimit)
    {
        int newBlockCount = ((1 << newShift) + newCount - 1) >> newShift << 7;
        array = (cowListBlock<Item> **)realloc(array, newBlockCount);
        if (blockLimit < newBlockLimit)
            memset(array + blockLimit, 0, newBlockCount - sizeof(cowListBlock<Item>*) * blockLimit);
    }

    blockLimit = newBlockLimit;
    if (length > newSize)
    {
        length = newSize;
        if (!newSize)
        {
            start = 0;
            blockShift = 4;
        }
    }
    
    return *this;
}

template <class Item>
cowList<Item>& cowList<Item>::SetFromArray(const Item* C_arr, int C_arrLen)
{
    // OK
    Resize(C_arrLen);
    if (C_arrLen > 0)
    {
        IsolateRange(0, C_arrLen - 1);
        int blockSize = (1 << blockShift);
        int i = 0;
        while (i < C_arrLen)
        {
            if (blockSize > (C_arrLen - i))
                blockSize = C_arrLen - i;

            if (std::is_pod<Item>::value)
            {
                if (blockSize > 0)
                    memcpy(&array[(i >> blockShift)]->Get(0), C_arr + i, blockSize * sizeof(Item));
            }
            else
            {
                for (int j = 0; j < blockSize; ++j)
                    array[(i >> blockShift)]->Get(j) = C_arr[i + j];
            }

            i += blockSize;
        }
    }
    length = C_arrLen;
    return *this;
}

template <class Item>
cowList<Item> cowList<Item>::Slice(int start, int end) const
{
    // OK
    if (start < 0)
        start = 0;
    if (end < start)
        end = start;
    if (end > length)
        end = length;
    if (start > end)
        start = end;
    int count = end - start;

    cowList<Item> result(cowEstimateLength, count);

    if (count > 0)
    {
        result.IsolateRange(0, count - 1);
        for (int i = 0; i < count; ++i)
        {
            result.UncheckedGet(i) = UncheckedConstGet(i + start);
        }
    }

    result.length = count;

    return result;
}

template <class Item>
Item* cowList<Item>::GetCArray(int& len) const
{
    // OK
    Item* result = 0;
    len = length;
    if (length)
    {
        result = new Item[length];
        int index = 0;
        for (int i = 0; i < length; ++i)
        {
            result[i] = ConstGet(i);
        }
    }
    return result;
}

template <class Item>
bool cowList<Item>::IsMember(const Item& key) const
{
    // OK
    return FindMember(key) >= 0;
}

template <class Item>
cowList<Item>& cowList<Item>::RemoveMember(const Item& key)
{
    // OK
    int index = FindMember(key);
    if (index < 0)
        return *this;
    else
        return RemoveIndex(index);
}

template <class Item>
int cowList<Item>::FindMember(const Item& key)  const
{
    // OK
    for (int i = 0; i < length; ++i)
    {
        if (UncheckedConstGet(i) == key)
            return i;
    }
    return -1;
}

template <class Item>
bool cowList<Item>::IsEqual(const cowList<Item>& list) const
{
    if (length != list.length)
        return false;
    for (int i = 0; i < length; ++i)
    {
        if (!(UncheckedConstGet(i) == list.UncheckedConstGet(i)))
            return false;
    }
    return true;
}

// Conditional append
template <class Item>
cowList<Item>& cowList<Item>::AppendUnlessMember(const Item& item)
{
    if (FindMember(item) < 0)
        Append(item);
    return *this;
}

template <class Item>
cowList<Item> cowList<Item>::Difference(const cowList<Item>& list) const
{
    // OK
    cowList<Item> result;
    for (int i = 0; i < list.length; ++i)
    {
        const Item& item = list.UncheckedConstGet(i);
        if (FindMember(item) < 0)
            result.Append(item);
    }
    return result;
}

template <class Item>
cowList<Item>& cowList<Item>::Sort()
{
    // OK
    if (length > 0)
    {
        Item* arr = GetCArray(length);
        qsort(arr, length, sizeof(Item), cowList<Item>::SortCmp);
        CopyArray();
        IsolateRange(0, length - 1);
        int index;
        for (int i = 0; i < length; ++i)
        {
            index = i + start;

            array[index >> blockShift]->Get(index - (index >> blockShift << blockShift)) = arr[i];
        }
        delete[] arr;
    }

    return *this;
}

template <class Item>
void cowList<Item>::CopyArray()
{
    // OK
    if (refCount->References() > 1)
    {
        refCount->Decrement();
        refCount = new cowCounter();

        if (blockLimit)
        {

            cowListBlock<Item>**  newArray = (cowListBlock<Item>**)malloc(sizeof(cowListBlock<Item>*) * blockLimit);
            memcpy(newArray, array, sizeof(cowListBlock<Item>*) * blockLimit);
            array = newArray;

            for (int i = 0; i < blockLimit; ++i)
            {
                if (array[i])
                {
                    array[i]->Increment();
                }
            }
        }
    }
}

template <class Item>
void cowList<Item>::Initialize(int sz)
{
	length = 0;
	blockLimit = 0;
	blockShift = 4;
	start = 0;
    array = 0;

    refCount = new cowCounter();

    if (sz)
    {
        int shift = (sz >> 0x17) - 0x82;
        if (shift > blockShift)
        {
            blockShift = shift;
            blockLimit = ((sz & 0x7FFFFF) + 0x8FFFFF)>> 0x14;
        }
        blockLimit += ((sz >> blockShift) + 1);

        array = (cowListBlock<Item> **)malloc(sizeof(cowListBlock<Item>*) * blockLimit);
        memset(array, 0, sizeof(cowListBlock<Item>*) * blockLimit);
    }
}

template <class Item>
void cowList<Item>::InitializeBlock(const Item* value, int index, int len)
{
    int offset = index + start;

    if (std::is_pod<Item>::value)
    {
        if (len > 0)
            memcpy(&array[offset >> blockShift]->Get(offset - (offset >> blockShift << blockShift)), value, len * sizeof(Item));
    }
    else
    {
        for (int i = 0; i < len; ++i)
            array[((offset + i) >> blockShift)]->Get((offset + i) - ((offset + i) >> blockShift << blockShift)) = value[i];
    }

}

template <class Item>
void cowList<Item>::IsolateRange(int startIndex, int endIndex)
{
    int startBlockIndex = (start + startIndex) >> blockShift;
    int endBlockIndex = (start + endIndex) >> blockShift;

    for (int i = startBlockIndex; i <= endBlockIndex; ++i)
    {
        cowListBlock<Item>* block = array[i];
        if (array[i])
        {
            if (array[i]->References() > 1)
            {
                array[i]->Decrement();
                array[i] = new cowListBlock<Item>(1 << blockShift);
                int sIndex = (i << blockShift) - start;
                int endIndex = sIndex + (1 << blockShift);
                int tsIndex = sIndex;
                if (sIndex < 0)
                    tsIndex = 0;
                if (endIndex > length)
                    endIndex = length;

                if (endIndex > tsIndex)
                {
                    if (std::is_pod<Item>::value)
                        memcpy(&array[(tsIndex + start) >> blockShift]->Get(tsIndex + start - ((tsIndex + start) >> blockShift << blockShift)), &block->ConstGet(tsIndex - sIndex), sizeof(Item) * (endIndex - tsIndex));
                    else
                    {
                        for (int j = tsIndex; j < endIndex; ++j)
                            array[(j + start) >> blockShift]->Get(j + start - ((j + start) >> blockShift << blockShift)) = block->ConstGet(j - sIndex);
                    }

                }

            }
        }
        else
        {
            array[i] = new cowListBlock<Item>(1 << blockShift);
        }
    }
}
template <class Item>
void cowList<Item>::Prefix()
{
    // OK
    if (start)
    {
        CopyArray();
        return;
    }

    int currentBlockCount = ((1 << blockShift) + length - 1) >> blockShift;
    if (currentBlockCount == blockLimit)
        Resize((currentBlockCount << blockShift) + 1);
    else
        CopyArray();

    int newStartBlockIndex = blockLimit - currentBlockCount;
    for (int i = currentBlockCount - 1; i >= 0; --i)
        array[newStartBlockIndex + i] = array[i];

    if (newStartBlockIndex < currentBlockCount)
        currentBlockCount = newStartBlockIndex;

    memset(array, 0, sizeof(cowListBlock<Item> *) * currentBlockCount);

    start = (newStartBlockIndex << blockShift);
}

template <class Item>
void cowList<Item>::RaiseOutOfRange(int) const
{
    // OK
	throw;
}

template <class Item>
inline Item& cowList<Item>::UncheckedGet(int i)
{
    // OK
    int pos = i + start;
    return array[pos >> blockShift]->Get(pos - (pos >> blockShift << blockShift));
}
template <class Item>
inline void cowList<Item>::Put(int index, const Item& item)
{
    // OK
    UncheckedGet(index) = item;
}

template <class Item>
inline void cowList<Item>::Destroy(int index)
{
    // OK
    // nothing todo , need explicit
}


template <class Item>
int cowList<Item>::SortCmp(const void* first, const void* second)
{
    if (*(Item*)first < *(Item*)second)
        return -1;
    else  if (*(Item*)first == *(Item*)second)
        return 0;
    else
        return 1;
}


template <class Item>
cowListIter<Item>::cowListIter(const cowList<Item>& list)
{
    array = list;
    arrayRange = list.length + list.start;
    blockSize = 1 << list.blockShift; // 44
    arrayIndex = list.start;
    itemIndex = list.start - (list.start >> list.blockShift << list.blockShift);
    if (list.length <= 0)
        items = 0;
    else
        items = list.array[list.start >> list.blockShift]->Items();
}

template <class Item>
cowListIter<Item>& cowListIter<Item>::First()
{
    arrayIndex = array.start;
    itemIndex = arrayIndex - (arrayIndex >> array.blockShift << array.blockShift);
    if (arrayIndex < arrayRange)
        items = array.array[arrayIndex >> array.blockShift]->Items();
    else
        items = 0;
    return *this;
}

template <class Item>
cowListIter<Item>& cowListIter<Item>::Next()
{
    ++arrayIndex;
    ++itemIndex;
    if (itemIndex == blockSize)
    {
        itemIndex = 0;
        if (arrayIndex < arrayRange)
        {
            items = array.array[arrayIndex >> array.blockShift]->Items();
        }

    }
    return *this;
}


#endif  // #ifdef cow_List_h
