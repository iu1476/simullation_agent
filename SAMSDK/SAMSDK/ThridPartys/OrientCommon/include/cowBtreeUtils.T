#ifndef cowBtreeUtils_T
#define cowBtreeUtils_T

#include <cowBtreeUtils.h>
#include <cowBtree.h>

template<class Key, class Value>
cowList<Key> cowBtreeUtils<Key, Value>::cowKeys(const cowBtree<Key, Value>& btree)
{
	cowList<Key> result;
	cowBtreeIterator<Key, Value> iter(btree);
	iter.Last();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentKey());
		iter.Previous();
	}
	return result;
}



template<class Key, class Value>
cowList<Value> cowBtreeUtils<Key, Value>::cowValues(const cowBtree<Key, Value>& btree)
{
	cowList<Value> result;
	cowBtreeIterator<Key, Value> iter(btree);
	iter.Last();
	while (!iter.IsDone())
	{
		result.Append(iter.CurrentValue());
		iter.Previous();
	}
	return result;
}

#endif // !cowBtreeUtils_T
