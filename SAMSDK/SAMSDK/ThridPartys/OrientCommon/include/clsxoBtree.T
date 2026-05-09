// -*- Mode: C++ -*-
#ifndef clsxoBtree_T
#define clsxoBtree_T

#include <clsxoBtree.h>
#include <clsxoMapTraits.h>

template <class KEY, class TYPE>
clsxoBtree<KEY, TYPE>& clsxoBtree<KEY, TYPE>::operator=(const cowBtree<KEY, TYPE>& rhs)
{
	cowBtree<KEY, TYPE>::operator=(rhs);
	m_ClsUid = clsUid::AllocateUid();
	return *this;
}

template <class KEY, class TYPE>
clsxoBtree<KEY, TYPE> clsxoBtreeFromCow(const cowBtree<KEY, TYPE>& cow)
{
	clsxoBtree<KEY, TYPE> result;
	result = cow;
	return result;
}

template <class KEY, class TYPE>
clsxoBtree<KEY, TYPE>::clsxoBtree(const clsReadVisitor& rv)
	: cowBtree<KEY, TYPE>(), m_ClsUid(rv.GetUid())
{

	typename clsxoMapTraits<KEY>::Reader* reader = clsxoMapTraits<KEY>::MakeReader(rv);
	while (reader->Next())
	{
		clsReadVisitor visitor(reader->MakeReadObj());
		TYPE item(visitor);
		cowBtree<KEY, TYPE>::InsertUnlessMember(reader->ReadKey(), item);
	}
	delete reader;
}

template <class KEY, class TYPE>
void clsxoBtree<KEY, TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(clsxoMapTraits<KEY>::GetCollectionType());
	typename clsxoMapTraits<KEY>::Writer* writer = clsxoMapTraits<KEY>::MakeWriter(wv);
	cowBtreeIterator<KEY, TYPE> iter(*this);
	iter.First();
	while (!iter.IsDone())
	{
		const KEY& key = iter.CurrentKey();
		const TYPE& item = iter.CurrentValue();

		typename clsxoMapTraits<KEY>::WriteRequest request(writer, key);
		clsWriteVisitor visitor(request, 0);
		item.DBWrite(visitor);

		iter.Next();
	}

	if (writer->NeedsDeletion())
		delete writer;
}

#endif
