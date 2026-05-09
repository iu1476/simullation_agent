#ifndef clsPTrie_T
#define clsPTrie_T

#include <clsPTrie.h>

template <class K, class V, int S>
clsPTrieNode<K, V, S>::~clsPTrieNode()
{
	// do nothing
}

template <class K, class V, int S>
clsPTrieInternalNode<K, V, S>::clsPTrieInternalNode(int bit, clsPTrieNode<K, V, S>* set, clsPTrieNode<K, V, S>* clear)
	:	clsPTrieNode<K, V, S>(),
		m_Bit(bit),
		m_Set(set),
		m_Clear(clear)
{

}

template <class K, class V, int S>
clsPTrieInternalNode<K, V, S>::~clsPTrieInternalNode()
{
	if (m_Set)
		delete m_Set;

	if (m_Clear)
		delete m_Clear;
}

template <class K, class V, int S>
const V* clsPTrieInternalNode<K, V, S>::Locate(const clsPTrie<K, V, S>& trie, const K& key) const
{
	if (trie.m_Key.BitSet(m_Bit) != 0)
		return m_Set->Locate(trie, key);
	else
		return m_Clear->Locate(trie, key);
}

template <class K, class V, int S>
int clsPTrieInternalNode<K, V, S>::Insert(clsPTrie<K, V, S>& trie, const K& key, const V& value)
{
	if (trie.m_Key.BitSet(m_Bit) != 0)
	{
		int bit = m_Set->Insert(trie, key, value);
		if (bit > m_Bit)
			return bit;

		clsPTrieLeafNode<K, V, S>* item = new clsPTrieLeafNode<K, V, S>(key, value);
		trie.IncSize();
		trie.SetItem(item);

		if (trie.m_Key.BitSet(bit) != 0)
			m_Set = new clsPTrieInternalNode<K, V, S>(bit, item, m_Set);
		else
			m_Set = new clsPTrieInternalNode<K, V, S>(bit, m_Set, item);
	}
	else
	{
		int bit = m_Clear->Insert(trie, key, value);
		if (bit > m_Bit)
			return bit;

		clsPTrieLeafNode<K, V, S>* item = new clsPTrieLeafNode<K, V, S>(key, value);
		trie.IncSize();
		trie.SetItem(item);

		if (trie.m_Key.BitSet(bit) != 0)
			m_Clear = new clsPTrieInternalNode<K, V, S>(bit, item, m_Clear);
		else
			m_Clear = new clsPTrieInternalNode<K, V, S>(bit, m_Clear, item);
	}

	return sizeof(unsigned int) * 8 * S;
}

template <class K, class V, int S>
clsPTrieNode<K, V, S>* clsPTrieInternalNode<K, V, S>::Remove(clsPTrie<K, V, S>& trie, const K& key)
{
	if (trie.m_Key.BitSet(m_Bit) != 0)
	{
		clsPTrieNode<K, V, S>* item = m_Set->Remove(trie, key);
		if (item != m_Set)
		{
			delete m_Set;
			m_Set = item;

			if (!item)
			{
				clsPTrieNode<K, V, S>* result = m_Clear;
				m_Clear = 0;
				return result;
			}
		}
	}
	else
	{
		clsPTrieNode<K, V, S>* item = m_Clear->Remove(trie, key);
		if (item != m_Clear)
		{
			delete m_Clear;
			m_Clear = item;

			if (!item)
			{
				clsPTrieNode<K, V, S>* result = m_Set;
				m_Set = 0;
				return result;
			}
		}
	}

	return this;
}

template <class K, class V, int S>
int clsPTrieInternalNode<K, V, S>::Next(clsPTrieIter<K, V, S>& iter) const
{
	int bit;

	if (iter.m_Key.BitSet(m_Bit) != 0 || !m_Clear->Next(iter))
		bit = m_Set->Next(iter);
	else
		bit = 1;

	return bit;
}

template <class K, class V, int S>
clsPTrieLeafNode<K, V, S>::clsPTrieLeafNode(const K& key, const V& value)
	:	m_Key(key),
		m_Value(value)
{

}

template <class K, class V, int S>
clsPTrieLeafNode<K, V, S>::~clsPTrieLeafNode()
{
	// do nothing
}

template <class K, class V, int S>
const V* clsPTrieLeafNode<K, V, S>::Locate(const clsPTrie<K, V, S>& trie, const K& key) const
{
	if (m_Key == key)
		return &m_Value;
	else
		return 0;
}
template <class K, class V, int S>
int clsPTrieLeafNode<K, V, S>::Insert(clsPTrie<K, V, S>& trie, const K& key, const V& value)
{
	int result;

	if (m_Key == key)
	{
		m_Value = value;
		trie.m_Item = this;
		result = sizeof(unsigned int) * 8 * S;
	}
	else
	{
		int start = sizeof(unsigned int) * 8 * S - 1;
		result = trie.m_Key.FirstBit(start, m_Key);
	}

	return result;
}

