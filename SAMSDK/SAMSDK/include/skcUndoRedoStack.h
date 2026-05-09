/* -*- mode: c++ -*- */
#ifndef skcUndoRedoStack_h
#define skcUndoRedoStack_h

// Begin local includes
#include <omiSingleton.h>
#include <skcSketchStack.h>
// End local includes

class skcSketch;

// Class definition
class skcUndoRedoStack : public omiSingleton<skcUndoRedoStack>
{
private:
    friend class omiSingleton<skcUndoRedoStack>;

public:
    ~skcUndoRedoStack();

    void AddUndoState(const skcSketch* sketch);  // save a copy of sketch in case of undo
    void DeleteLastUndoState(skcSketch& currSketch);
    void ClearUndoStates();

    bool UndoSketch(skcSketch& currSketch); // backup to previously stored version of sketch
    bool RedoSketch(skcSketch& currSketch);

    int GetMaxUndoLimit() const;
    void SetMaxUndoLimit(int maxdepth);

    bool HasUndoState() const;
    bool HasRedoState() const;

private:
    skcUndoRedoStack();

    int _maxUndoLimit; // 0, 0
    int _currSketchID; // 4, 1

    // the stacks for undo and redo. do not save to databse
    skcSketchStack _undoStack; // 8
    skcSketchStack _redoStack; // 40
};

#endif  // skcUndoRedoStack_h