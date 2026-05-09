#ifndef omiBtree_T
#define omiBtree_T

#include <omiBtree.h>
#include <cowBtreeCompare.h>

template <class Key, class Value>
omiBtreeNode<Key, Value>::~omiBtreeNode()
{
    if (leftNode) delete leftNode;
    if (rightNode) delete rightNode;
}

template <class Key, class Value>
omiBtree<Key, Value>::~omiBtree()
{
    if (treeNode) delete treeNode;
}

template <class Key, class Value>
omiBtreeNode<Key, Value>::omiBtreeNode(const Key& key, const Value& value) :
    nodeKey(key),
    nodeValue(value),
    leftNode(0),
    rightNode(0),
    maxDepth(0)
{
}

template <class Key, class Value>
omiBtreeNode<Key, Value>::omiBtreeNode(const omiBtreeNode<Key, Value>& node) :
    nodeKey(node.nodeKey),
    nodeValue(node.nodeValue),
    leftNode(0),
    rightNode(0),
    maxDepth(node.maxDepth)
{
    if (node.leftNode) leftNode = new omiBtreeNode<Key, Value>(*(node.leftNode));
    if (node.rightNode) rightNode = new omiBtreeNode<Key, Value>(*(node.rightNode));
}

template <class Key, class Value>
omiBtreeNode<Key, Value>*
omiBtreeNode<Key, Value>::Balance()
{
    int leftdepth = leftNode != 0 ? leftNode->MaxDepth() : 0;
    int rightdepth = rightNode != 0 ? rightNode->MaxDepth() : 0;

    int delta = rightdepth - leftdepth;

    if (delta > 1)
    {
        //shift to the left
        omiBtreeNode<Key, Value>* ptr = rightNode;
        rightNode = ptr->leftNode;
        ptr->leftNode = this;
        SetMaxDepth();
        ptr->SetMaxDepth();
        return ptr;
    }
    else if (delta < -1)
    {
        //shift to the right
        omiBtreeNode<Key, Value>* ptr = leftNode;
        leftNode = ptr->rightNode;
        ptr->rightNode = this;
        SetMaxDepth();
        ptr->SetMaxDepth();
        return ptr;
    }
    return 0;
}

template <class Key, class Value>
bool
omiBtreeNode<Key, Value>::Insert(const Key& key, const Value& value)
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison) return false; //cannot insert duplicate keys

    omiBtreeNode<Key, Value>*& childptr = (comparison > 0) ? rightNode : leftNode;
    bool retval;

    if (!childptr)
    {
        childptr = new omiBtreeNode<Key, Value>(key, value);
        SetMaxDepth();
        return true;
    }

    retval = childptr->Insert(key, value);
    if (retval)
    {
        omiBtreeNode<Key, Value>* ptr = childptr->Balance();
        if (ptr)
            childptr = ptr;
        SetMaxDepth();
    }

    return retval;
}

