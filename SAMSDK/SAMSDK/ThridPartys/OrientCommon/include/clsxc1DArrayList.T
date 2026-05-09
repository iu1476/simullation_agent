#ifndef clsxc1DArrayList_T
#define clsxc1DArrayList_T

#include <clsxc1DArrayList.h>
#include <cowList.T>

#include <clsReadVisitor.h>
#include <clsReadListObj.h>
#include <clsWriteVisitor.h>
#include <clsWriteListObj.h>
#include <clsWriteRequestListObj.h>

template <class CTYPE, class TYPE>
clsxc1DArrayList<CTYPE, TYPE>::clsxc1DArrayList(const clsReadVisitor& rv)
	:	cowList<CTYPE>(), 
		m_ClsUid(rv.GetUid())
{
	clsReadListObj* reader = rv.MakeReadListObj();
	Resize(reader->Size());
	while (reader->Next())
	{
		void* ptr = reader->ReadObjPtr(TYPE::TypeId());
		Append(static_cast<TYPE*>(ptr));
	}

	delete reader;
}

template <class CTYPE, class TYPE>
void clsxc1DArrayList<CTYPE, TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsList, m_ClsUid);
	wv.CheckCollectionType(cls_ColListObjT);
	clsWriteListObj* writer = wv.MakeWriteListObj(1);

	cowListIter<CTYPE> iter(*this);
	iter.First();
	while (iter.NotDone())
	{
		const CTYPE& item = iter.CurrentItem();
		if (item.HasValue())
		{
			clsWriteRequestListObj request(writer);
			clsWriteVisitor wv(request, 0);
			item.ConstGet().DBWrite(wv);
		}
		else
		{
			writer->MakeNullObj(TYPE::TypeId());
		}
		iter.Next();
	}

	if (writer->NeedsDeletion())
		delete writer;
}

#endif