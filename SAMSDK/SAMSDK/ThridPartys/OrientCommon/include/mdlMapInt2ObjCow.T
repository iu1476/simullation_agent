#ifndef mdlMapInt2ObjCow_T
#define mdlMapInt2ObjCow_T

#include <mdlMapInt2ObjCow.h>

#include <omiGetTimeOfDay.h>

#include <omiIntTable.T>

#include <clsReadVisitor.h>
#include <clsReadMapInt2Obj.h>

#include <clsWriteVisitor.h>
#include <clsWriteMapInt2Obj.h>
#include <clsWriteRequestMapInt2Obj.h>

#include <clsClassRegistrar.h>
#include <clsTypeAdapter.T>

template <class ITEM>
mdlMapInt2ObjCow<ITEM>::mdlMapInt2ObjCow()
{
	_timestamp = omiGetTimeCounter();
}

template <class ITEM>
mdlMapInt2ObjCow<ITEM>::~mdlMapInt2ObjCow()
{

}

template <class ITEM>
bool mdlMapInt2ObjCow<ITEM>::Remove(int key)
{
	return map.Remove(key);
}

template <class ITEM>
bool mdlMapInt2ObjCow<ITEM>::Insert(int key, const ITEM& item)
{
	return map.Insert(key, item);
}

template <class ITEM>
bool mdlMapInt2ObjCow<ITEM>::Insert(int key, ITEM* item)
{
	return map.Insert(key, item);

}

template <class ITEM>
bool mdlMapInt2ObjCow<ITEM>::IsMember(int key) const
{
	return map.IsMember(key);
}

template <class ITEM>
bool mdlMapInt2ObjCow<ITEM>::IsEmpty() const
{
	return map.IsEmpty();
}

template <class ITEM>
void mdlMapInt2ObjCow<ITEM>::Clear()
{
	map.Clear();
}

template <class ITEM>
int mdlMapInt2ObjCow<ITEM>::Size() const
{
	return map.Size();
}

template <class ITEM>
cowIntTable<cowArrayCOW<ITEM, cowVirtual<ITEM> > >& mdlMapInt2ObjCow<ITEM>::GetMap()
{
	return map;
}

template <class ITEM>
const cowIntTable<cowArrayCOW<ITEM, cowVirtual<ITEM> > >& mdlMapInt2ObjCow<ITEM>::ConstGetMap() const
{
	return map;
}

template <class ITEM>
ITEM& mdlMapInt2ObjCow<ITEM>::Get(int key)
{
	return map.Get(key).Get();
}

template <class ITEM>
const ITEM& mdlMapInt2ObjCow<ITEM>::ConstGet(int key) const
{
	return map.ConstGet(key).ConstGet();
}

template <class ITEM>
mdlExtension* mdlMapInt2ObjCow<ITEM>::Copy() const
{
	return new mdlMapInt2ObjCow<ITEM>(*this);
}

template <class ITEM>
void mdlMapInt2ObjCow<ITEM>::UpdateTimeStamp()
{
	_timestamp = omiGetTimeCounter();
}

template <class ITEM>
typTypeTag mdlMapInt2ObjCow<ITEM>::DynTypeId() const
{
	return mdlMapInt2ObjCow<ITEM>::TypeId();
}


template <class ITEM>
mdlMapInt2ObjCow<ITEM>::mdlMapInt2ObjCow(const clsReadVisitor& rv)
	:	mdlRepository(),
		_timestamp(0.0),
		m_ClsUid(rv.GetUid())
{
	clsReadMapInt2Obj* reader = rv.MakeReadMapInt2Obj();
	while (reader->Next())
	{
		const clsIntCOW* cow = reader->ReadObjCow(ITEM::TypeId());
		map.Insert(reader->ReadKey(), *reinterpret_cast<const cowArrayCOW<ITEM, cowVirtual<ITEM> >*>(cow));
	}

	delete reader;
}

template <class ITEM>
void mdlMapInt2ObjCow<ITEM>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	clsWriteMapInt2Obj* writer = wv.MakeWriteMapInt2Obj();

	cowIntTableIterator<cowArrayCOW<ITEM, cowVirtual<ITEM> > > iter(map);
	iter.First();
	while (!iter.IsDone())
	{
		const cowArrayCOW<ITEM, cowVirtual<ITEM> >& val = iter.CurrentValue();
		if (val.HasValue())
		{
			clsWriteRequestMapInt2Obj request(writer, iter.CurrentKey());
			clsWriteVisitor visitor(request, 0);
			val.ConstGet().DBWrite(visitor);
		}
		else
		{
			writer->MakeNullObj(iter.CurrentKey(), ITEM::TypeId());
		}

		iter.Next();
	}

	if (writer->NeedsDeletion())
		delete writer;
}

template <class ITEM>
void mdlMapInt2ObjCow<ITEM>::NewUid()
{
	mdlRepository::NewUid();
	m_ClsUid = clsUid::AllocateUid();
}


template <class ITEM>
bool mdlMapInt2ObjCow<ITEM>::Insert(int key, const cowArrayCOW<ITEM, cowVirtual<ITEM> >& valCow)
{
	return map.Insert(key, valCow);
}

template <class ITEM>
mdlMapInt2ObjCowIT<ITEM>::mdlMapInt2ObjCowIT(const mdlMapInt2ObjCow<ITEM>& m)
	: iter(m.ConstGetMap())
{

}
#endif