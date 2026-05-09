/* -*- mode: c++ -*- */
#ifndef cowBtree_T
#define cowBtree_T
//
// Includes
//

#include <assert.h>
#include <memory.h>


// Begin local includes

#include <cowBtree.h>
#include <cowBtreeCompare.h>

template <class Key, class Value>
cowBtreeNode<Key, Value>::~cowBtreeNode()
{
    if (leftNode) delete leftNode;
    if (rightNode) delete rightNode;
}

template <class Key, class Value>
cowBtree<Key, Value>::~cowBtree()
{
    if (treeNode) delete treeNode;
}

template <class Key, class Value>
cowBtreeNode<Key, Value>::cowBtreeNode(const Key& key, const Value& value) :
    nodeKey(key),
    nodeValue(value),
    leftNode(0),
    rightNode(0),
    maxDepth(0)
{
}

template <class Key, class Value>
cowBtreeNode<Key, Value>::cowBtreeNode(const cowBtreeNode<Key, Value>& node) :
    nodeKey(node.nodeKey),
    nodeValue(node.nodeValue),
    leftNode(0),
    rightNode(0),
    maxDepth(node.maxDepth)
{
    if (node.leftNode) leftNode = new cowBtreeNodeCow(*(node.leftNode));
    if (node.rightNode) rightNode = new cowBtreeNodeCow(*(node.rightNode));
}


#include <cowCOW.T>

template <class Key, class Value>
cowCOW<cowBtreeNode<Key, Value>, cowDirect<cowBtreeNode<Key, Value> > >*
cowBtreeNode<Key, Value>::Balance(cowBtreeNodeCow* cowofthis)
{
    int leftdepth = leftNode != 0 ? leftNode->ConstGet().MaxDepth() : 0;
    int rightdepth = rightNode != 0 ? rightNode->ConstGet().MaxDepth() : 0;

    int delta = rightdepth - leftdepth;

    if (delta > 1)
    {
        //shift to the left
        cowBtreeNodeCow* ptr = rightNode;
        cowBtreeNode<Key, Value>& node = ptr->Get();
        rightNode = node.leftNode;
        node.leftNode = cowofthis;
        SetMaxDepth();
        node.SetMaxDepth();
        return ptr;
    }
    else if (delta < -1)
    {
        //shift to the right
        cowBtreeNodeCow* ptr = leftNode;
        cowBtreeNode<Key, Value>& node = ptr->Get();
        leftNode = node.rightNode;
        node.rightNode = cowofthis;
        SetMaxDepth();
        node.SetMaxDepth();
        return ptr;
    }
    return 0;
}

template <class Key, class Value>
bool
cowBtreeNode<Key, Value>::InsertUnlessMember(const Key& key, const Value& value)
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison) return false; //cannot insert duplicate keys

    cowBtreeNodeCow*& childptr = (comparison > 0) ? rightNode : leftNode;
    bool retval;

    if (!childptr)
    {
        childptr = new cowBtreeNodeCow(new cowBtreeNode<Key, Value>(key, value));
        SetMaxDepth();
        return true;
    }

    cowBtreeNode<Key, Value>& child = childptr->Get(); //copy on non-const
    retval = child.InsertUnlessMember(key, value);
    if (retval)
    {
        cowBtreeNodeCow* ptr = 0;
        ptr = child.Balance(childptr);
        if (ptr)
            childptr = ptr;
        SetMaxDepth();
    }

    return retval;
}

template <class Key, class Value>
void
cowBtreeNode<Key, Value>::RemoveNode(cowBtreeNode<Key, Value>* ptr,
    cowBtreeNodeCow* replacement)
{
    if (rightNode && ((void*)ptr == ((void*)&(rightNode->ConstGet()))))
    {
        delete rightNode;
        rightNode = replacement;
    }
    else
    {
        delete leftNode;
        leftNode = replacement;
    }

    SetMaxDepth();
}

