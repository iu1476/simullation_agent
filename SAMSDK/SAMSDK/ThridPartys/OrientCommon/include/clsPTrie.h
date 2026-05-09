#ifndef clsPTrie_h
#define clsPTrie_h

#include <sys/types.h>

// Begin local includes

// End local includes

///////////////////////////////////////////////////////////////////////////////

template <class K, class V, int S>
class clsPTrieLeafNode;

template <class K, class V, int S>
class clsPTrie;

template <class K, class V, int S>
class clsPTrieIter;

///////////////////////////////////////////////////////////////////////////////

template <class K, int S> 
class clsPTrieKey
{
public:
    clsPTrieKey() { for (int i = 0; i < S; i++) m_Key[i] = 0; };
    clsPTrieKey(const K& key) { GetKey(m_Key, key); };

    inline clsPTrieKey<K, S>& operator= (const K& key)
    {
        GetKey(m_Key, key);
        return *this;
    };

    inline clsPTrieKey<K, S>& operator= (const clsPTrieKey<K, S>& src)
    {
        if (this != &src)
        {
            for (int i = 0; i < S; i++) m_Key[i] = src.m_Key[i];
        }
        return *this;
    };

    inline void Zero() { for (int i = 0; i < S; i++) m_Key[i] = 0; };

    inline int BitSet(int bit) const
    {
        return m_Key[bit / (sizeof(unsigned int) * 8)] >> bit % (sizeof(unsigned int) * 8) & 1;
    };

    inline int FirstBit(int start, const clsPTrieKey<K, S>& key) const
    {
        int bi = start % (sizeof(unsigned int) * 8);
        int wi = start / (sizeof(unsigned int) * 8);

        while (wi >= 0)
        {
            unsigned int wd = m_Key[wi] ^ key.m_Key[wi];

            for (; bi >= 0; bi--, start--)
            {
                if (wd >> bi & 1)
                    return start;
            }

            wi--;
            bi = sizeof(unsigned int) * 8 - 1;
        }

        return -1;
    };

private:
    unsigned int m_Key[S];
};

//////////////////////////////////////////////////////////////////////////////
// An instance of this template should never be allocated, the derived class
// has and must have its own new and delete operators
template <class K, class V, int S>
class clsPTrieNode
{
public:
    virtual ~clsPTrieNode();

    virtual const V* Locate(const clsPTrie<K, V, S>& trie, const K& key) const = 0;
    virtual int Insert(clsPTrie<K, V, S>& trie, const K& key, const V& value) = 0;
    virtual clsPTrieNode<K, V, S>* Remove(clsPTrie<K, V, S>& trie, const K& key) = 0;

    virtual int Next(clsPTrieIter<K, V, S>& iter) const = 0;

private:
};

///////////////////////////////////////////////////////////////////////////////

template <class K, class V, int S>
class clsPTrieInternalNode : public clsPTrieNode<K, V, S>
{
public:
    clsPTrieInternalNode(int bit, clsPTrieNode<K, V, S>* set, clsPTrieNode<K, V, S>* clear);
    virtual ~clsPTrieInternalNode();

    virtual const V* Locate(const clsPTrie<K, V, S>& trie, const K& key) const;
    virtual int Insert(clsPTrie<K, V, S>& trie, const K& key, const V& value);
    virtual clsPTrieNode<K, V, S>* Remove(clsPTrie<K, V, S>& trie, const K& key);

    virtual int Next(clsPTrieIter<K, V, S>& iter) const;

private:
    int m_Bit; // 8, 2
    clsPTrieNode<K, V, S>* m_Set; // 16, 2
    clsPTrieNode<K, V, S>* m_Clear; // 24, 3
};
///////////////////////////////////////////////////////////////////////////////

template <class K, class V, int S>
class clsPTrieLeafNode : public clsPTrieNode<K, V, S>
{
public:
    clsPTrieLeafNode(const K& key, const V& value);
    virtual ~clsPTrieLeafNode();

    virtual const V* Locate(const clsPTrie<K, V, S>& trie, const K& key) const;
    virtual int Insert(clsPTrie<K, V, S>& trie, const K& key, const V& value);
    virtual clsPTrieNode<K, V, S>* Remove(clsPTrie<K, V, S>& trie, const K& key);

    virtual int Next(clsPTrieIter<K, V, S>& iter) const;

    inline const K& Key() const { return m_Key; };
    inline const V& Value() const { return m_Value; };

private:
    K m_Key; // 8
    V m_Value;
};

///////////////////////////////////////////////////////////////////////////////

template <class K, class V, int S>
class clsPTrie
{
public:
    clsPTrie();
    ~clsPTrie();

    inline int Size(void) const { return m_Size; };

    const V& Insert(const K& key, const V& value);
    void Remove(const K& key);
    const V& ConstGet(const K& key) const;
    const V* ConstGetPtr(const K& key) const;
    int IsMember(const K& key) const;

    void Clear();

    void Next(clsPTrieIter<K, V, S>& iter) const;

private:
    friend class clsPTrieLeafNode<K, V, S>;
    friend class clsPTrieInternalNode<K, V, S>;

    inline void SetItem(clsPTrieLeafNode<K, V, S>* item) { m_Item = item; };
    inline void IncSize() { m_Size++; };
    inline void DecSize() { m_Size--; };

    int m_Size; // 0, 0
    clsPTrieKey<K, S> m_Key; // 4, 1
    clsPTrieNode<K, V, S>* m_Head; // 8, 1
    clsPTrieLeafNode<K, V, S>* m_Item; // 16, 2

    clsPTrie(const clsPTrie<K, V, S>&);
    clsPTrie<K, V, S>& operator=(const clsPTrie<K, V, S>&);
};

///////////////////////////////////////////////////////////////////////////////

template <class K, class V, int S>
class clsPTrieIter
{
public:
    clsPTrieIter(const clsPTrie<K, V, S>& mTrie);

    void First();
    void Next();
    int IsDone() const;

    const V& CurrentValue() const;
    const K& CurrentKey() const;

private:
    friend class clsPTrieInternalNode<K, V, S>;
    friend class clsPTrieLeafNode<K, V, S>;

    clsPTrieKey<K, S> m_Key; // 0
    const clsPTrieLeafNode<K, V, S>* m_Item; // 8, 1
    const clsPTrie<K, V, S>& m_MTrie; // 16, 2
};

// Use the DECL macro in the header file
#define CLS_PTRIE_DECL(KEY, VALUE, SIZE, NAME)\
typedef clsPTrie<KEY,VALUE,SIZE> NAME;

#define CLS_PTRIE_ITER_DECL(KEY, VALUE, SIZE, NAME)\
typedef clsPTrieIter<KEY,VALUE,SIZE> NAME;

// Instantiator, this goes in the .C file, don't forget to include the template
// file

#define CLS_PTRIE_IMPL(KEY, VALUE, SIZE)\
template class clsPTrieKey<KEY, SIZE>;\
template class clsPTrieNode<KEY,VALUE,SIZE>;\
template class clsPTrieInternalNode<KEY,VALUE,SIZE>;\
template class clsPTrieLeafNode<KEY,VALUE,SIZE>;\
template class clsPTrie<KEY,VALUE,SIZE>;

#define CLS_PTRIE_ITER_IMPL(KEY, VALUE, SIZE)\
template class clsPTrieIter<KEY,VALUE,SIZE>;

#endif