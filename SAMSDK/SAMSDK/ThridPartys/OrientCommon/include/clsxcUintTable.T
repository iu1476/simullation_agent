#ifndef clsxcUintTable_T
#define clsxcUintTable_T

#include <clsxcUintTable.h>

#include <clsReadVisitor.h>
#include <clsReadMapInt2Obj.h>
#include <clsWriteVisitor.h>
#include <clsWriteMapInt2Obj.h>
#include <clsWriteRequestMapInt2Obj.h>

template <class CTYPE, class TYPE>
clsxcUintTable<CTYPE, TYPE>::clsxcUintTable(const clsReadVisitor& rv)
	:	omiUintTable< clsxcUintTableCowWrap<CTYPE, TYPE> >(),
		m_ClsUid(rv.GetUid())
{
	clsReadMapInt2Obj* reader = rv.MakeReadMapInt2Obj();
	while (reader->Next())
	{
		int key = reader->ReadKey();
		const clsIntCOW* cow = reader->ReadObjCow(TYPE::TypeId());
		Insert(key, *reinterpret_cast<const CTYPE*>(cow));
	}
	delete reader;
}

template <class CTYPE, class TYPE>
void clsxcUintTable<CTYPE, TYPE>::DBWrite(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_ClsUid);
	wv.CheckCollectionType(cls_ColMapInt2ObjT);
	clsWriteMapInt2Obj* writer = wv.MakeWriteMapInt2Obj();
	omiUintTableIterator< clsxcUintTableCowWrap<CTYPE, TYPE> > iter(*this);
	iter.First();
	while (!iter.IsDone())
	{
		const int& key = iter.CurrentKey();
		const CTYPE& item = iter.CurrentValue();
		if (item.HasValue())
		{
			clsWriteRequestMapInt2Obj request(writer, key);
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

#include <omiUintTable.T>

#endif