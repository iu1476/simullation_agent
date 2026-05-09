/*   -*- mode: c++ -*-   */
#ifndef odaEOContainerIntObj_T
#define odaEOContainerIntObj_T

#include <odaEOContainerIntObj.h>

#include <omuPrimNumber.h>
#include <omuPrimList.h>

#include <ddrRoot.h>

template <class Key, class EOContainer>
odaEOContainerIntObj<Key, EOContainer>::odaEOContainerIntObj(const ddrShortcut<EOContainer>& sc)
	:	shortcut(sc)
{
	// do nothing
}

template <class Key, class EOContainer>
odaEOContainerIntObj<Key, EOContainer>::~odaEOContainerIntObj()
{
	// do nothing
}

template <class Key, class EOContainer>
int odaEOContainerIntObj<Key, EOContainer>::Length() const
{
	const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
	return shortcut.ConstGet(ddbCont).Size();
}

template <class Key, class EOContainer>
omuPrimitive* odaEOContainerIntObj<Key, EOContainer>::Subscript(const Key& key) const
{
	const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
	const EOContainer& cont = shortcut.ConstGet(ddbCont);
	if (cont.IsMember(key))
		return GetIntObj(key);
	else
		return 0;
}

template <class Key, class EOContainer>
int odaEOContainerIntObj<Key, EOContainer>::Assign(const Key& key, omuPrimitive* value)
{
	return 0;
}

template <class Key, class EOContainer>
int odaEOContainerIntObj<Key, EOContainer>::Remove(const Key& key)
{
	ddrDdbContainer ddbCont = ddrRoot::Instance().Fetch();
	EOContainer& cont = shortcut.Get(ddbCont);
	if (cont.Remove(key))
	{
		ddrRoot::Instance().Replace(ddbCont);
		return 1;
	}
	else
	{
		return 0;
	}
}

template <class Key, class EOContainer>
omuPrimList* odaEOContainerIntObj<Key, EOContainer>::Values() const
{
	const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
	const EOContainer& cont = shortcut.ConstGet(ddbCont);

	cowListString keys = cont.Keys();

	omuPrimList* result = new omuPrimList(keys.Length(), '(');

	cowListStringIT iter(keys);
	iter.First();
	while (iter.NotDone())
	{
		result->Put(GetIntObj(iter.CurrentItem()));
		iter.Next();
	}
	return result;
}

template <class Key, class EOContainer>
cowList<Key> odaEOContainerIntObj<Key, EOContainer>::Keys() const
{
	const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
	return shortcut.ConstGet(ddbCont).Keys();
}

template <class Key, class EOContainer>
omuPrimList* odaEOContainerIntObj<Key, EOContainer>::Items() const
{
	const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
	const EOContainer& container = shortcut.ConstGet(ddbCont);

	cowList<Key> keys = container.Keys();

	omuPrimList* result = new omuPrimList(keys.Length(), '(');

	cowListIter<Key> iter(keys);
	iter.First();
	while (iter.NotDone())
	{
		omuPrimTuple row(2, '(');
		row.Put(iter.CurrentItem());
		row.Put(GetIntObj(iter.CurrentItem()));
		result->Put(row);
		iter.Next();
	}
	return result;
}

template <class Key, class EOContainer>
bool odaEOContainerIntObj<Key, EOContainer>::HasKey(const Key& key) const
{
	const ddrDdbContainer& ddbCont = ddrRoot::Instance().Fetch();
	return shortcut.ConstGet(ddbCont).IsMember(key);
}

template <class Key, class EOContainer>
omuPrimitive* odaEOContainerIntObj<Key, EOContainer>::ChangeKey(const Key& oldKey, const Key& newKey)
{
	omuPrimitive* result;

	if (oldKey != newKey)
	{
		ddrDdbContainer ddbCont = ddrRoot::Instance().Fetch();
		EOContainer& container = shortcut.Get(ddbCont);
		if (container.IsMember(oldKey))
		{
			if (AdditionalChangeKeyVerification(oldKey, newKey))
			{
				container.Insert(newKey, container.ConstGet(oldKey));
				container.Remove(oldKey);
				ddrRoot::Instance().Replace(ddbCont);
				result = new omuPrimNumber(1);
			}
			else
			{
				result = new omuPrimNumber(0);
			}
		}
		else
		{
			result = new omuPrimNumber(0);
		}
	}
	else
	{
		result = new omuPrimNumber(1);
	}

	return result;
}
template <class Key, class EOContainer>
bool odaEOContainerIntObj<Key, EOContainer>::AdditionalChangeKeyVerification(const Key& oldKey, const Key& newKey) const
{
	return true;
}

template <class Key, class EOContainer>
omuPrimitive* odaEOContainerIntObj<Key, EOContainer>::Summary() const
{
	return omuDictIntObjABC<Key>::Summary();
}

template <class Key, class EOContainer>
omuPrimitive* odaEOContainerIntObj<Key, EOContainer>::Copy() const
{
	return new odaEOContainerIntObj<Key, EOContainer>(*this);
}

#endif
