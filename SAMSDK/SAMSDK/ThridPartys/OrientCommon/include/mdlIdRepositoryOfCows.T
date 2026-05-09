/* -*- mode: c++ -*- */
#ifndef mdlIdRepositoryOfCows_T
#define mdlIdRepositoryOfCows_T

#include <mdlIdRepositoryOfCows.h>
#include <mdlTypeTable.h>

#include <cowList.T>
#include <clsxcBtree.T>
#include <cowBtreeUtils.T>

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsTypeAdapter.T>
#include <omuChangeHistory.h>
#include <nexAssertException.h>
#include <nexTextException.h>
#include <nexExceptionHandling.h>

template <class Key, class Value>
mdlIdRepositoryOfCows<Key, Value>::~mdlIdRepositoryOfCows()
{

}

template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::Remove(const Key& key)
{
	if (!nameToID.IsMember(key))
		return false;

	IDToObj.Remove(nameToID.ConstGet(key));
	return nameToID.Remove(key);
}
template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::Insert(const Key& key, const Value& value)
{

	bool existed = nameToID.IsMember(key);

	if (existed)
	{
		IDToObj.Remove(nameToID.ConstGet(key));
		nameToID.Remove(key);
	}

	++lastID;

	nameToID.InsertUnlessMember(key, lastID);
	IDToObj.InsertUnlessMember(lastID, value);

	if (existed)
	{
		omuPrimTuple item(2, '(');
		item.Put("Remove");
		item.Put(key);
		omuChangeHistory::Instance().addChange(item);
	}

	omuPrimTuple changeData(4, '(');
	changeData.Put("Insert");
	changeData.Put(key);
	changeData.Put(-99);
	omuChangeHistory::Instance().addChange(changeData);

	return true;

}
template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::Insert(const Key& key, Value* value)
{
	bool existed = nameToID.IsMember(key);
	if (existed)
	{
		IDToObj.Remove(nameToID.ConstGet(key));
		nameToID.Remove(key);
	}

	++lastID;

	nameToID.InsertUnlessMember(key, lastID);
	IDToObj.InsertUnlessMember(lastID, value);


		if (existed)
		{
			omuPrimTuple item(2, '(');
			item.Put("Remove");
			item.Put(key);
			omuChangeHistory::Instance().addChange(item);
		}

		omuPrimTuple changeData(4, '(');
		changeData.Put("Insert");
		changeData.Put(key);
		changeData.Put(-99);
		omuChangeHistory::Instance().addChange(changeData);



	return true;


}

template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::IsMember(const Key& key) const
{
	return nameToID.IsMember(key);
}

template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::IsMember(uint id) const
{
	return IDToObj.IsMember(id);
}

template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::IsEmpty() const
{
	return nameToID.IsEmpty();
}

template <class Key, class Value>
void mdlIdRepositoryOfCows<Key, Value>::Clear()
{
	IDToObj.Clear();
	nameToID.Clear();
}

template <class Key, class Value>
int mdlIdRepositoryOfCows<Key, Value>::Size() const
{
	return nameToID.Size();
}

template <class Key, class Value>
Value& mdlIdRepositoryOfCows<Key, Value>::Get(const Key& key)
{
	if (!nameToID.IsMember(key))
		SAM_THROW(nexTextException("Error: key does not exist in IsMember function."));

	uint id = nameToID.ConstGet(key);

	if (!IDToObj.IsMember(id))
		SAM_THROW(nexTextException("Error: id does not exist in IsMember function."));

	return IDToObj.Get(id).Get();
}

template <class Key, class Value>
const Value& mdlIdRepositoryOfCows<Key, Value>::ConstGet(const Key& key) const
{
	if (!nameToID.IsMember(key))
		SAM_THROW(nexTextException("Error: key does not exist in IsMember function."));

	uint id = nameToID.ConstGet(key);

	if (!IDToObj.IsMember(id))
		SAM_THROW(nexTextException("Error: id does not exist in IsMember function."));

	return IDToObj.ConstGet(id).ConstGet();
}


