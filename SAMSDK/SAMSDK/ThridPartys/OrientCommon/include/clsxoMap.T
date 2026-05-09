/* -*- mode: c++ -*- */
#ifndef clsxoMap_T
#define clsxoMap_T

// Begin local includes

#include <clsxoMap.h>
#include <clsxoMapTraits.h>

template <class KEY, class TYPE>
clsxoMap<KEY, TYPE>::clsxoMap(const clsReadVisitor& rv)
	: cowMap<KEY, TYPE>(), m_ClsUid(rv.GetUid())
{
        typename clsxoMapTraits<KEY>::Reader* reader = clsxoMapTraits<KEY>::MakeReader(rv);
	while (reader->Next())
	{
		clsMementoRead* memento = reader->MakeReadObj();
		clsReadVisitor visitor(memento);
		TYPE ado(visitor);
		KEY key = reader->ReadKey();

                clsxoMap<KEY, TYPE>::Insert(key, ado);
	}
	delete reader;
}
template <class KEY, class TYPE>
void clsxoMap<KEY, TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(clsxoMapTraits<KEY>::GetCollectionType());
        typename clsxoMapTraits<KEY>::Writer* writer = clsxoMapTraits<KEY>::MakeWriter(wv);

	cowConstMapIterator<KEY, TYPE> iter(*this);
	iter.First();
	while (!iter.IsDone())
	{
		typename clsxoMapTraits<KEY>::WriteRequest request(writer, iter.CurrentKey());
		clsWriteVisitor visitor(request, 0);
		iter.CurrentValue().DBWrite(visitor);
		iter.Next();
	}
	if (writer->NeedsDeletion())
		delete writer;
}

#include <cowMap.T>

#endif