template <class Key, class Value>
bool
cowBtreeNode<Key, Value>::Remove(const Key& key,
    cowBtreeNode<Key, Value>& parent)
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison) {
        //this is the node to remove
        cowBtreeNodeCow* replacement;
        if (rightNode)
        {
            if (!leftNode)
                replacement = rightNode;
            else
            {
                // descend to the farthest left node of rightNode
                replacement = rightNode;
                cowBtreeNode<Key, Value>* node = this;
                cowBtreeNode <Key, Value>* repnode = &replacement->Get();
                while (repnode->leftNode)
                {
                    node = repnode;
                    replacement = repnode->leftNode;
                    repnode = &replacement->Get();
                }
                if (node != this)
                {
                    node->leftNode = repnode->rightNode;
                    repnode->rightNode = rightNode;
                    node->SetMaxDepth();
                }
                repnode->leftNode = leftNode;
                repnode->SetMaxDepth();
            }

        }
        else
            replacement = leftNode;

        leftNode = rightNode = 0;
        parent.RemoveNode(this, replacement);
        return true;
    }

    cowBtreeNodeCow*& childptr = (comparison > 0) ? rightNode : leftNode;

    if (childptr)
    {
        cowBtreeNode<Key, Value>& child = childptr->Get(); //copy on non-const
        bool retval;
        cowBtreeNodeCow* ptr;
        retval = child.Remove(key, *this);
        if (retval)
        {
            if (childptr)
            {
                ptr = childptr->Get().Balance(childptr);
                if (ptr)
                    childptr = ptr;
            }
            SetMaxDepth();
        }
        return retval;
    }

    return false;
}

template <class Key, class Value>
cowBtreeNode<Key, Value>*
cowBtreeNode<Key, Value>::Find(const Key& key)
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison)
        return this;  //found!!

    cowBtreeNodeCow*& childptr = (comparison > 0) ? rightNode : leftNode;

    if (childptr)
        return childptr->Get().Find(key);

    return 0;
}

template <class Key, class Value>
const cowBtreeNode<Key, Value>*
cowBtreeNode<Key, Value>::ConstFind(const Key& key) const
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison)
        return this;  //found!!

    cowBtreeNodeCow* const& childptr = (comparison > 0) ? rightNode : leftNode;

    if (childptr)
        return childptr->ConstGet().ConstFind(key);

    return 0;
}



//
// cowBtree class methods
//

template <class Key, class Value>
cowBtree<Key, Value>::cowBtree() :
    treeNode(0),
    nodeCount(0),
    nullValue()
{
}

template <class Key, class Value>
cowBtree<Key, Value>::cowBtree(const cowBtree<Key, Value>& tree) :
    treeNode(0),
    nodeCount(tree.nodeCount),
    nullValue(tree.nullValue)
{

    if (tree.treeNode)
    {
        treeNode = new cowBtreeNodeCow(*tree.treeNode);
    }
}

template <class Key, class Value>
const cowBtree<Key, Value>&
cowBtree<Key, Value>::operator=(const cowBtree<Key, Value>& tree)
{
    if (&tree == this) {
        return *this;
    }

    if (tree.treeNode)
    {
        if (treeNode == 0)
            treeNode = new cowBtreeNodeCow(*tree.treeNode);
        else
            *treeNode = *(tree.treeNode);
    }
    else
        treeNode = 0;

    nodeCount = tree.nodeCount;
    nullValue = tree.nullValue;
    return *this;
}

template <class Key, class Value>
cowBtree<Key, Value>*
cowBtree<Key, Value>::Copy() const
{
    return new cowBtree<Key, Value>(*this);
}




template <class Key, class Value>
bool
cowBtree<Key, Value>::Remove(const Key& key)
{
    if (!treeNode) return false;
    bool retval;
    Key tempKey;
    cow_BtreeNodeInst tmpnode(tempKey, nullValue);
    tmpnode.leftNode = treeNode;
    retval = treeNode->Get().Remove(key, tmpnode);
    if (retval)
    {
        nodeCount--;
        treeNode = tmpnode.leftNode; //in case root node was removed
        tmpnode.leftNode = 0;
        if (treeNode)
        {
            cowBtreeNodeCow* ptr;
            cowBtreeNode<Key, Value>& node = treeNode->Get();
            ptr = node.Balance(treeNode);
            if (ptr) treeNode = ptr;
        }

    }
    return retval;
}

