#ifndef cowMap_T
#define cowMap_T

#include <cowCOW.T>
#include <cowMap.h>

template <class Key, class Value>
bool cowMap<Key, Value>::Remove(const Key& key)
{
	bool result = IsMember(key);

	if (result)
	{
		NodePtr* nodePtr = &head;
		cowMapNode<Key, Value>* node = &nodePtr->Get();

		int bit = 0;
		while (node->key != key)
		{
			if (cowMapBit(key, bit++))
				nodePtr = &node->r;
			else
				nodePtr = &node->l;

			node = &nodePtr->Get();
		}
		while (true)
		{
			const cowMapNode<Key, Value>* v15 = &nodePtr->ConstGet();
			if (v15->r.IsNull() && v15->l.IsNull())
				break;
			
			cowMapNode<Key, Value>* v20 = &nodePtr->Get();
			if (v20->r.HasValue())
			{
				nodePtr = &v20->r;
				(*v20).key = v20->r.ConstGet().key;
				(*v20).val = v20->r.ConstGet().val;
			}
			else
			{
				nodePtr = &v20->l;
				(*v20).key = v20->l.ConstGet().key;
				(*v20).val = v20->l.ConstGet().val;
			}
		}

		*nodePtr = 0;
		--size;
		result = true;
	}
	return result;
}

template <class Key, class Value>
bool cowMap<Key, Value>::Insert(const Key& key, const Value& val)
{
	NodePtr* nodePtr = &head;
	int bit = 0;
	while (nodePtr->HasValue())
	{
		cowMapNode<Key, Value>& node = nodePtr->Get();

		if (node.key == key)
		{
			node.val = val;
			return true;
		}
		if (cowMapBit(key, bit++))
			nodePtr = &node.r;
		else
			nodePtr = &node.l;
	}

	*nodePtr = new cowMapNode<Key, Value>(key, val);
	++size;

	return true;
}

template <class Key, class Value>
const Value& cowMap<Key, Value>::ConstGet(const Key& key) const
{
	NodePtr ptr = head;
	int bit = 0;
	while (ptr.HasValue())
	{
		if (ptr.ConstGet().key == key)
			break;

		ptr = cowMapBit(key, bit++) ? ptr.ConstGet().r : ptr.ConstGet().l;
	}

	return ptr.ConstGet().val;
}

template <class Key, class Value>
Value& cowMap<Key, Value>::Get(const Key& key)
{
	NodePtr* ptr;
	int bit = 0;
	for (ptr = &head; ptr->HasValue(); ptr = cowMapBit(key, bit++) ? &(ptr->Get().r) : &(ptr->Get().l))
	{
		if (ptr->ConstGet().key == key)
			break;
	}

	return ptr->Get().val;
}

template <class Key, class Value>
bool cowMap<Key, Value>::IsMember(const Key& key) const
{
	const cowMapNode<Key, Value>* ptr = &(head.ConstGet());
	int bit = 0;
	while (ptr)
	{
		if (ptr->key == key)
			return true;

		const NodePtr* childPtr = cowMapBit(key, bit++) ? &(ptr->r) : &(ptr->l);

		if (!childPtr)
			return false;

		ptr = &(childPtr->ConstGet());
	}
	return false;
}


template <class Key, class Value>
cowConstMapIterator<Key, Value>::~cowConstMapIterator()
{
	if (nodes)
		free(nodes);
}

template <class Key, class Value>
void cowConstMapIterator<Key, Value>::First()
{
	if (nodes)
		free(nodes);

	int idx = 0;
	nodes = (cowMapNode<Key, Value>**)malloc((map.Size() + 1) * sizeof(cowMapNode<Key, Value>*));
	
	const cowMapNode<Key, Value>* node = &map.head.ConstGet();

	if (node)
	{
		*(nodes + (idx++)) = const_cast<cowMapNode<Key, Value>*>(node);
		Nodes(node->l, idx);
		Nodes(node->r, idx);
	}
	*(nodes + map.Size()) = 0;
	index = 0;
}

template <class Key, class Value>
void cowConstMapIterator<Key, Value>::Nodes(const NodePtr& nodePtr, int& idx)
{
	const cowMapNode<Key, Value>* node = &nodePtr.ConstGet();
	while (node)
	{
		*(nodes + (idx++)) = const_cast<cowMapNode<Key, Value>*>(node);
		Nodes(node->l, idx);
		node = &(node->r.ConstGet());
	}
}

template <class Key, class Value>
cowConstMapSortedIt<Key, Value>::~cowConstMapSortedIt()
{
	if (nodes)
		free(nodes);
}

template <class Key, class Value>
void cowConstMapSortedIt<Key, Value>::First()
{

	if (nodes)
		free(nodes);

	int idx = 0;
	nodes = (cowMapNode<Key, Value>**)malloc((map.Size() + 1) * sizeof(cowMapNode<Key, Value>*));

	const cowMapNode<Key, Value>* node = &map.head.ConstGet();

	if (node)
	{
		*(nodes + (idx++)) = const_cast<cowMapNode<Key, Value>*>(node);
		Nodes(node->l, idx);
		Nodes(node->r, idx);
	}
	*(nodes + map.Size()) = 0;

	qsort(nodes, idx, sizeof(cowMapNode<Key, Value>*), compar);

	index = 0;
}

template <class Key, class Value>
void cowConstMapSortedIt<Key, Value>::Nodes(const NodePtr& nodePtr, int& idx)
{
	const cowMapNode<Key, Value>* node = &nodePtr.ConstGet();
	while (node)
	{
		*(nodes + (idx++)) = const_cast<cowMapNode<Key, Value>*>(node);
		Nodes(node->l, idx);
		node = &(node->r.ConstGet());
	}
}

template <class Key, class Value>
int cowConstMapSortedIt<Key, Value>::AscSortCmp(const void* a, const void* b)
{
	if ((*(const cowMapNode<Key, Value>**)(a))->key <= (*(const cowMapNode<Key, Value>**)(b))->key)
	{
		if ((*(const cowMapNode<Key, Value>**)(a))->key == (*(const cowMapNode<Key, Value>**)(b))->key)
			return 0;
		else
			return -1;
	}
	else
	{
		return 1;
	}
}

template <class Key, class Value>
int cowConstMapSortedIt<Key, Value>::DescSortCmp(const void* a, const void* b)
{
	if ((*(const cowMapNode<Key, Value>**)(a))->key <= (*(const cowMapNode<Key, Value>**)(b))->key)
	{
		if ((*(const cowMapNode<Key, Value>**)(a))->key == (*(const cowMapNode<Key, Value>**)(b))->key)
			return 0;
		else
			return -1;
	}
	else
	{
		return 1;
	}
}

#endif