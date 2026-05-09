// -*- Mode: C++ -*-
#ifndef clsxcBtree_T
#define clsxcBtree_T

#include <clsxcBtree.h>
#include <cowBtree.T>
#include <clsxoMapTraits.h>

template <class KEY, class CTYPE, class TYPE>
clsxcBtree<KEY, CTYPE, TYPE>& clsxcBtree<KEY, CTYPE, TYPE>::operator=(const cowBtree<KEY, CTYPE>& rhs)
{
	cowBtree<KEY, CTYPE>::operator=(rhs);
	m_ClsUid.NewUid();
	return *this;
}

template <class KEY, class CTYPE, class TYPE>
clsxcBtree<KEY, CTYPE, TYPE>::clsxcBtree(const clsReadVisitor& rv)
	: cowBtree<KEY, CTYPE>(), m_ClsUid(rv.GetUid())
{
        typename clsxoMapTraits<KEY>::Reader* reader = clsxoMapTraits<KEY>::MakeReader(rv);
	while (reader->Next())
	{
		KEY key = reader->ReadKey();
		const clsIntCOW* cow = reader->ReadObjCow(TYPE::TypeId());
                clsxcBtree<KEY, CTYPE, TYPE>::InsertUnlessMember(key, *reinterpret_cast<const CTYPE*>(cow));
	}
	delete reader;
}

template <class KEY, class CTYPE, class TYPE>
void clsxcBtree<KEY, CTYPE, TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(clsxoMapTraits<KEY>::GetCollectionType());
        typename clsxoMapTraits<KEY>::Writer* writer = clsxoMapTraits<KEY>::MakeWriter(wv);

	cowBtreeIterator<KEY, CTYPE> iter(*this);
	iter.Last();
	while (!iter.IsDone())
	{
		const KEY& key = iter.CurrentKey();
		const CTYPE& item = iter.CurrentValue();
		if (item.HasValue())
		{
			typename clsxoMapTraits<KEY>::WriteRequest request(writer, key);
			clsWriteVisitor visitor(request, 0);
			item.ConstGet().DBWrite(visitor);
		}
		else
		{
			writer->MakeNullObj(key, TYPE::TypeId());
		}
		iter.Previous();
	}

	if (writer->NeedsDeletion())
		delete writer;
}

template <class KEY, class CTYPE, class TYPE>
clsxcBtree<KEY, CTYPE, TYPE> clsxcBtreeFromCow(const cowBtree<KEY, CTYPE>& cow, TYPE*)
{
	clsxcBtree<KEY, CTYPE, TYPE> result;
	result = cow;
	return result;
}

#endif
