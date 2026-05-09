/* -*- mode: c++ -*- */
#ifndef mdlRepositoryTemplates_T
#define mdlRepositoryTemplates_T

#include <mdlRepositoryTemplates.h>
#include <mdlTypeTable.h>
#include <omiGetTimeOfDay.h>

#include <cowArrayCOW.T>
#include <clsxcBtree.T>
#include <clsxoBtree.T>
#include <cowBtreeUtils.T>
#include <cowList.T>
#include <clsTypeAdapter.T>

#include <omuChangeHistory.h>

#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>
#include <clsMetadataRegistrar.h>

#include <nexAssertException.h>
#include <nexTextException.h>

template <class Key, class Value>
mdlMapOfCowsRepository<Key, Value>::mdlMapOfCowsRepository()
{
	// do nothing
}

template <class Key, class Value>
mdlMapOfCowsRepository<Key, Value>::~mdlMapOfCowsRepository()
{
	Clear();
}

template <class Key, class Value>
bool mdlMapOfCowsRepository<Key, Value>::Remove(const Key& key)
{
	recalcKeys = true;
	return map.Remove(key);
}

template <class Key, class Value>
bool mdlMapOfCowsRepository<Key, Value>::Insert(const Key& key, const Value& value)
{

	bool existed = map.IsMember(key);

	if (existed)
		return false;
	recalcKeys = true;

	bool result = map.InsertUnlessMember(key, value);

	
	if (result)
	{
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

	}
	
	return result;
}

template <class Key, class Value>
bool mdlMapOfCowsRepository<Key, Value>::Insert(const Key& key, Value* valPtr)
{

	bool existed = map.IsMember(key);

	if (existed)
		map.Remove(key);

	recalcKeys = true;

	bool result = map.InsertUnlessMember(key, valPtr);

	
	if (result)
	{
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

	}
	
	return result;

}


template <class Key, class Value>
bool mdlMapOfCowsRepository<Key, Value>::IsMember(const Key& key) const
{
	return map.IsMember(key);
}

template <class Key, class Value>
bool mdlMapOfCowsRepository<Key, Value>::IsEmpty() const
{
	return map.IsEmpty();
}

template <class Key, class Value>
void mdlMapOfCowsRepository<Key, Value>::Clear()
{
	map.Clear();
	keys.Clear();
	recalcKeys = false;

}

template <class Key, class Value>
int mdlMapOfCowsRepository<Key, Value>::Size() const
{
	return map.Size();
}

template <class Key, class Value>
cowBtree<Key, cowArrayCOW<Value, cowVirtual<Value> > >& mdlMapOfCowsRepository<Key, Value>::GetMap()
{
	return map;
}

template <class Key, class Value>
const cowBtree<Key, cowArrayCOW<Value, cowVirtual<Value> > >& mdlMapOfCowsRepository<Key, Value>::ConstGetMap() const
{
	return map;
}

template <class Key, class Value>
Value& mdlMapOfCowsRepository<Key, Value>::Get(const Key& key)
{
	return map.Get(key).Get();
}

template <class Key, class Value>
const Value& mdlMapOfCowsRepository<Key, Value>::ConstGet(const Key& key) const
{
	return map.ConstGet(key).ConstGet();
}


template <class Key, class Value>
const cowList<Key>& mdlMapOfCowsRepository<Key, Value>::Keys() const
{
	if (recalcKeys)
	{
		keys = cowBtreeUtils<Key, cowArrayCOW<Value, cowVirtual<Value> > >::cowKeys(map);
		recalcKeys = false;
	}

	return keys;
}

template <class Key, class Value>
mdlExtension* mdlMapOfCowsRepository<Key, Value>::Copy() const
{
	return new mdlMapOfCowsRepository<Key, Value>(*this);
}

template <class Key, class Value>
void mdlMapOfCowsRepository<Key, Value>::UpdateTimeStamp()
{
	_timestamp = omiGetTimeStamp();
}

template <class Key, class Value>
mdlMapOfCowsRepositoryIT<Key, Value>::mdlMapOfCowsRepositoryIT(const mdlMapOfCowsRepository<Key, Value>& map)
	:	m(map), 
		iter(map.Keys())
{
	// do nothing
}

