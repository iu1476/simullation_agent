/* -*- mode: c++ -*- */
#ifndef edtKUndoObjects_h
#define edtKUndoObjects_h

// Begin Local Includes

#include <gmeMeshUndoStack.h>
#include <gmeSymConst.h>

#include <utiCoordCont3D.h>
#include <cowListInt.h>
#include <cowListUint.h>

// End Local Includes


///////////////////////////////////////////////////////////////////////////////
//
// Edit Node
//
class edtKEditNodeUndo : public gmeMeshUndoObject
{
public:

    edtKEditNodeUndo(const QString& desc, const gmeMesh* mesh, uint instId, const cowListUint& Ids);
    virtual bool Undo(ftrFeatureList* flist);
    virtual float Size() const { return _size; }

protected:

    float _size;
    cowListUint _editedNodes;
    utiCoordCont3D _coords;
};


///////////////////////////////////////////////////////////////////////////////
//
// Create node
//
class edtKCreateNodeUndo : public gmeMeshUndoObject
{
public:
    edtKCreateNodeUndo(uint id);
    virtual bool Undo(ftrFeatureList* flist);
    virtual float Size() const { return 1.0; }

protected:
    int _label; // 72, 18
    float _x, _y, _z; // 76, 19; 80, 20; 84, 21
};


///////////////////////////////////////////////////////////////////////////////
//
// Create Element
//
class edtKCreateElementUndo : public gmeMeshUndoObject
{
public:
    edtKCreateElementUndo(uint id, gmeElementTypeConst type);
    virtual bool Undo(ftrFeatureList* flist);
    virtual float Size() const { return 1.0; }

protected:
    virtual void PrePost(const gmeMesh* newMesh);

    int _label;
    const gmeElementTypeConst _type;
    cowListInt _nodes;
};


///////////////////////////////////////////////////////////////////////////////
//
// Renumber Node/Element
//
class edtKRenumberUndo : public gmeMeshUndoObject
{
public:
    edtKRenumberUndo(const gmeMesh* mesh,
        uint instId,
        const cowListInt& Ids,
        bool entity_is_node);
    virtual bool Undo(ftrFeatureList* flist);
    virtual float Size() const { return _size; }

protected:
    float _size;
    bool _entityIsNode;
    cowListInt _Ids;
    cowListInt _labels;
    int _nextLabel;
};

///////////////////////////////////////////////////////////////////////////////

#endif  // ifndef edtKUndoObjects_h