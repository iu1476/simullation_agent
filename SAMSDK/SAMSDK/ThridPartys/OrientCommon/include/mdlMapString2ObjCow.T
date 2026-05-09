#ifndef mdlMapString2ObjCow_T
#define mdlMapString2ObjCow_T
#include <mdlMapString2ObjCow.h>
#include <omiGetTimeOfDay.h>

#include <cowList.T>
#include <cowBtreeUtils.T>

#include <clsxcBtree.T>

#include <omuPrimTuple.h>
#include <omuChangeHistory.h>

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsTypeAdapter.T>

template <class ITEM>
mdlMapString2ObjCow<ITEM>::mdlMapString2ObjCow()
	: mdlRepository()
{
	_timestamp = omiGetTimeCounter();
	recalcKeys = false;
}

template <class ITEM>
mdlMapString2ObjCow<ITEM>::mdlMapString2ObjCow(const QString& _path)
{
	recalcKeys = false;
	_timestamp = omiGetTimeCounter();
	clientPath = _path;
}

template <class ITEM>
mdlMapString2ObjCow<ITEM>::~mdlMapString2ObjCow()
{

}

template <class ITEM>
bool mdlMapString2ObjCow<ITEM>::Remove(const QString& key)
{
	recalcKeys = true;

	if (!map.Remove(key))
		return false;

	omuPrimTuple changeData(2, '(');
	changeData.Put("Remove");
	changeData.Put(key);

	if (clientPath.isEmpty())
		omuChangeHistory::Instance().addChange(changeData);
	else
		omuChangeHistory::Instance().addChange(clientPath, changeData);

	UpdateTimeStamp(key);

	return true;
}

template <class ITEM>
bool mdlMapString2ObjCow<ITEM>::Insert(const QString& key, const ITEM& item)
{
	recalcKeys = true;

	bool existed = map.IsMember(key);
	if (existed)
		map.Remove(key);

	bool result = map.InsertUnlessMember(key, item);

	if (result)
	{
		if (existed)
		{
			omuPrimTuple item(2, '(');
			item.Put("Remove");
			item.Put(key);
			if (clientPath.isEmpty())
				omuChangeHistory::Instance().addChange(item);
			else
				omuChangeHistory::Instance().addChange(clientPath, item);
		}

		omuPrimTuple changeData(4, '(');
		changeData.Put("Insert");
		changeData.Put(key);
		changeData.Put(-99);
		if (clientPath.isEmpty())
			omuChangeHistory::Instance().addChange(changeData);
		else
			omuChangeHistory::Instance().addChange(clientPath, changeData);
		UpdateTimeStamp(key);
	}

	return result;
}

template <class ITEM>
bool mdlMapString2ObjCow<ITEM>::Insert(const QString& key, ITEM* item)
{
	recalcKeys = true;

	bool existed = map.IsMember(key);

	if (existed)
		map.Remove(key);

	bool result = map.InsertUnlessMember(key, item);

	if (result)
	{
		if (existed)
		{
			omuPrimTuple item(2, '(');
			item.Put("Remove");
			item.Put(key);
			if (clientPath.isEmpty())
				omuChangeHistory::Instance().addChange(item);
			else
				omuChangeHistory::Instance().addChange(clientPath, item);
		}

		omuPrimTuple changeData(4, '(');
		changeData.Put("Insert");
		changeData.Put(key);
		changeData.Put(-99);
		if (clientPath.isEmpty())
			omuChangeHistory::Instance().addChange(changeData);
		else
			omuChangeHistory::Instance().addChange(clientPath, changeData);
		UpdateTimeStamp(key);
	}

	return result;
}

template <class ITEM>
bool mdlMapString2ObjCow<ITEM>::IsMember(const QString& key) const
{
	return map.IsMember(key);
}

template <class ITEM>
bool mdlMapString2ObjCow<ITEM>::IsEmpty() const
{
	return map.IsEmpty();
}

template <class ITEM>
void mdlMapString2ObjCow<ITEM>::Clear()
{
	_timestamp = omiGetTimeCounter();
	recalcKeys = false;
	map.Clear();
	deltaTree.Clear();
	keys.Clear();
}

template <class ITEM>
int mdlMapString2ObjCow<ITEM>::Size() const
{
	return map.Size();
}

template <class ITEM>
clsxcBtree<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> >, ITEM >& mdlMapString2ObjCow<ITEM>::GetMap()
{
	return map;
}

