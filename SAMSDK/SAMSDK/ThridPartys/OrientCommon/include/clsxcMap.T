#ifndef clsxcMap_T
#define clsxcMap_T

#include <clsxcMap.h>
#include <cowMap.T>
#include <clsxoMapTraits.h>

template <class KEY, class CTYPE, class TYPE>
clsxcMap<KEY, CTYPE, TYPE>::clsxcMap(const clsReadVisitor& rv)
	: cowMap<KEY, CTYPE>(), m_ClsUid(rv.GetUid())
{
	typename clsxoMapTraits<KEY>::Reader* reader = clsxoMapTraits<KEY>::MakeReader(rv);
	while (reader->Next())
	{
		KEY key = reader->ReadKey();
		const clsIntCOW* cow = reader->ReadObjCow(TYPE::TypeId());
		Insert(key, *reinterpret_cast<const CTYPE*>(cow));
	}
	delete reader;
}

template <class KEY, class CTYPE, class TYPE>
void clsxcMap<KEY, CTYPE, TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(clsxoMapTraits<KEY>::GetCollectionType());
	typename clsxoMapTraits<KEY>::Writer* writer = clsxoMapTraits<KEY>::MakeWriter(wv);

	cowConstMapIterator<KEY, CTYPE> iter(*this);
	iter.First();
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
		iter.Next();
	}

	if (writer->NeedsDeletion())
		delete writer;
}

#endif