template <class Key, class Value>
void
omiBtreeNode<Key, Value>::RemoveNode(omiBtreeNode<Key, Value>* ptr,
    omiBtreeNode<Key, Value>* replacement)
{
    if (rightNode && (ptr == rightNode))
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
omiBtreeNode<Key, Value>::Remove(const Key& key,
    omiBtreeNode<Key, Value>& parent)
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison) {
        //this is the node to remove
        omiBtreeNode<Key, Value>* replacement;
        if (rightNode)
        {
            if (!leftNode)
                replacement = rightNode;
            else
            {
                // descend to the farthest left node of rightNode
                replacement = rightNode;
                omiBtreeNode<Key, Value>* node = this;
                omiBtreeNode <Key, Value>* repnode = replacement;
                while (repnode->leftNode)
                {
                    node = repnode;
                    replacement = repnode->leftNode;
                    repnode = replacement;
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

    omiBtreeNode<Key, Value>*& childptr = (comparison > 0) ? rightNode : leftNode;

    if (childptr)
    {
        bool retval;
        omiBtreeNode<Key, Value>* ptr;
        retval = childptr->Remove(key, *this);
        if (retval)
        {
            if (childptr)
            {
                ptr = childptr->Balance();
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
omiBtreeNode<Key, Value>*
omiBtreeNode<Key, Value>::Find(const Key& key) const
{
    int comparison = BtreeCompare(nodeKey, key);

    if (!comparison)
        return const_cast<omiBtreeNode<Key, Value>* >(this);  //found!!

    omiBtreeNode<Key, Value>* childptr = (comparison > 0) ? rightNode : leftNode;

    if (childptr)
        return childptr->Find(key);

    return 0;
}

//
// omiBtree class methods
//

template <class Key, class Value>
omiBtree<Key, Value>::omiBtree() :
    treeNode(0),
    nodeCount(0),
    nullValue(GetNullValue())
{
}

template <class Key, class Value>
omiBtree<Key, Value>::omiBtree(const omiBtree<Key, Value>& tree) :
    treeNode(0),
    nodeCount(tree.nodeCount),
    nullValue(tree.nullValue)
{

    if (tree.treeNode)
    {
        treeNode = new omiBtreeNode<Key, Value>(*tree.treeNode);
    }
}

template <class Key, class Value>
omiBtree<Key, Value>&
omiBtree<Key, Value>::operator=(const omiBtree<Key, Value>& tree)
{
    if (&tree == this) {
        return *this;
    }

    if (tree.treeNode)
    {
        if (treeNode)
            delete treeNode;
        treeNode = new omiBtreeNode<Key, Value>(*tree.treeNode);
    }
    else
    {
        if (treeNode)
            delete treeNode;

        treeNode = 0;
    }

    nodeCount = tree.nodeCount;
    nullValue = tree.nullValue;
    return *this;
}

template <class Key, class Value>
omiBtree<Key, Value>*
omiBtree<Key, Value>::Copy() const
{
    return new omiBtree<Key, Value>(*this);
}

template <class Key, class Value>
bool
omiBtree<Key, Value>::Remove(const Key& key)
{
    if (!treeNode) return false;
    bool retval;
    Key tempKey;
    omiBtreeNodeInst tmpnode(tempKey, nullValue);
    tmpnode.leftNode = treeNode;
    retval = treeNode->Remove(key, tmpnode);
    if (retval)
    {
        nodeCount--;
        treeNode = tmpnode.leftNode; //in case root node was removed
        tmpnode.leftNode = 0;
        if (treeNode)
        {
            omiBtreeNode<Key, Value>* node = treeNode;
            omiBtreeNode<Key, Value>* ptr = node->Balance();
            if (ptr) treeNode = ptr;
        }

    }
    return retval;
}

template <class Key, class Value>
bool
omiBtree<Key, Value>::Insert(const Key& key, const Value& value)
{
    if (!treeNode)
    {
        treeNode = new omiBtreeNode<Key, Value>(key, value);
        nodeCount = 1;
        return true;
    }
    omiBtreeNode<Key, Value>* node = treeNode;

    bool retval = node->Insert(key, value);
    if (retval)
    {
        nodeCount++;
        omiBtreeNode<Key, Value>* ptr = node->Balance();
        if (ptr)
            treeNode = ptr;
    }
    return retval;
}

//
// cow_BtreeInterator  implementation
//
template <class Key, class Value>
omiBtreeIterator<Key, Value>::omiBtreeIterator(const omiBtree<Key, Value>& tree) :
    treeRef(tree),
    nodeStack(0)
{
}

template <class Key, class Value>
omiBtreeIterator<Key, Value>::~omiBtreeIterator()
{
    ClearStack();
}

template <class Key, class Value>
void
omiBtreeIterator<Key, Value>::First()
{
    ClearStack();
    if (!treeRef.treeNode) return;
    Push(treeRef.treeNode);

    //push the stack and drop the the left-most node
    omiBtreeNode<Key,Value>* node;
    while ((node = nodeStack->Node()->leftNode) != 0)
        Push(node);
}

template <class Key, class Value>
void
omiBtreeIterator<Key, Value>::Next()
{
    omiBtreeNode<Key,Value>* node = nodeStack->Node()->rightNode;
    if (node)
    {
        //push the stack and drop the the left-most node
        do
            Push(node);
        while ((node = nodeStack->Node()->leftNode) != 0);
    }
    else
    {
        //Pop the stack until popping from the left
        do
        {
            node = nodeStack->Node();
            Pop();
        } while (nodeStack && (node == nodeStack->Node()->rightNode));

    }
}

template <class Key, class Value>
void
omiBtreeIterator<Key, Value>::Last()
{
    ClearStack();
    if (!treeRef.treeNode) return;
    Push(treeRef.treeNode);

    //push the stack and drop the the right-most node
    omiBtreeNode<Key,Value>* node;
    while ((node = nodeStack->Node()->rightNode) != 0)
        Push(node);
}

template <class Key, class Value>
void
omiBtreeIterator<Key, Value>::Previous()
{
    omiBtreeNode<Key,Value>* node = nodeStack->Node()->leftNode;
    if (node)
    {
        //push the stack and drop the the right-most node
        do
            Push(node);
        while ((node = nodeStack->Node()->rightNode) != 0);
    }
    else
    {
        //Pop the stack until popping from the right
        do
        {
            node = nodeStack->Node();
            Pop();
        } while (nodeStack && (node == nodeStack->Node()->leftNode));

    }
}
#endif