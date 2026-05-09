/* -*- mode: c++ -*- */
#ifndef expExpTree_h
#define expExpTree_h

//
// Begin local includes
#include <QString>
#include <expEnums.h>

//
// SECTION: Forward declarations
//
class expLeaf;
class expKnot;
class expLeafState;

//
// SECTION: Class definition
//
class dgbKDisplayGroup;

//
// SECTION: Class definition
//

class expExpTree
{
    friend class dgbKDisplayGroup;

public:
    expExpTree(expKnot* _root = 0, expKnot* _top = 0);

    expExpTree(const expLeaf*);

    ~expExpTree();

    // Process the entire tree
    void ProcessEntireTree(expLeafState* leafState);

    const expKnot* Root() const { return root; }

private:
    bool operator==(const expExpTree& rhs);
    bool operator!=(const expExpTree& rhs);

    // Process only the last knot.
    void ProcessLastKnot(expLeafState* leafState);


    void Replace(const expLeaf* leaf);
    void Add(const expLeaf* leaf);
    void Remove(const expLeaf* leaf);
    void Either(const expLeaf* leaf);
    void Intersection(const expLeaf* leaf);
    void Negate();
    void Operate(const expLeaf* leaf, expActionEnm action);

    bool canUndo() const;
    bool canRedo() const;
    void Undo();
    void Redo();

    bool CheckNameValidity(const QString&) const;

    QString Print() const;

    expExpTree* Copy() const;

    expKnot* root; // 0
    expKnot* top; // 8, 1
    expKnot* redoList; // 16, 2
    expKnot* lastRoot; // 24, 3
    bool usingLast; // 32

    void ClearTree(expKnot* base);
    bool IsChangeable() const;
    bool IsDefault() const;
    bool HasDatumLeaf() const;
    bool HasRefPtLeaf() const;
    bool HasElemLeaf()const;
    bool HasGeomLeaf()const;
    bool Update(double current_timestamp,
        bool allow_update);
    bool UpdateForCsys(const QString& name);
    bool StatusChanged(double current_timestamp);
    expExpTree(const expExpTree& expTree);
    const expExpTree& operator=(const expExpTree& expTree);
};

#endif // #ifndef expExpTree_h