template <class Key, class Value>
typTypeTag mdlMapOfCowsRepository<Key, Value>::DynTypeId() const
{
	return mdlMapOfCowsRepository<Key, Value>::TypeId();
}

template <class Key, class Value>
mdlIDRepository<Key, Value>::~mdlIDRepository()
{
	Clear();
}

template <class Key, class Value>
mdlMapOfCowsRepository<Key, Value>::mdlMapOfCowsRepository(const clsReadVisitor& rv)
	:	mdlRepository(CLS_READ_BASE(rv)),
		map(CLS_READ_OBJ(rv, map)),
		_timestamp(0.0),
		recalcKeys(true),
		m_ClsUid(rv.GetUid())
{

}

template <class Key, class Value>
void mdlMapOfCowsRepository<Key, Value>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, mdlRepository);
	CLS_WRITE_OBJ(wv, map, map);
}

template <class Key, class Value>
void mdlMapOfCowsRepository<Key, Value>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter< mdlMapOfCowsRepository<Key, Value> >(mdlMapOfCowsRepository<Key, Value>::DBClassName(), 800, mdlRepository::TypeId());
	reg.AddClassMD(md)
		.CLS_ATTR_xcBtree(map);
}

template <class Key, class Value>
void mdlMapOfCowsRepository<Key, Value>::NewUid()
{
	mdlRepository::NewUid();
	m_ClsUid.NewUid();
}

//
// Interface
//

template <class Key, class Value>
bool mdlIDRepository<Key, Value>::Remove(const Key& key)
{
	recalcKeys = true;
	recalcIds = true;

	omuPrimTuple changeData(2, '(');
	changeData.Put("Remove");
	changeData.Put(key);
	omuChangeHistory::Instance().addChange(changeData);

	IDToObj.Remove(nameToID.ConstGet(key));
	return nameToID.Remove(key);
}
template <class Key, class Value>
bool mdlIDRepository<Key, Value>::Insert(const Key& key, const Value& value)
{
	recalcKeys = true;
	recalcIds = true;

	if (nameToID.IsMember(key))
	{
		IDToObj.Remove(nameToID.ConstGet(key));
		nameToID.Remove(key);
		omuPrimTuple changeData(2, '(');
		changeData.Put("Remove");
		changeData.Put(key);
		omuChangeHistory::Instance().addChange(changeData);
	}

	++lastID;
	nameToID.InsertUnlessMember(key, lastID);
	bool result = IDToObj.InsertUnlessMember(lastID, value);
	if (result)
	{
		omuPrimTuple changeData(4, '(');
		changeData.Put("Insert");
		changeData.Put(key);
		changeData.Put(-99);
		omuChangeHistory::Instance().addChange(changeData);
	}
	return result;
}

template <class Key, class Value>
bool mdlIDRepository<Key, Value>::IsMember(const Key& key) const
{
	return nameToID.IsMember(key);
}

template <class Key, class Value>
bool mdlIDRepository<Key, Value>::IsMember(uint id) const
{
	return IDToObj.IsMember(id);
}

template <class Key, class Value>
bool mdlIDRepository<Key, Value>::IsEmpty() const
{
	return nameToID.IsEmpty();
}
template <class Key, class Value>
void mdlIDRepository<Key, Value>::Clear()
{
	lastID = 0;
	IDToObj.Clear();
	nameToID.Clear();
	keys.Clear();
	ids.Clear();
	recalcKeys = false;
	recalcIds = false;
}

template <class Key, class Value>
int mdlIDRepository<Key, Value>::Size() const
{
	return nameToID.Size();
}

template <class Key, class Value>
Value& mdlIDRepository<Key, Value>::Get(const Key& key)
{
	if (!nameToID.IsMember(key))
		SAM_THROW(nexTextException("Error: key not found in IsMember function"));

	return IDToObj.Get(nameToID.ConstGet(key));
}

template <class Key, class Value>
const Value& mdlIDRepository<Key, Value>::ConstGet(const Key& key) const
{
	if (!nameToID.IsMember(key))
	    SAM_THROW(nexTextException("Error: key not found in IsMember function"));

	return IDToObj.ConstGet(nameToID.ConstGet(key));
}

