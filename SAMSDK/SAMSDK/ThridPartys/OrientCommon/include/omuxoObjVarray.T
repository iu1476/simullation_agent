#ifndef omuxoObjVarray_T
#define omuxoObjVarray_T

#include <omuxoObjVarray.h>
#include <omuObjVarray.T>

#include <clsTypeAdapter.T>
#include <clsReadVisitor.h>
#include <clsReadListObj.h>
#include <clsWriteVisitor.h>
#include <clsWriteListObj.h>
#include <clsWriteRequestListObj.h>
#include <clsClassRegistrar.h>
#include <clsTypeTable.h>

template <class T>
omuxoObjVarray<T>::omuxoObjVarray()
	: omuObjVarray<T>()
{

}

template <class T>
omuxoObjVarray<T>::omuxoObjVarray(uint initialSize, double gr)
	: omuObjVarray<T>(initialSize, gr)
{

}

template <class T>
omuxoObjVarray<T>::omuxoObjVarray(const clsUid& externalUid, const clsUid& externalDataUid)
	:	m_ClsUid(externalUid), m_DataClsUid(externalDataUid),
		m_ExternalUid(const_cast<clsUid*>(&externalUid)), m_ExternalDataUid(const_cast<clsUid*>(&externalDataUid)),
		omuObjVarray<T>()
{

}
template <class T>
omuxoObjVarray<T>::omuxoObjVarray(const clsUid& externalUid, const clsUid& externalDataUid, uint initialSize, double gr)
	:	m_ClsUid(externalUid), 
		m_DataClsUid(externalDataUid),
		m_ExternalUid(const_cast<clsUid*>(&externalUid)), 
		m_ExternalDataUid(const_cast<clsUid*>(&externalDataUid)),
		omuObjVarray<T>(initialSize, gr)
{

}

template <class T>
omuxoObjVarray<T>::~omuxoObjVarray()
{

}

template <class T>
typTypeTag omuxoObjVarray<T>::DynTypeId() const
{
	return omuxoObjVarray<T>::TypeId();
}

template <class T>
omuxoObjVarray<T>::omuxoObjVarray(const clsReadVisitor& rv, clsUid* externalUid, clsUid* externalDataUid)
	:	omuObjVarray<T>(),
		m_ClsUid(rv.GetUid()),
		m_ExternalUid(externalUid),
		m_ExternalDataUid(externalDataUid)
{
	omuBaseVarray::setGrowthRatio(CLS_READ_PRIM(rv, double, growthRatio_));
	DBReadData(CLS_READ_OBJ(rv, data_));
}

template <class T>
void omuxoObjVarray<T>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	wv.Write("growthRatio_", omuBaseVarray::growthRatio());
	clsWriteVisitor dataWriteVisitor(wv, "data_");
	DBWriteData(dataWriteVisitor);
}

template <class T>
void omuxoObjVarray<T>::InitializeMetadata(clsClassRegistrar& reg)
{
	clsClassMetadata* md = new clsTypeAdapter< omuxoObjVarray<T> >(omuxoObjVarray<T>::DBClassName(), 800, typNONE);
	reg.AddClassMD(md)
		.CLS_ATTR_DOUBLE(growthRatio_)
		.AddAttribute("data_", cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT);
}

template <class T>
void omuxoObjVarray<T>::DBWriteData(const clsWriteVisitor& wv) const
{
	wv.StartWrite(TYP_TIX_clsList, m_DataClsUid);
	wv.CheckCollectionType(cls_ColListObjT);
	clsWriteListObj* writer = wv.MakeWriteListObj();

        for (int i = 0; i < omuxoObjVarray<T>::length_; ++i)
	{
                T* ptr = static_cast<T*>(omuxoObjVarray<T>::data_[i]);
		if (ptr)
		{
			clsWriteRequestListObj request(writer);
			clsWriteVisitor visitor(request, ptr);
			ptr->DBWrite(visitor);
		}
		else
		{
			writer->MakeNullObj(T::TypeId());
		}
	}

	if (writer->NeedsDeletion())
		delete writer;
}

template <class T>
void omuxoObjVarray<T>::DBReadData(const clsReadVisitor& rv)
{
	m_DataClsUid = rv.GetUid();
	clsReadListObj* reader = rv.MakeReadListObj();
	while (reader->Next())
	{
		T* ptr = static_cast<T*>(reader->ReadObjPtr(T::TypeId()));
                omuxoObjVarray<T>::Add(ptr);
	}

	delete reader;
}
#endif
