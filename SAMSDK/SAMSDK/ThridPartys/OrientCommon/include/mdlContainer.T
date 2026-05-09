#ifndef mdlContainer_T
#define mdlContainer_T

#include <mdlContainer.h>

template <class Key, class Value>
mdlContainer<Key, Value>::mdlContainer()
{

}

template <class Key, class Value>
mdlContainer<Key, Value>::~mdlContainer()
{

}

template <class Key, class Value>
bool mdlContainer<Key, Value>::Remove(const Key& key)
{
	return map.Remove(key);
}

template <class Key, class Value>
bool mdlContainer<Key, Value>::Insert(const Key& key, const Value& value)
{
	return map.Insert(key, value);
}

template <class Key, class Value>
bool mdlContainer<Key, Value>::Insert(const Key& key, Value* value)
{
	return map.Insert(key, value);
}

template <class Key, class Value>
bool mdlContainer<Key, Value>::IsMember(const Key& key) const
{
	return map.IsMember(key);

}

template <class Key, class Value>
bool mdlContainer<Key, Value>::IsEmpty() const
{
	return map.IsEmpty();
}

template <class Key, class Value>
void mdlContainer<Key, Value>::Clear()
{
	map.Clear();
}

template <class Key, class Value>
int mdlContainer<Key, Value>::Size() const
{
	return map.Size();
}

template <class Key, class Value>
Value& mdlContainer<Key, Value>::Get(const Key& key)
{
	return map.Get(key).Get();
}

template <class Key, class Value>
const Value& mdlContainer<Key, Value>::ConstGet(const Key& key) const
{
	return map.ConstGet(key).ConstGet();
}

template <class Key, class Value>
cowList<Key> mdlContainer<Key, Value>::Keys() const
{
	cowList<Key> result = cowMapUtils<Key, cowArrayCOW<Value, cowVirtual<Value> > >::cowKeys(map);
	result.Sort();
	return result;
}

template <class Key, class Value>
cowMap<Key, cowArrayCOW<Value, cowVirtual<Value> > >& mdlContainer<Key, Value>::GetMap()
{
	return map;
}
template <class Key, class Value>
const cowMap<Key, cowArrayCOW<Value, cowVirtual<Value> > >& mdlContainer<Key, Value>::ConstGetMap() const
{
	return map;
}

template <class Key, class Value>
mdlContainerIT<Key, Value>::mdlContainerIT(const mdlContainer<Key, Value>& map)
	: m(map), iter(m.Keys())
{

}

#endif