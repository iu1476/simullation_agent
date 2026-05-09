#ifndef mdlMapString2Obj_T
#define mdlMapString2Obj_T

#include <mdlMapString2Obj.h>

#include <clsReadVisitor.h>
#include <clsReadMapString2Obj.h>
#include <clsWriteVisitor.h>
#include <clsWriteMapString2Obj.h>
#include <clsWriteRequestMapString2Obj.h>

template <class ITEM>
mdlMapString2Obj<ITEM>::mdlMapString2Obj()
	:	recalcKeys(true)
{
	// do nothing
}

template <class ITEM>
mdlMapString2Obj<ITEM>::~mdlMapString2Obj()
{
	// do nothing
}

// Interface
template <class ITEM>
bool mdlMapString2Obj<ITEM>::Remove(const QString& key)
{
	recalcKeys = true;
	return map.Remove(key);
}

template <class ITEM>
bool mdlMapString2Obj<ITEM>::Insert(const QString& key, const ITEM& item)
{
	recalcKeys = true;
	return map.Insert(key, item);
}

template <class ITEM>
bool mdlMapString2Obj<ITEM>::Insert(const QString& key, ITEM* item)
{
	recalcKeys = true;
	return map.Insert(key, item);
}

template <class ITEM>
bool mdlMapString2Obj<ITEM>::IsMember(const QString& key) const
{
	return map.IsMember(key);
}

template <class ITEM>
bool mdlMapString2Obj<ITEM>::IsEmpty() const
{
	return map.IsEmpty();
}

template <class ITEM>
void mdlMapString2Obj<ITEM>::Clear()
{
	map.Clear();
	keys.Clear();
	recalcKeys = false;
}

template <class ITEM>
int mdlMapString2Obj<ITEM>::Size() const
{
	return map.Size();
}

template <class ITEM>
ITEM& mdlMapString2Obj<ITEM>::Get(const QString& key)
{
	return map.Get(key).Get();
}

template <class ITEM>
const ITEM& mdlMapString2Obj<ITEM>::ConstGet(const QString& key) const
{
	return map.ConstGet(key).ConstGet();
}

template <class ITEM>
cowList<QString> mdlMapString2Obj<ITEM>::Keys() const
{
	if (recalcKeys)
	{
		keys = cowMapUtils<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >::cowKeys(map);
		keys.Sort();
		recalcKeys = false;
	}

	return keys;
}

template <class ITEM>
cowMap<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& mdlMapString2Obj<ITEM>::GetMap()
{
	return map;
}

template <class ITEM>
const cowMap<QString, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& mdlMapString2Obj<ITEM>::ConstGetMap() const
{
	return map;
}

template <class ITEM>
mdlMapString2Obj<ITEM>::mdlMapString2Obj(const clsReadVisitor& rv)
	:	recalcKeys(true),
		m_ClsUid(rv.GetUid())
{
	clsReadMapString2Obj* reader = rv.MakeReadMapString2Obj();
	while (reader->Next())
	{
		QString key = reader->ReadKey();
		const clsIntCOW* cow = reader->ReadObjCow(ITEM::TypeId());
		map.Insert(key, *reinterpret_cast<const cowArrayCOW< ITEM, cowVirtual<ITEM> >*>(cow));
	}
}

template <class ITEM>
void mdlMapString2Obj<ITEM>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(cls_ColMapString2ObjT);

	clsWriteMapString2Obj* agent = wv.MakeWriteMapString2Obj();

	cowListIter<QString> iter(Keys());

	iter.First();
	while (iter.NotDone())
	{
		const QString& key = iter.CurrentItem();
		clsWriteRequestMapString2Obj request(agent, key);
		clsWriteVisitor writer(request, 0);
		map.ConstGet(key).ConstGet().DBWrite(writer);
		iter.Next();
	}

	if (agent->NeedsDeletion())
		delete agent;
}

template <class ITEM>
mdlMapString2ObjIT<ITEM>::mdlMapString2ObjIT(const mdlMapString2Obj<ITEM>& map)
	:	m(map), 
		iter(map.Keys())
{

}

#include <cowList.T>
#include <cowMap.T>
#include <cowMapUtils.T>

#endif