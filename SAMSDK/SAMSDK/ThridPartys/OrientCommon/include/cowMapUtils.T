#ifndef cowMapUtils_T
#define cowMapUtils_T

#include <cowMapUtils.h>
#include <cowMap.h>

template<class Key, class Value>
cowList<Key> cowMapUtils<Key, Value>::cowKeys(const cowMap<Key, Value>& map)
{
	cowList<Key> result;

	cowConstMapIterator<Key, Value> iter(map);
	iter.First();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentKey());
		iter.Next();
	}
	return result;
}

template<class Key, class Value>
cowList<Value> cowMapUtils<Key, Value>::cowValues(const cowMap<Key, Value>& map)
{
	cowList<Value> result;

	cowConstMapIterator<Key,Value> iter(map);
	iter.First();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentValue());
		iter.Next();
	}
	return result;
}

#endif