template <class ITEM>
const clsxcBtree<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> >, ITEM >& mdlMapString2ObjCow<ITEM>::ConstGetMap() const
{
	return map;
}

template <class ITEM>
ITEM& mdlMapString2ObjCow<ITEM>::Get(const QString& key)
{
	_timestamp = omiGetTimeCounter();
	if (!key.isEmpty())
	{
		if (!deltaTree.IsMember(key))
		{
			deltaTree.InsertUnlessMember(key, 1);
		}
	}
	return map.Get(key).Get();
}

template <class ITEM>
const ITEM& mdlMapString2ObjCow<ITEM>::ConstGet(const QString& key) const
{
	return map.ConstGet(key).ConstGet();
}

template <class ITEM>
cowList<QString> mdlMapString2ObjCow<ITEM>::Keys() const
{
	if (recalcKeys)
	{
		keys = cowBtreeUtils< QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >::cowKeys(map);
		recalcKeys = false;
	}
	return keys;
}

template <class ITEM>
mdlExtension* mdlMapString2ObjCow<ITEM>::Copy() const
{
	return new mdlMapString2ObjCow<ITEM>(*this);
}

template <class ITEM>
void mdlMapString2ObjCow<ITEM>::UpdateTimeStamp(const QString& aa)
{
	_timestamp = omiGetTimeCounter();

	if (!aa.isEmpty())
		deltaTree.InsertUnlessMember(aa, 1);
}

template <class ITEM>
cowListString mdlMapString2ObjCow<ITEM>::DeltaList()
{
	cowListString result;
	cowBtreeStringUintIT iter(deltaTree);
	iter.First();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentKey());
		iter.Next();
	}
	return result;
}

template <class ITEM>
typTypeTag mdlMapString2ObjCow<ITEM>::DynTypeId() const
{
	return mdlMapString2ObjCow<ITEM>::TypeId();
}

template <class ITEM>
bool mdlMapString2ObjCow<ITEM>::Insert(const QString& key, const cowArrayCOW<ITEM, cowVirtual<ITEM> >& valCow)
{
	recalcKeys = true;

	bool existed = map.IsMember(key);

	if (existed)
		map.Remove(key);

	bool result = map.InsertUnlessMember(key, valCow);

	if (result)
	{
		if (existed)
		{
			omuPrimTuple item(2, '(');
			item.Put("Remove");
			item.Put(key);
			if (clientPath.isEmpty())
				omuChangeHistory::Instance().addChange(item);
			else
				omuChangeHistory::Instance().addChange(clientPath, item);
		}

		omuPrimTuple changeData(4, '(');
		changeData.Put("Insert");
		changeData.Put(key);
		changeData.Put(-99);
		if (clientPath.isEmpty())
			omuChangeHistory::Instance().addChange(changeData);
		else
			omuChangeHistory::Instance().addChange(clientPath, changeData);
		UpdateTimeStamp(key);
	}

	return result;
}

template <class ITEM>
mdlMapString2ObjCow<ITEM>::mdlMapString2ObjCow(const clsReadVisitor& rv, bool wrapped)
	:	mdlRepository(),
		map(rv),
		recalcKeys(true)
{

}

template <class ITEM>
void mdlMapString2ObjCow<ITEM>::DBWrite(const clsWriteVisitor& wv, bool wrapped) const
{
	map.DBWrite(wv);
}

template <class ITEM>
void mdlMapString2ObjCow<ITEM>::NewUid()
{
	mdlRepository::NewUid();
	m_ClsUid.NewUid();
}

template <class ITEM>
void mdlMapString2ObjCow<ITEM>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter<mdlMapString2ObjCow<ITEM> >(mdlMapString2ObjCow<ITEM>::DBClassName(), 800, mdlRepository::TypeId());
	reg.AddClassMD(md)
		.CLS_ATTR_xcBtree(map);
}

template <class ITEM>
mdlMapString2ObjCow<ITEM>::mdlMapString2ObjCow(const clsReadVisitor& rv)
	:	mdlRepository(CLS_READ_BASE(rv)),
		map(CLS_READ_OBJ(rv, map)),
		recalcKeys(true),
		m_ClsUid(rv.GetUid())
{

}

template <class ITEM>
void mdlMapString2ObjCow<ITEM>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_BASE(wv, mdlRepository);
	CLS_WRITE_OBJ(wv, map, map);
}

#endif