template <class K, class V, int S>
clsPTrieNode<K, V, S>* clsPTrieLeafNode<K, V, S>::Remove(clsPTrie<K, V, S>& trie, const K& key)
{
	if (m_Key != key)
		return this;

	trie.DecSize();

	return 0;
}

template <class K, class V, int S>
int clsPTrieLeafNode<K, V, S>::Next(clsPTrieIter<K, V, S>& iter) const
{
	int result;

	if (iter.m_Item)
	{
		iter.m_Item = 0;
		iter.m_Key.Zero();
		result = 0;
	}
	else
	{
		iter.m_Item = this;
		iter.m_Key = m_Key;
		result = 1;
	}

	return result;
}

template <class K, class V, int S>
clsPTrie<K, V, S>::clsPTrie()
	: m_Size(0), m_Head(0), m_Item(0)
{

}

template <class K, class V, int S>
clsPTrie<K, V, S>::~clsPTrie()
{
	if (m_Head)
	{
		delete m_Head;
		m_Size = 0;
		m_Head = 0;
	}
}

template <class K, class V, int S>
const V& clsPTrie<K, V, S>::Insert(const K& key, const V& value)
{
	if (m_Head)
	{
		m_Key = key;
		int bit = m_Head->Insert(*this, key, value);
		if (bit < sizeof(unsigned int) * 8 * S)
		{
			++m_Size;

			m_Item = new clsPTrieLeafNode<K, V, S>(key, value);

			clsPTrieNode<K, V, S>* set;
			clsPTrieNode<K, V, S>* clear;

			if (m_Key.BitSet(bit) != 0)
			{
				set = m_Item;
				clear = m_Head;
			}
			else
			{
				set = m_Head;
				clear = m_Item;
			}
			m_Head = new clsPTrieInternalNode<K, V, S>(bit, set, clear);
		}
	}
	else
	{
		++m_Size;
		m_Item = new clsPTrieLeafNode<K, V, S>(key, value);

		m_Head = m_Item;
	}

	return m_Item->Value();
}
template <class K, class V, int S>
void clsPTrie<K, V, S>::Remove(const K& key)
{
	m_Key = key;

	if (m_Head)
	{
		clsPTrieNode<K, V, S>* node = m_Head->Remove(*this, key);
		if (node != m_Head)
		{
			delete m_Head;
			m_Head = node;
		}
	}
}

template <class K, class V, int S>
const V& clsPTrie<K, V, S>::ConstGet(const K& key) const
{
	const_cast<clsPTrie<K, V, S>*>(this)->m_Key = key;
	return *m_Head->Locate(*this, key);
}
template <class K, class V, int S>
const V* clsPTrie<K, V, S>::ConstGetPtr(const K& key) const
{
	const_cast<clsPTrie<K, V, S>*>(this)->m_Key = key;

	if (m_Head)
		return m_Head->Locate(*this, key);
	else
		return 0;
}

template <class K, class V, int S>
int clsPTrie<K, V, S>::IsMember(const K& key) const
{
	const_cast<clsPTrie<K, V, S>*>(this)->m_Key = key;
	return m_Head && m_Head->Locate(*this, key);
}

template <class K, class V, int S>
void clsPTrie<K, V, S>::Clear()
{
	if (m_Head)
	{
		delete m_Head;
		m_Size = 0;
		m_Head = 0;
	}
}


template <class K, class V, int S>
void clsPTrie<K, V, S>::Next(clsPTrieIter<K, V, S>& iter) const
{
	if (m_Head)
		m_Head->Next(iter);
}

template <class K, class V, int S>
clsPTrieIter<K, V, S>::clsPTrieIter(const clsPTrie<K, V, S>& mTrie)
	:	m_Item(0), m_MTrie(mTrie)
{

}

template <class K, class V, int S>
void clsPTrieIter<K, V, S>::First()
{
	m_Key.Zero();
	m_Item = 0;
	m_MTrie.Next(*this);
}

template <class K, class V, int S>
void clsPTrieIter<K, V, S>::Next()
{
	m_MTrie.Next(*this);
}

template <class K, class V, int S>
int clsPTrieIter<K, V, S>::IsDone() const
{
	return m_Item == 0;
}

template <class K, class V, int S>
const V& clsPTrieIter<K, V, S>::CurrentValue() const
{
	return m_Item->Value();
}
template <class K, class V, int S>
const K& clsPTrieIter<K, V, S>::CurrentKey() const
{
	return m_Item->Key();
}

template<>
clsPTrieKey<int, 1>::clsPTrieKey(const int& key);

template<>
clsPTrieKey<int, 1>& clsPTrieKey<int, 1>::operator=(const int& key);
#endif