/* -*- mode: c++ -*- */

#ifndef cowBtree_h
#define cowBtree_h

//
// Includes
//
#include <assert.h>

// Begin local includes
#include <qglobal.h>
#include <cowCOW.h>

//
// Forward declarations
//
template <class Key, class Value>
class cowBtreeIterator;

template <class Key, class Value>
class cowBtree;


//
// Class definition
//

/////////////////////////////////////////////
// DNOTE: This class represent a Many:One cowBtree.
/////////////////////////////////////////////
template <class Key, class Value>
class cowBtreeNode
{
public:

    typedef cowCOW<cowBtreeNode<Key, Value>,
        cowDirect<cowBtreeNode<Key, Value> > > cowBtreeNodeCow;

    cowBtreeNode(const Key& key, const Value& value);
    cowBtreeNode(const cowBtreeNode<Key, Value>& node);
    ~cowBtreeNode();

    bool InsertUnlessMember(const Key& key, const Value& value);
    bool Remove(const Key& key, cowBtreeNode<Key, Value>& parent);

    const cowBtreeNode<Key, Value>* ConstFind(const Key&) const;
    cowBtreeNode<Key, Value>* Find(const Key&);

    int MaxDepth() const { return maxDepth; }

    cowBtreeNodeCow* Balance(cowBtreeNodeCow* cowofthis);

    const Value& ConstGetValue() const { return nodeValue; }
    Value& GetValue() { return nodeValue; }
    const Key& ConstGetKey() const { return nodeKey; }

private:
    Value  nodeValue;
    Key    nodeKey;
    cowBtreeNodeCow* leftNode;
    cowBtreeNodeCow* rightNode;
    int                      maxDepth;

    void RemoveNode(cowBtreeNode<Key, Value>* ptr,
        cowBtreeNodeCow* replacement);

    void SetMaxDepth()
    {
        int depth = leftNode != 0 ? leftNode->ConstGet().MaxDepth() + 1 : 0;
        maxDepth = rightNode != 0 ? rightNode->ConstGet().MaxDepth() + 1 : 0;
        if (depth > maxDepth) maxDepth = depth;
    }

    friend class cowBtree<Key, Value>;
    friend class cowBtreeIterator<Key, Value>;

};


template <class Key, class Value>
class cowBtree
{

public:

    cowBtree();
    cowBtree(const cowBtree<Key, Value>&);
    ~cowBtree();

    const cowBtree<Key, Value>& operator=(const cowBtree<Key, Value>&);
    cowBtree<Key, Value>* Copy() const;

    ////////////////////
    // Basic
    bool Remove(const Key&);
    bool InsertUnlessMember(const Key&, const Value&);

    ////////////////////
    // Lookup a value:
    const Value& ConstGet(const Key& key) const
    {
        const cowBtreeNode<Key, Value>* node = ConstFind(key);
        if (node)
            return node->ConstGetValue();
        return nullValue;
    }

    ////////////////////
    // Access a value
    Value& Get(const Key& key)
    {
        cowBtreeNode<Key, Value>* node = Find(key);

        if (node)
            return node->GetValue();
        return nullValue;
    }

    ////////////////////
    // Test membership
    bool IsMember(const Key& key) const
    {
        if (ConstFind(key) != 0)
            return true;
        else
            return false;
    }

    // Return Size of Map
    int  Size() const { return nodeCount; };

    // Is Map empty?
    bool IsEmpty() const
    {
        if (nodeCount == 0)
            return true;
        else
            return false;
    }


    // Clear the Map
    void Clear()
    {
        delete treeNode;
        treeNode = 0;
        nodeCount = 0;
    }

    void SetNullValue(const Value& value) { nullValue = value; }

    int Depth() const { return treeNode ? treeNode->ConstGet().MaxDepth() : 0; }

private:
    typedef cowCOW<cowBtreeNode<Key, Value>,
        cowDirect<cowBtreeNode<Key, Value> > > cowBtreeNodeCow;

    typedef cowBtreeNode<Key, Value> cow_BtreeNodeInst;

    friend class cowBtreeIterator<Key, Value>;

    const cowBtreeNode<Key, Value>* ConstFind(const Key& key) const;

    cowBtreeNode<Key, Value>* Find(const Key& key);

    cowBtreeNodeCow* treeNode;
    int nodeCount;
    Value nullValue;

};

template <class Key, class Value>
class cowBtreeNodeLink
{
public:
    typedef cowCOW<cowBtreeNode<Key, Value>,
        cowDirect<cowBtreeNode<Key, Value> > > cowBtreeNodeCow;

    cowBtreeNodeLink(const cowBtreeNodeCow* node,
        cowBtreeNodeLink<Key, Value>* link) :
        theNodeCow(node),
        nextLink(link)
    {
    }
    ~cowBtreeNodeLink() {}

    const cowBtreeNodeCow* Node() { return theNodeCow; }

    cowBtreeNodeLink<Key, Value>* Next() { return nextLink; }
private:
    const cowBtreeNodeCow* theNodeCow;
    cowBtreeNodeLink<Key, Value>* nextLink;
};



template <class Key, class Value>
class cowBtreeIterator
{

public:
    cowBtreeIterator(const cowBtree<Key, Value>& tree);

    ~cowBtreeIterator();

    void First();

    void Next();

    void Last();

    void Previous();

    const Value& CurrentValue() const { return nodeStack->Node()->ConstGet().ConstGetValue(); }

    const Key& CurrentKey() const { return nodeStack->Node()->ConstGet().ConstGetKey(); }

    bool IsDone() const
    {
        if (nodeStack == 0)
            return true;
        else
            return false;
    }


private:
    typedef cowCOW<cowBtreeNode<Key, Value>,
        cowDirect<cowBtreeNode<Key, Value> > > cowBtreeNodeCow;

    const cowBtree<Key, Value>& treeRef;

    cowBtreeNodeLink<Key, Value>* nodeStack;

    void Push(const cowBtreeNodeCow* node)
    {
        nodeStack = new cowBtreeNodeLink<Key, Value>(node, nodeStack);
    }
    void Pop()
    {
        cowBtreeNodeLink<Key, Value>* tmp = nodeStack;

        if (tmp)
        {
            nodeStack = tmp->Next();
            delete tmp;
        }
    }
    void ClearStack()
    {
        while (nodeStack) Pop();
    }

};


#define COWBTREE_IMPL( KEY, VALUE, NAME ) \
template class cowBtreeNode<KEY,VALUE>; \
COWCOW_IMPL( NAME ## ND ); \
template class cowBtree<KEY,VALUE>; \
template class cowBtreeNodeLink<KEY,VALUE>; \
template class cowBtreeIterator<KEY,VALUE>;

#define COWBTREE_DECL( KEY, VALUE, NAME ) \
typedef cowBtreeNode<KEY,VALUE> NAME ## ND; \
COWCOW_DECL( NAME ## ND ); \
typedef cowBtree<KEY,VALUE> NAME; \
typedef cowBtreeIterator<KEY,VALUE> NAME ## IT; \
typedef cowBtreeIterator<KEY,VALUE> NAME ## SIT;

#endif