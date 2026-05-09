#ifndef omiIntMultiMap_T
#define omiIntMultiMap_T

#include <omiIntMultiMap.h>
#include <omiIntTable.T>

template <class T>
omiIntMultiMap<T>::omiIntMultiMap()
	:	multiMapSize(0),
		maxLinkCount(0),
		firstLinkBlock(0),
		currentLinkCount(256),
		currentLink(0)
{
	// do nothing
}

template <class T>
omiIntMultiMap<T>::~omiIntMultiMap()
{
	LinkArray* block = firstLinkBlock;
	while (block)
	{
		LinkArray* arr = block;
		block = arr->nextBlock;
		delete arr;
	}
}

template <class T>
bool omiIntMultiMap<T>::Insert(int key, const T& val)
{
	if (++currentLinkCount <= 256)
	{
		++currentLink;
	}
	else
	{
		LinkArray* block = firstLinkBlock;
		firstLinkBlock = new LinkArray(256);
		firstLinkBlock->nextBlock = block;
		currentLinkCount = 1;
		currentLink = firstLinkBlock->linkBlock;
	}

	currentLink->value = val;
	if (!KeyIntTable::IsMember(key))
	{
		currentLink->next = 0;
		KeyIntTable::Insert(key, currentLink);
	}
	else
	{
		LinkPtr ptr = ConstGetFirst(key);
		currentLink->next = ptr;
		KeyIntTable::Get(key) = currentLink;
	}

	++multiMapSize;
	++maxLinkCount;

	return true;
}

template <class T>
bool omiIntMultiMap<T>::IsMember(int key, const T& val) const
{
	if (!IsMember(key))
		return false;

	LinkPtr ptr = ConstGetFirst(key);

	while (ptr)
	{
		if (ptr->value == val)
			return true;

		ptr = ptr->next;
	}
	return false;
}

template <class T>
bool omiIntMultiMap<T>::Remove(int key)
{
	bool result = false;

	LinkPtr ptr = ConstGetFirst(key);

	if (ptr)
	{
		do
		{
			--multiMapSize;
			ptr = ptr->next;

		} while (ptr);

		KeyIntTable::Remove(key);

		if (multiMapSize)
		{
			if (maxLinkCount > 256 && maxLinkCount / multiMapSize > 2)
				SortValues(DefaultCompare);
		}
		else
		{
			Clear();
		}
		result = true;

	}

	return result;
}

template <class T>
bool omiIntMultiMap<T>::Remove(int key, const T& val)
{
	LinkPtr ptr = ConstGetFirst(key);

	if (!ptr)
		return false;

	int size = multiMapSize;

	do
	{
		if (ptr->value == val)
			break;

		--multiMapSize;
		ptr = ptr->next;

	} while (ptr);

	if (ptr)
	{
		for (LinkPtr i = ptr->next; i; i = i->next)
		{
			if (i->value == val)
			{
				--multiMapSize;
				ptr->next = i->next;
			}
			ptr = i;
		}
	}
	else if (size == multiMapSize)
	{
		return false;
	}

	KeyIntTable::Remove(key);

	if (multiMapSize)
	{
		if (maxLinkCount > 256 && maxLinkCount / multiMapSize > 2)
			SortValues(DefaultCompare);
	}
	else
	{
		Clear();
	}

	return true;
}

template <class T>
void omiIntMultiMap<T>::Clear()
{
	LinkArray* block = firstLinkBlock;
	while (block)
	{
		LinkArray* arr = block;
		block = arr->nextBlock;
		delete arr;
	}
	KeyIntTable::Clear();

	multiMapSize = 0; 
	maxLinkCount = 0;
	firstLinkBlock = 0;
	currentLinkCount = 256;
	currentLink = 0;
}

template <class T>
void omiIntMultiMap<T>::SortValues(int (*compar)(const T& val1, const T& val2))
{
	// todo
}

template <class T>
void omiIntMultiMap<T>::CompressValues()
{
	// todo
}

template <class T>
omiIntMultiMap<T>* omiIntMultiMap<T>::Copy() const
{
	return new omiIntMultiMap<T>(*this);
}

template <class T>
int omiIntMultiMap<T>::DefaultCompare(const T&, const T&)
{
	return 0;
}

template <class T>
omiIntMultiMap<T>::omiIntMultiMap(const omiIntMultiMap<T>& copy)
	:	multiMapSize(0),
		maxLinkCount(0),
		firstLinkBlock(0),
		currentLinkCount(256),
		currentLink(0)
{
	omiIntMultiMapIterator<T> iter(copy);
	iter.First();
	while (!iter.IsDone())
	{
		Insert(iter.CurrentKey(), iter.CurrentValue());
		iter.Next();
	}
}

template <class T>
omiIntMultiMapIterator<T>::omiIntMultiMapIterator(const omiIntMultiMap<T>& table)
	:	keyIter(table),
		currentLink(0),
		multiMap(table)
{
	// do nothing
}

template <class T>
omiIntMultiMapIterator<T>::~omiIntMultiMapIterator()
{
	// do nothing
}

template <class T>
void omiIntMultiMapIterator<T>::First()
{
	keyIter.First();

	if (!keyIter.IsDone())
	{
		int key = keyIter.CurrentKey();
		currentLink = multiMap.ConstGetFirst(key);
	}
}


#endif