template <class Key, class Value>
Value& mdlIdRepositoryOfCows<Key, Value>::Get(uint id)
{
	if (!IDToObj.IsMember(id))
		SAM_THROW(nexTextException("Error: id does not exist in IsMember function."));

	return IDToObj.Get(id).Get();
}

template <class Key, class Value>
const Value& mdlIdRepositoryOfCows<Key, Value>::ConstGet(uint id) const
{
	if (!IDToObj.IsMember(id))
		SAM_THROW(nexTextException("Error: id does not exist in IsMember function."));

	return IDToObj.ConstGet(id).ConstGet();
}

template <class Key, class Value>
bool mdlIdRepositoryOfCows<Key, Value>::Rename(const Key& oldKey, const Key& newKey)
{
	// todo
	return true;
}

template <class Key, class Value>
uint mdlIdRepositoryOfCows<Key, Value>::GetID(const Key& key) const
{
	return nameToID.ConstGet(key);
}

template <class Key, class Value>
Key mdlIdRepositoryOfCows<Key, Value>::GetKey(uint id) const
{
	cowList<Key> keys = mdlIdRepositoryOfCows<Key, Value>::Keys();
	cowList<uint> ids = mdlIdRepositoryOfCows<Key, Value>::IDs();
	int pos = ids.FindMember(id);
	return keys.ConstGet(pos);
}

template <class Key, class Value>
cowList<cowArrayCOW<Value, cowVirtual<Value> > > mdlIdRepositoryOfCows<Key, Value>::Values() const
{
	return cowBtreeUtils<uint, cowArrayCOW<Value, cowVirtual<Value> >>::cowValues(IDToObj);
}

template <class Key, class Value>
mdlExtension* mdlIdRepositoryOfCows<Key, Value>::Copy() const
{
	return new mdlIdRepositoryOfCows<Key, Value>(*this);
}

template <class Key, class Value>
typTypeTag mdlIdRepositoryOfCows<Key, Value>::DynTypeId() const
{
	return mdlIdRepositoryOfCows<Key, Value>::TypeId();
}

template <class Key, class Value>
mdlIdRepositoryOfCows<Key, Value>::mdlIdRepositoryOfCows(const clsReadVisitor& rv)
	:	mdlRepository(CLS_READ_BASE(rv)),
		nameToID(CLS_READ_OBJ(rv, nameToID)),
		IDToObj(CLS_READ_OBJ(rv, IDToObj)),
		lastID(CLS_READ_PRIM(rv, uint, lastID)),
		m_ClsUid(rv.GetUid())
{

}
template <class Key, class Value>
void mdlIdRepositoryOfCows<Key, Value>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, mdlRepository);
	CLS_WRITE_OBJ(wv, nameToID, nameToID);
	CLS_WRITE_OBJ(wv, IDToObj, IDToObj);
	CLS_WRITE_PRIM(wv, lastID);
}

template <class Key, class Value>
void mdlIdRepositoryOfCows<Key, Value>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter<mdlIdRepositoryOfCows<Key, Value> >(mdlIdRepositoryOfCows<Key, Value>::DBClassName(), 800, mdlRepository::TypeId());
	reg.AddClassMD(md)
		.CLS_ATTR_xpBtreeString2Uint(nameToID)
		.CLS_ATTR_xcBtreeInt2Obj(IDToObj)
		.CLS_ATTR_UINT(lastID);
}

template <class Key, class Value>
void mdlIdRepositoryOfCows<Key, Value>::NewUid()
{
	mdlRepository::NewUid();
	m_ClsUid.NewUid();
}

template <class Key, class Value>
mdlIdRepositoryOfCowsIT<Key, Value>::mdlIdRepositoryOfCowsIT(const mdlIdRepositoryOfCows<Key, Value>& map)
	: m(map), iter(map.Keys())
{

}
#endif  // #ifdef mdl_IdRepositoryOfCows_h
