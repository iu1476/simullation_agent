/*   -*- mode: c++ -*-   */
#ifndef inpMInstanceMap_T
#define inpMInstanceMap_T


// Includes

// Forward declarations

// Begin local includes
#include <inpMInstanceMap.h>
#include <cowCOW.T>
#include <cowMap.T>
#include <wipWIP.h>
#include <nexTextException.h>
#include <nexExceptionHandling.h>
// Class definition
template <class T>
inpMInstanceMap<T>::inpMInstanceMap()
	: item(new T())
{
	map = 0;
}
template <class T>
inpMInstanceMap<T>::~inpMInstanceMap()
{
	if (map)
	{
		delete map;
		map = 0;
	}
}
template <class T>
inpMInstanceMap<T>::inpMInstanceMap(const inpMInstanceMap<T>& copy)
	: item(copy.item)
{
	if (copy.map)
	{
		map = new cowMap<QString, inpMInstanceMap<T> >(*copy.map);
	}
	else
	{
		map = 0;
	}
}
template <class T>
inpMInstanceMap<T>& inpMInstanceMap<T>::operator=(const inpMInstanceMap<T>& copy)
{
	if (this != &copy)
	{
		item = copy.item;
		if (copy.map)
		{
			if (map)
			{
				*map = *copy.map;
			}
			else
			{
				map = new cowMap<QString, inpMInstanceMap<T> >(*copy.map);
			}
		}
		else
		{
			if (map)
				delete map;
			map = 0;
		}

	}
	return *this;
}

template <class T>
T& inpMInstanceMap<T>::Get()
{
	if (!item.HasValue())
	{
		SAM_THROW(nexTextException("value is invalid"));
	}
	return item.Get();
}

template <class T>
T& inpMInstanceMap<T>::Get(const QString& instanceName)
{
	if (!GetMap(instanceName).item.HasValue())
	{
		SAM_THROW(nexTextException("instance does not have a value"));
	}
	return GetMap(instanceName).Get();
}
template <class T>
inpMInstanceMap<T>& inpMInstanceMap<T>::GetMap(const QString& instanceName)
{
	if (!map)
	{
		wipWIP::Instance().Error("Unknown instance");
	}
	
	if (!map->IsMember(instanceName))
	{
		wipWIP::Instance().Error("Unknown instance");
	}
	return map->Get(instanceName);
}

template <class T>
const T& inpMInstanceMap<T>::ConstGet() const
{
	return item.ConstGet();
}

template <class T>
const T& inpMInstanceMap<T>::ConstGet(const QString& instanceName) const
{
	return ConstGetMap(instanceName).ConstGet();
}

template <class T>
const inpMInstanceMap<T>& inpMInstanceMap<T>::ConstGetMap(const QString& instanceName)const
{
	if (!map)
	{
		wipWIP::Instance().Error("Unknown instance");
	}

	if (!map->IsMember(instanceName))
	{
		wipWIP::Instance().Error("Unknown instance");
	}
	return map->ConstGet(instanceName);
}

template <class T>
void inpMInstanceMap<T>::Insert(const QString& instName, const T& val)
{
	if (!map)
		map = new cowMap<QString, inpMInstanceMap<T> >();

	if (!map->IsMember(instName))
	{
		inpMInstanceMap<T> mapItem;
		map->Insert(instName, mapItem);
	}

	inpMInstanceMap<T>& mapItem = map->Get(instName);
	mapItem.item = val;
}
template <class T>
bool inpMInstanceMap<T>::IsMember(const QString& instanceName) const
{
	if (map)
		return map->IsMember(instanceName);
	else
		return false;
}

template <class T>
cowListString inpMInstanceMap<T>::Instances() const
{
	cowListString result;
	if (!map)
		return result;

	cowConstMapSortedIt<QString, inpMInstanceMap<T> > iter(*map);
	iter.First();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentKey());
		iter.Next();
	}
	return result;
}

// Unimplemented methods for specialization

template <class T>
inpMIdMap inpMInstanceMap<T>::Renumber(int start, bool noRenumbering)
{
	// todo
	inpMIdMap idMap;
	return idMap;
}
template <class T>
void inpMInstanceMap<T>::Update(const inpMIdMap&)
{
	// todo
}

template <class T>
void inpMInstanceMap<T>::RemoveQuotes()
{
	// todo
}

#endif