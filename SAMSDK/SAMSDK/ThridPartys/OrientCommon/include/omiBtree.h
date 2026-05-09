#ifndef omiBtree_h
#define omiBtree_h

//
// Includes
//

// Begin local includes
#include <qglobal.h>

//
// Forward declarations
//
template <class Key, class Value>
class omiBtreeIterator;

template <class Key, class Value>
class omiBtree;


//
// Class definition
//

/////////////////////////////////////////////
// DNOTE: This class represent a Many:One omiBtree.
/////////////////////////////////////////////
template <class Key, class Value>
class omiBtreeNode
{
public:
    omiBtreeNode(const Key& key, const Value& value);
    ~omiBtreeNode();

    bool Insert(const Key& key, const Value& value);
    bool Remove(const Key& key, omiBtreeNode<Key, Value>& parent);

    omiBtreeNode<Key, Value>* Find(const Key&) const;

    int MaxDepth() const { return maxDepth; }

    omiBtreeNode<Key, Value>* Balance();

    const Value& ConstGetValue() const { return nodeValue; }
    Value& GetValue() { return nodeValue; }

    const Key& ConstGetKey() const { return nodeKey; }

private:
    omiBtreeNode(const omiBtreeNode<Key, Value>&);

    Value  nodeValue;
    Key    nodeKey;
    omiBtreeNode<Key, Value>* leftNode;
    omiBtreeNode<Key, Value>* rightNode;
    int                      maxDepth;

    void RemoveNode(omiBtreeNode<Key, Value>* ptr,
        omiBtreeNode<Key, Value>* replacement);

    void SetMaxDepth()
    {
        int depth = leftNode != 0 ? leftNode->MaxDepth() + 1 : 0;
        maxDepth = rightNode != 0 ? rightNode->MaxDepth() + 1 : 0;
        if (depth > maxDepth) maxDepth = depth;
    }

    friend class omiBtree<Key, Value>;
    friend class omiBtreeIterator<Key, Value>;

};


template <class Key, class Value>
class omiBtree
{

public:

    omiBtree();
    omiBtree(const omiBtree<Key, Value>& tree);
    ~omiBtree();

    ////////////////////
    // Basic
    bool Remove(const Key&);
    bool Insert(const Key&, const Value&);

    ////////////////////
    // Lookup a value:
    const Value& ConstGet(const Key& key) const
    {
        omiBtreeNode<Key, Value>* node;
        if (treeNode) {
            node = treeNode->Find(key);
            if (node)
                return node->ConstGetValue();
        }
        return nullValue;
    }

    ////////////////////
    // Access a value
    Value& Get(const Key& key)
    {
        omiBtreeNode<Key, Value>* node;
        if (treeNode) {
            node = treeNode->Find(key);
            if (node)
                return node->GetValue();
        }
        return nullValue;
    }

    ////////////////////
    // Test membership
    bool IsMember(const Key& key) const
    {
        if (treeNode && treeNode->Find(key))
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
    Value GetNullValue();

    int Depth() { return treeNode != 0 ? treeNode->MaxDepth() : 0; }

    //Deep copy of this
    omiBtree<Key, Value>* Copy() const;
    omiBtree<Key, Value>& operator=(const omiBtree<Key, Value>&);

private:

    friend class omiBtreeIterator<Key, Value>;

    typedef omiBtreeNode<Key, Value> omiBtreeNodeInst;

    omiBtreeNode<Key, Value>* treeNode;
    int nodeCount;
    Value nullValue;

};

template <class Key, class Value>
class omiBtreeNodeLink
{
public:
    omiBtreeNodeLink(omiBtreeNode<Key, Value>* node,
        omiBtreeNodeLink<Key, Value>* link) :
        theNode(node),
        nextLink(link)
    {
    }
    ~omiBtreeNodeLink() {}

    omiBtreeNode<Key, Value>* Node() { return theNode; }

    omiBtreeNodeLink<Key, Value>* Next() { return nextLink; }
private:
    omiBtreeNode<Key, Value>* theNode;
    omiBtreeNodeLink<Key, Value>* nextLink;
};



template <class Key, class Value>
class omiBtreeIterator
{
public:
    omiBtreeIterator(const omiBtree<Key, Value>& tree);

    ~omiBtreeIterator();

    void First();

    void Next();

    void Last();

    void Previous();

    const Value& CurrentValue() { return nodeStack->Node()->ConstGetValue(); }

    const Key& CurrentKey() { return nodeStack->Node()->ConstGetKey(); }

    bool IsDone() const
    {
        if (nodeStack == 0)
            return true;
        else
            return false;
    }


private:
    const omiBtree<Key, Value>& treeRef;

    omiBtreeNodeLink<Key, Value>* nodeStack;

    void Push(omiBtreeNode<Key, Value>* node)
    {
        nodeStack = new omiBtreeNodeLink<Key, Value>(node, nodeStack);
    }
    void Pop()
    {
        omiBtreeNodeLink<Key, Value>* tmp = nodeStack;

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

#define OMIBTREE_IMPL( KEY, VALUE, NAME ) \
template class omiBtreeNode<KEY,VALUE>; \
template class omiBtree<KEY,VALUE>; \
template class omiBtreeNodeLink<KEY,VALUE>; \
template class omiBtreeIterator<KEY,VALUE>;

#define OMIBTREE_DECL( KEY, VALUE, NAME ) \
typedef omiBtree<KEY,VALUE> NAME; \
typedef omiBtreeIterator<KEY,VALUE> NAME ## IT; \
typedef omiBtreeIterator<KEY,VALUE> NAME ## SIT;

#endif
