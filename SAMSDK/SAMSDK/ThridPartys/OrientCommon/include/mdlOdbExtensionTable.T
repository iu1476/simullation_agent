#ifndef mdlOdbExtensionTable_T
#define mdlOdbExtensionTable_T

#include <mdlOdbExtensionTable.h>
#include <cowMap.T>
#include <cowMapUtils.T>

#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>
#include <clsMetadataRegistrar.h>

template <class Value>
mdlExtension& mdlOdbExtensionTable<Value>::Get(const QString& name,
    const mdlOdbExtensionTable<Value>& prototypeTable)
{
	if (!map.IsMember(name))
	{
		map.Insert(name, prototypeTable.ConstGet(name).Copy());
	}
	return Get(name);
}

template <class Value>
const mdlExtension& mdlOdbExtensionTable<Value>::ConstGet(const QString& name,
    const mdlOdbExtensionTable<Value>& prototypeTable) const
{
	if (!map.IsMember(name))
	{
		const_cast<mdlOdbExtensionTable<Value>*>(this)->map.Insert(name, prototypeTable.ConstGet(name).Copy());
	}
	return ConstGet(name);
}

template <class Value>
cowListString mdlOdbExtensionTable<Value>::Keys()
{
	return cowMapUtils<QString, cowArrayCOW<Value, cowVirtual<Value> > >::cowKeys(map);
}

template <class Value>
void* mdlOdbExtensionTable<Value>::Ctor(clsReadVisitor& rv)
{
	return new mdlOdbExtensionTable<Value>(rv);
}

template <class Value>
mdlOdbExtensionTable<Value>::mdlOdbExtensionTable(const clsReadVisitor& rv)
	:	map(CLS_READ_OBJ(rv, map)),
		m_ClsUid(rv.GetUid())
{
	// do nothing
}

template <class Value>
void mdlOdbExtensionTable<Value>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_OBJ(wv, map, map);
}

template <class Value>
void mdlOdbExtensionTable<Value>::InitializeMetadata(clsClassRegistrar& reg)
{
	reg.CreateClassMD(
		"map",
		mdlOdbExtensionTable<Value>::TypeId(),
		401,
		mdlOdbExtensionTable<Value>::Ctor,
		typNONE)
		.CLS_ATTR_xcMap(map);
}

template <class Value>
typTypeTag mdlOdbExtensionTable<Value>::DynTypeId() const
{
	return mdlOdbExtensionTable<Value>::TypeId();
}

#endif