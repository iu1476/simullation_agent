/* -*- mode: c++ -*- */
#ifndef clsxcList_T
#define clsxcList_T

// Begin local includes

#include <clsxcList.h>
#include <cowList.T>
#include <clsReadVisitor.h>
#include <clsReadListObj.h>
#include <clsWriteVisitor.h>
#include <clsWriteListObj.h>
#include <clsWriteRequestListObj.h>

template <class CTYPE, class TYPE>
clsxcList<CTYPE, TYPE>& clsxcList<CTYPE, TYPE>::operator=(const cowList<CTYPE>& rhs)
{
	cowList<CTYPE>::operator=(rhs);
	return *this;
}

template <class CTYPE, class TYPE>
clsxcList<CTYPE, TYPE>::clsxcList(const clsReadVisitor& visitor)
	: m_ClsUid(visitor.GetUid())
{
	clsReadListObj* reader = visitor.MakeReadListObj();

	while (reader->Next())
	{
		void* ptr = reader->ReadObjPtr(TYPE::TypeId());
                clsxcList<CTYPE, TYPE>::Append(static_cast<TYPE*>(ptr));
	}

	delete reader;
}

template <class CTYPE, class TYPE>
void clsxcList<CTYPE, TYPE>::DBWrite(const clsWriteVisitor& visitor) const
{
	visitor.StartWrite(TYP_TIX_clsList, m_ClsUid);
	visitor.CheckCollectionType(cls_ColListObjT);
	clsWriteListObj* writer = visitor.MakeWriteListObj(1);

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

template <class CTYPE, class TYPE>
clsxcList<CTYPE, TYPE> clsxcListFromCow(const cowList<CTYPE>& cow, TYPE*)
{
	clsxcList<CTYPE, TYPE> result;
	result = cow;
	return result;
}

#endif