template <class Key, class Value>
bool
cowBtree<Key, Value>::InsertUnlessMember(const Key& key, const Value& value)
{
    if (!treeNode)
    {
        treeNode = new cowBtreeNodeCow(new cowBtreeNode<Key, Value>(key, value));
        nodeCount = 1;
        return true;
    }
    cowBtreeNode<Key, Value>& node = treeNode->Get();

    bool retval = node.InsertUnlessMember(key, value);
    if (retval)
    {
        nodeCount++;
        cowBtreeNodeCow* ptr = node.Balance(treeNode);
        if (ptr)
            treeNode = ptr;
    }
    return retval;
}

template <class Key, class Value>
const cowBtreeNode<Key, Value>*
cowBtree<Key, Value>::ConstFind(const Key& key) const
{
    if (!treeNode) return 0;
    const cowBtreeNode<Key, Value>* ptr = &treeNode->ConstGet();
    int comparison;
    while ((comparison = BtreeCompare(ptr->nodeKey, key)) != 0)
    {
        cowBtreeNodeCow* const& childPtr = (comparison > 0) ? ptr->rightNode : ptr->leftNode;
        if (!childPtr) return 0;
        ptr = &childPtr->ConstGet();
    }
    return ptr;
}

template <class Key, class Value>
cowBtreeNode<Key, Value>*
cowBtree<Key, Value>::Find(const Key& key)
{
    if (!treeNode) return 0;
    cowBtreeNode<Key, Value>* ptr = &treeNode->Get();
    int comparison;
    while ((comparison = BtreeCompare(ptr->nodeKey, key)) != 0)
    {
        cowBtreeNodeCow*& childPtr = (comparison > 0) ? ptr->rightNode : ptr->leftNode;
        if (!childPtr) return 0;
        ptr = &childPtr->Get();
    }
    return ptr;
}


//
// cow_BtreeInterator  implementation
//
template <class Key, class Value>
cowBtreeIterator<Key, Value>::cowBtreeIterator(const cowBtree<Key, Value>& tree) :
    treeRef(tree),
    nodeStack(0)
{
}

template <class Key, class Value>
cowBtreeIterator<Key, Value>::~cowBtreeIterator()
{
    ClearStack();
}

template <class Key, class Value>
void
cowBtreeIterator<Key, Value>::First()
{
    ClearStack();
    if (!treeRef.treeNode) return;
    Push(treeRef.treeNode);

    //push the stack and drop the the left-most node
    const cowBtreeNodeCow* node;
    while ((node = nodeStack->Node()->ConstGet().leftNode) != 0)
        Push(node);
}

template <class Key, class Value>
void
cowBtreeIterator<Key, Value>::Next()
{
    const cowBtreeNodeCow* node = nodeStack->Node()->ConstGet().rightNode;
    if (node)
    {
        //push the stack and drop the the left-most node
        do
            Push(node);
        while ((node = nodeStack->Node()->ConstGet().leftNode) != 0);
    }
    else
    {
        //Pop the stack until popping from the left
        do
        {
            node = nodeStack->Node();
            Pop();
        } 	while (nodeStack && (node == nodeStack->Node()->ConstGet().rightNode));

    }
}

template <class Key, class Value>
void
cowBtreeIterator<Key, Value>::Last()
{
    ClearStack();
    if (!treeRef.treeNode) return;
    Push(treeRef.treeNode);

    //push the stack and drop the the right-most node
    const cowBtreeNodeCow* node;
    while ((node = nodeStack->Node()->ConstGet().rightNode) != 0)
        Push(node);
}

template <class Key, class Value>
void
cowBtreeIterator<Key, Value>::Previous()
{
    const cowBtreeNodeCow* node = nodeStack->Node()->ConstGet().leftNode;
    if (node)
    {
        //push the stack and drop the the right-most node
        do
            Push(node);
        while ((node = nodeStack->Node()->ConstGet().rightNode) != 0);
    }
    else
    {
        //Pop the stack until popping from the right
        do
        {
            node = nodeStack->Node();
            Pop();
        } 	while (nodeStack && (node == nodeStack->Node()->ConstGet().leftNode));

    }
}

#endif