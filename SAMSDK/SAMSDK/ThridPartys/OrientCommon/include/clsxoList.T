#ifndef clsxoList_T
#define clsxoList_T

#include <clsxoList.h>
#include <cowList.T>
#include <clsReadVisitor.h>
#include <clsReadListObj.h>
#include <clsWriteVisitor.h>
#include <clsWriteListObj.h>
#include <clsWriteRequestListObj.h>

template <class T>
clsxoList<T>& clsxoList<T>::operator=(const cowList<T>& rhs)
{
	if (this != &rhs)
	{
		cowList<T>::operator=(rhs);
		m_ClsUid.NewUid();
	}
	return *this;
}

template <class T>
clsxoList<T>::clsxoList(const clsReadVisitor& rv)
	: m_ClsUid(rv.GetUid())
{
	clsReadListObj* reader = rv.MakeReadListObj();

	while (reader->Next())
	{
		clsReadVisitor visitor(reader->MakeReadObj());
		T item(visitor);
		Append(item);
	}

	delete reader;
}

template <class T>
void clsxoList<T>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsList, m_ClsUid);
	wv.CheckCollectionType(cls_ColListObjT);
	clsWriteListObj* writer = wv.MakeWriteListObj(1);

	cowListIter<T> iter(*this);
	iter.First();
	while (iter.NotDone())
	{
		const T& item = iter.CurrentItem();
		clsWriteRequestListObj request(writer);
		clsWriteVisitor wv(request, 0);
		item.DBWrite(wv);
		iter.Next();
	}

	if (writer->NeedsDeletion())
		delete writer;
}

template <class T>
clsxoList<T> clsxoListFromCow(const cowList<T>& cow)
{
	clsxoList<T> result;
	result = cow;
	return result;
}
#endif