// -*- Mode: C++ -*-
#ifndef annCListPairStringAnnotation_h
#define annCListPairStringAnnotation_h

// Begin local includes
#include <annCAnnotation.h>
#include <QString>

// Forward declarations
class annCListPairStringAnnotationNode;

class annCPairStringAnnotation
{
public:
    typedef QString Key;
    typedef annCAnnotationCOW Value;

    annCPairStringAnnotation(const Key& k, const Value& v)
        : key(k), value(v) {}

    Key key;
    Value value;
};

// This class is a list of (name,annotationCOW) pairs. It is used internally
// by the annotation container to maintain stacking order.
// This class is not COW-ed in any way, so copying may be expensive.
class annCListPairStringAnnotation
{
public:
    typedef annCListPairStringAnnotationNode Node;
    typedef annCPairStringAnnotation Value;

    annCListPairStringAnnotation();
    annCListPairStringAnnotation(const annCListPairStringAnnotation&);
    void operator = (const annCListPairStringAnnotation&);
    ~annCListPairStringAnnotation();

    const Value& ConstGet(const Node* node) const;
    Value& Get(Node* node);
    unsigned NodeId(const Node* node) const;

    Node* GetFirst() const;
    Node* GetLast() const;
    Node* GetNext(Node* node) const;
    Node* GetPrevious(Node* node) const;

    // Inserts a value before "node". Returns a new node.
    Node* InsertBefore(Node* node, const Value& value);
    Node* InsertAfter(Node* node, const Value& value);

    // Removes and deletes the node.
    void Remove(Node* node);

    void MoveBefore(Node* node, Node* other);
    void MoveAfter(Node* node, Node* other);

    // Clears contents.
    void Clear();

private:
    void LinkBefore(Node* node, Node* other);
    void LinkAfter(Node* node, Node* other);
    void LinkBetween(Node* node, Node* left, Node* right);
    void Unlink(Node* node);

    Node* m_first; // 0
    Node* m_last; // 8, 1
    unsigned m_lastId; // 16, 4
};

#endif