template <class Key, class Value>
Value& mdlIDRepository<Key, Value>::Get(uint id)
{
	if (!IDToObj.IsMember(id))
		SAM_THROW(nexTextException("Error: id not found in IsMember function"));

	return IDToObj.Get(id);
}

template <class Key, class Value>
const Value& mdlIDRepository<Key, Value>::ConstGet(uint id) const
{
	if (!IDToObj.IsMember(id))
		SAM_THROW(nexTextException("Error: id not found in IsMember function"));

	return IDToObj.ConstGet(id);
}

template <class Key, class Value>
bool mdlIDRepository<Key, Value>::Rename(const Key& oldKey, const Key& newKey)
{
	recalcKeys = true;
	recalcIds = false;

	if (nameToID.IsMember(newKey))
		Remove(newKey);

	uint id = nameToID.ConstGet(oldKey);
	nameToID.InsertUnlessMember(newKey, id);

	if (!nameToID.Remove(oldKey))
		return false;

	omuPrimTuple changeData(5, '(');
	changeData.Put("Rename");
	changeData.Put(oldKey);
	changeData.Put(newKey);
	changeData.Put(-99);

	omuChangeHistory::Instance().addChange(changeData);
	return true;
}

template <class Key, class Value>
uint mdlIDRepository<Key, Value>::GetID(const Key& key) const
{
	if (!nameToID.IsMember(key))
		SAM_THROW(nexTextException("Error: key not found in IsMember function"));
	return nameToID.ConstGet(key);
}

template <class Key, class Value>
const Key& mdlIDRepository<Key, Value>::GetKey(uint id) const
{
	// todo
	Keys();
	IDs();
	int pos = ids.FindMember(id);
	return keys.ConstGet(pos);
}


template <class Key, class Value>
const cowList<Key>& mdlIDRepository<Key, Value>::Keys() const
{
	if (recalcKeys)
	{
		keys = cowBtreeUtils<QString, uint>::cowKeys(nameToID.ConstMap());
		keys.Sort();
		recalcKeys = false;
	}
	return keys;
}

template <class Key, class Value>
const cowList<uint>& mdlIDRepository<Key, Value>::IDs() const
{
	if (recalcIds)
	{
		ids = cowBtreeUtils<QString, uint>::cowValues(nameToID.ConstMap());
		recalcIds = false;
	}
	return ids;
}

template <class Key, class Value>
mdlExtension* mdlIDRepository<Key, Value>::Copy() const
{
	return new mdlIDRepository<Key, Value>(*this);
}

template <class Key, class Value>
typTypeTag mdlIDRepository<Key, Value>::DynTypeId() const
{
	return TypeId();
}

template <class Key, class Value>
mdlIDRepository<Key, Value>::mdlIDRepository(const clsReadVisitor& rv)
	:	mdlRepository(CLS_READ_BASE(rv)),
		nameToID(CLS_READ_OBJ(rv, nameToID)),
		IDToObj(CLS_READ_OBJ(rv, IDToObj)),
		lastID(CLS_READ_PRIM(rv, uint, lastID)),
		m_ClsUid(rv.GetUid()),
		recalcKeys(true), recalcIds(true)
{

}
template <class Key, class Value>
void mdlIDRepository<Key, Value>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, mdlRepository);
	CLS_WRITE_OBJ(wv, nameToID, nameToID);
	CLS_WRITE_OBJ(wv, IDToObj, IDToObj);
	CLS_WRITE_PRIM(wv, lastID);
}

template <class Key, class Value>
void mdlIDRepository<Key, Value>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter< mdlIDRepository<Key, Value> >(mdlIDRepository<Key, Value>::DBClassName(), 800, mdlRepository::TypeId());
	reg.AddClassMD(md)
		.CLS_ATTR_xpBtreeString2Uint(nameToID)
		.CLS_ATTR_xoBtreeInt2Obj(IDToObj)
		.CLS_ATTR_UINT(lastID);
}

template <class Key, class Value>
void mdlIDRepository<Key, Value>::NewUid()
{
	mdlIDRepository::NewUid();
	m_ClsUid = clsUid::AllocateUid();
}
#endif  // mdlRepositoryTemplates_T
