#ifndef omuxoObjTable_T
#define omuxoObjTable_T

#include <omuxoObjTable.h>
#include <omuObjTable.T>

#include <clsReadVisitor.h>
#include <clsReadMapInt2Obj.h>
#include <clsWriteVisitor.h>
#include <clsWriteMapInt2Obj.h>
#include <clsWriteRequestMapInt2Obj.h>
#include <clsClassRegistrar.h>
#include <clsTypeTable.h>

#include <clsTypeAdapter.T>

template <class T>
omuxoObjTable<T>::omuxoObjTable()
	: omuObjTable<T>(), m_ExternalUid(0), m_ExternalTableUid(0)
{

}

template <class T>
omuxoObjTable<T>::omuxoObjTable(uint initialSize, double gr)
	: omuObjTable<T>(initialSize, gr), m_ExternalUid(0), m_ExternalTableUid(0)
{

}

template <class T>
omuxoObjTable<T>::omuxoObjTable(const clsUid& externalUid, const clsUid& externalTableUid)
	:	omuObjTable<T>(), 
		m_ClsUid(externalUid), m_TableClsUid(externalTableUid),
		m_ExternalUid(const_cast<clsUid*>(&externalUid)), m_ExternalTableUid(const_cast<clsUid*>(&externalTableUid))
{

}

template <class T>
omuxoObjTable<T>::omuxoObjTable(const clsUid& externalUid, const clsUid& externalTableUid, uint initialSize, double gr)
	:	omuObjTable<T>(initialSize, gr),
		m_ClsUid(externalUid), m_TableClsUid(externalTableUid),
		m_ExternalUid(const_cast<clsUid*>(&externalUid)), m_ExternalTableUid(const_cast<clsUid*>(&externalTableUid))
{

}

template <class T>
omuxoObjTable<T>::~omuxoObjTable()
{
	// do nothing
}

template <class T>
typTypeTag omuxoObjTable<T>::DynTypeId() const
{
	return omuxoObjTable<T>::TypeId();
}

template <class T>
omuxoObjTable<T>::omuxoObjTable(const clsReadVisitor& rv, clsUid* externalUid, clsUid* externalTableUid)
	:	omuObjTable<T>(),
		m_ClsUid(rv.GetUid()), m_TableClsUid(),
		m_ExternalUid(externalUid), m_ExternalTableUid(externalTableUid)
{
	omuBaseTable::setGrowthRatio(CLS_READ_PRIM(rv, double, growthRatio_));
	omuxoObjTable<T>::DBReadTable(CLS_READ_OBJ(rv, table_));
}
template <class T>
void omuxoObjTable<T>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	wv.Write("growthRatio_", omuBaseTable::growthRatio());
	clsWriteVisitor dataWriteVisitor(wv, "table_");
	DBWriteTable(dataWriteVisitor);
}

template <class T>
void omuxoObjTable<T>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter< omuxoObjTable<T> >(omuxoObjTable<T>::DBClassName(), 800, typNONE);
	reg.AddClassMD(md)
		.CLS_ATTR_DOUBLE(growthRatio_)
		.AddAttribute("table_", cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT);
}

template <class T>
void omuxoObjTable<T>::DBWriteTable(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsMap, m_TableClsUid);
	wv.CheckCollectionType(cls_ColMapInt2ObjT);

	clsWriteMapInt2Obj* writer = wv.MakeWriteMapInt2Obj();
	omuVarrayInt keys;
	omuBaseTable::getKeys(&keys);

	for (int i = 0; i < keys.Length(); ++i)
	{
		const int& key = keys[i];
		const omuBaseTable::Entry* entry = omuBaseTable::getEntry(key);
		T* ptr = static_cast<T*>(entry->value_);
		if (ptr)
		{
			clsWriteRequestMapInt2Obj request(writer, entry->index_);
			clsWriteVisitor visitor(request, ptr);
			ptr->DBWrite(visitor);
		}
		else
		{
			writer->MakeNullObj(entry->index_, T::TypeId());
		}
	}

	if (writer->NeedsDeletion())
		delete writer;

}
template <class T>
void omuxoObjTable<T>::DBReadTable(const clsReadVisitor& rv)
{
	m_TableClsUid = rv.GetUid();

	clsReadMapInt2Obj* reader = rv.MakeReadMapInt2Obj();
	while (reader->Next())
	{
		T* ptr = static_cast<T*>(reader->ReadObjPtr(T::TypeId()));
		Add(reader->ReadKey(), ptr);
	}

	delete reader;
}


#endif