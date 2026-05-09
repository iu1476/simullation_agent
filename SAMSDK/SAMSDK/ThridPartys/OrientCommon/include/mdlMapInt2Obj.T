#ifndef mdlMapInt2Obj_T
#define mdlMapInt2Obj_T

#include <mdlMapInt2Obj.h>

#include <clsReadVisitor.h>
#include <clsReadMapInt2Obj.h>
#include <clsWriteVisitor.h>
#include <clsWriteMapInt2Obj.h>
#include <clsWriteRequestMapInt2Obj.h>

template <class ITEM>
mdlMapInt2Obj<ITEM>::mdlMapInt2Obj()
	: recalcKeys(true)
{
	// do nothing
}

template <class ITEM>
mdlMapInt2Obj<ITEM>::~mdlMapInt2Obj()
{
	// do nothing
}

// Interface
template <class ITEM>
bool mdlMapInt2Obj<ITEM>::Remove(const int& key)
{
	recalcKeys = true;
	return map.Remove(key);
}

template <class ITEM>
bool mdlMapInt2Obj<ITEM>::Insert(const int& key, const ITEM& item)
{
	recalcKeys = true;
	return map.Insert(key, item);
}

template <class ITEM>
bool mdlMapInt2Obj<ITEM>::Insert(const int& key, ITEM* item)
{
	recalcKeys = true;
	return map.Insert(key, item);
}

template <class ITEM>
bool mdlMapInt2Obj<ITEM>::IsMember(const int& key) const
{
	return map.IsMember(key);
}

template <class ITEM>
bool mdlMapInt2Obj<ITEM>::IsEmpty() const
{
	return map.IsEmpty();
}

template <class ITEM>
void mdlMapInt2Obj<ITEM>::Clear()
{
	map.Clear();
	keys.Clear();
	recalcKeys = false;
}

template <class ITEM>
int mdlMapInt2Obj<ITEM>::Size() const
{
	return map.Size();
}

template <class ITEM>
ITEM& mdlMapInt2Obj<ITEM>::Get(const int& key)
{
	return map.Get(key).Get();
}

template <class ITEM>
const ITEM& mdlMapInt2Obj<ITEM>::ConstGet(const int& key) const
{
	return map.ConstGet(key).ConstGet();
}

template <class ITEM>
cowList<int> mdlMapInt2Obj<ITEM>::Keys() const
{
	if (recalcKeys)
	{
		keys = cowMapUtils<int, cowArrayCOW<ITEM, cowVirtual<ITEM> > >::cowKeys(map);
		keys.Sort();
		recalcKeys = false;
	}

	return keys;
}

template <class ITEM>
cowMap<int, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& mdlMapInt2Obj<ITEM>::GetMap()
{
	return map;
}

template <class ITEM>
const cowMap<int, cowArrayCOW<ITEM, cowVirtual<ITEM> > >& mdlMapInt2Obj<ITEM>::ConstGetMap() const
{
	return map;
}

template <class ITEM>
mdlMapInt2Obj<ITEM>::mdlMapInt2Obj(const clsReadVisitor& rv)
	:	recalcKeys(true),
		m_ClsUid(rv.GetUid())
{
	clsReadMapInt2Obj* reader = rv.MakeReadMapInt2Obj();
	while (reader->Next())
	{
		int key = reader->ReadKey();
		const clsIntCOW* cow = reader->ReadObjCow(ITEM::TypeId());
		map.Insert(key, *reinterpret_cast<const cowArrayCOW<ITEM, cowVirtual<ITEM> >*>(cow));
	}
}

template <class ITEM>
void mdlMapInt2Obj<ITEM>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(cls_ColMapInt2ObjT);

	clsWriteMapInt2Obj* agent = wv.MakeWriteMapInt2Obj();

	cowListIter<int> iter(Keys());

	iter.First();
	while (iter.NotDone())
	{
		const int& key = iter.CurrentItem();
		clsWriteRequestMapInt2Obj request(agent, key);
		clsWriteVisitor writer(request, 0);
		map.ConstGet(key).ConstGet().DBWrite(writer);
		iter.Next();
	}

	if (agent->NeedsDeletion())
		delete agent;
}

template <class ITEM>
mdlMapInt2ObjIT<ITEM>::mdlMapInt2ObjIT(const mdlMapInt2Obj<ITEM>& map)
	:	m(map),
		iter(map.Keys())
{

}

#include <cowList.T>
#include <cowMap.T>
#include <cowMapUtils.T>

#endif
