#include <kutEOContainerIntObj.h>

#include <basBasis.h>
#include <basMdb.h>
#include <basNewModel.h>

#include <basShortcut.T>

#include <omuPrimList.h>
#include <omuPrimTuple.h>
#include <omuPrimNumber.h>

#include <smgSceneManagerRole.h>

template <class Key, class EOContainer>
kutEOContainerIntObj<Key, EOContainer>::kutEOContainerIntObj(const basShortcut<EOContainer>& sc)
	: omuDictIntObjABC<Key>(), shortcut(sc)
{
    omuInterfaceObj::DescribeType("kutEOContainerIntObj", 0, 0);
}

template <class Key, class EOContainer>
kutEOContainerIntObj<Key, EOContainer>::~kutEOContainerIntObj()
{

}

template <class Key, class EOContainer>
int kutEOContainerIntObj<Key, EOContainer>::Length() const
{
	const basMdb& mdb = basBasis::Instance()->Fetch();
	return shortcut.ConstGet(mdb).Size();
}

template <class Key, class EOContainer>
omuPrimitive* kutEOContainerIntObj<Key, EOContainer>::Subscript(const Key& key) const
{
	return GetIntObj(key);
}

template <class Key, class EOContainer>
int kutEOContainerIntObj<Key, EOContainer>::Assign(const Key& key, omuPrimitive* value)
{
	return 0;
}

template <class Key, class EOContainer>
int kutEOContainerIntObj<Key, EOContainer>::Remove(const Key& key)
{
	basMdb mdb(basBasis::Instance()->Fetch());
	const EOContainer& constCont = shortcut.ConstGet(mdb);
	if (constCont.IsMember(key))
	{
		EOContainer& cont = shortcut.Get(mdb);
		if (cont.Remove(key))
		{
			basBasis::Instance()->Replace(mdb);

			smgSceneManagerRole::TheSceneManagerRole().UpdateDisplay(smg_Part, false, true);

			return 1;
		}
	}
	return 0;
}

template <class Key, class EOContainer>
omuPrimList* kutEOContainerIntObj<Key, EOContainer>::Values() const
{
	// todo
	return 0;
}

template <class Key, class EOContainer>
cowList<Key> kutEOContainerIntObj<Key, EOContainer>::Keys() const
{
	const basMdb& mdb = basBasis::Instance()->Fetch();
	return shortcut.ConstGet(mdb).Keys();
}
template <class Key, class EOContainer>
omuPrimList* kutEOContainerIntObj<Key, EOContainer>::Items() const
{
	const basMdb& mdb = basBasis::Instance()->Fetch();
	const EOContainer& container = shortcut.ConstGet(mdb);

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
bool kutEOContainerIntObj<Key, EOContainer>::HasKey(const Key& key) const
{
	const basMdb& mdb = basBasis::Instance()->Fetch();
	return shortcut.ConstGet(mdb).IsMember(key);
}

template <class Key, class EOContainer>
omuPrimitive* kutEOContainerIntObj<Key, EOContainer>::ChangeKey(const Key& oldKey, const Key& newKey)
{
	omuPrimitive* result;

	if (oldKey != newKey)
	{
		basMdb mdb(basBasis::Instance()->Fetch());
		EOContainer& container = shortcut.Get(mdb);
		if (container.IsMember(oldKey))
		{
			if (AdditionalChangeKeyVerification(oldKey, newKey))
			{
				container.Insert(newKey, container.ConstGet(oldKey));
				container.Remove(oldKey);
				basBasis::Instance()->Replace(mdb);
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
bool kutEOContainerIntObj<Key, EOContainer>::AdditionalChangeKeyVerification(const Key&, const Key&) const
{
	return true;
}

template <class Key, class EOContainer>
bool kutEOContainerIntObj<Key, EOContainer>::ProcessDeltaQuery() const
{
	return true;
}

template <class Key, class EOContainer>
omuPrimitive* kutEOContainerIntObj<Key, EOContainer>::SummaryRow(const Key& key, int& pos) const
{
	return omuDictIntObjABC<Key>::SummaryRow(key, pos);
}

template <class Key, class EOContainer>
omuPrimitive* kutEOContainerIntObj<Key, EOContainer>::Summary() const
{
	return omuDictIntObjABC<Key>::Summary();
}

template <class Key, class EOContainer>
omuPrimitive* kutEOContainerIntObj<Key, EOContainer>::Copy() const
{
	return new kutEOContainerIntObj<Key, EOContainer>(*this);
}