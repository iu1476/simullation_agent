#ifndef mdlExtensionTable_T
#define mdlExtensionTable_T

#include <mdlExtensionTable.h>
#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>

#include <cowMapUtils.T>
template <class Value, class Map>
mdlExtension& mdlExtensionTable<Value, Map>::Get(const QString& name, const mdlExtensionTable<Value, Map>& prototypeTable)
{
	if (!map.IsMember(name))
	{
		Insert(name, prototypeTable.ConstGet(name));
	}
	return Get(name);
}

template <class Value, class Map>
const mdlExtension& mdlExtensionTable<Value, Map>::ConstGet(const QString& name, const mdlExtensionTable<Value, Map>& prototypeTable) const
{
	if (map.IsMember(name))
		return ConstGet(name);
	else
		return prototypeTable.ConstGet(name);
}

template <class Value, class Map>
cowListString mdlExtensionTable<Value, Map>::Keys()
{
	return cowMapUtils<QString, Value>::cowKeys(map);
}

template <class Value, class Map>
typTypeTag mdlExtensionTable<Value, Map>::DynTypeId() const
{
	return mdlExtensionTable<Value, Map>::TypeId();
}

// DDB persistence
template <class Value, class Map>
mdlExtensionTable<Value, Map>::mdlExtensionTable(const clsReadVisitor& rv)
{
	// do nothing
}

template <class Value, class Map>
void mdlExtensionTable<Value, Map>::DBWrite(const clsWriteVisitor& wv) const
{
	// do nothing
}

template <class Value, class Map>
void mdlExtensionTable<Value, Map>::InitializeMetadata(clsClassRegistrar& reg)
{
	// do nothing
}

#endif