#ifndef clsxo1DArrayList_T
#define clsxo1DArrayList_T

#include <clsxo1DArrayList.h>
#include <cowList.T>

#include <clsReadVisitor.h>
#include <clsReadListObj.h>
#include <clsWriteVisitor.h>
#include <clsWriteListObj.h>
#include <clsWriteRequestListObj.h>

template <class TYPE>
clsxo1DArrayList<TYPE>::clsxo1DArrayList(const clsReadVisitor& rv, clsUid* externalUid)
	:	m_ClsUid(rv.GetUid()),
		m_ExternalUid(externalUid)
{
	clsReadListObj* reader = rv.MakeReadListObj();

	while (reader->Next())
	{
		clsReadVisitor visitor(reader->MakeReadObj());
		TYPE item(visitor);
                clsxo1DArrayList<TYPE>::Append(item);
	}

	delete reader;
}

template <class TYPE>
void clsxo1DArrayList<TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsList, m_ClsUid);
	wv.CheckCollectionType(cls_ColListObjT);
	clsWriteListObj* writer = wv.MakeWriteListObj(1);

	cowListIter<TYPE> iter(*this);
	iter.First();
	while (iter.NotDone())
	{
		const TYPE& item = iter.CurrentItem();
		clsWriteRequestListObj request(writer);
		clsWriteVisitor wv(request, 0);
		item.DBWrite(wv);
		iter.Next();
	}

	if (writer->NeedsDeletion())
		delete writer;
}


#endif
