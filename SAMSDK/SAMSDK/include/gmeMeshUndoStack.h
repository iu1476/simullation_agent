/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// This class defines the global undo stack used for mesh edit undo.
// The stack contains an ordered list of undo items, where the total size
// of all the items in the list cannot exceed a defined limit.
// When new items are added to the top of the stack (posted), other items will
// be removed off the bottom of the stack as needed to keep the size within
// the limit.
//
// A part/instance's stack items can be looked up by using either:
//   (a) The pointer to the feature list plus the part instance id, OR
//   (b) The pointer to the _current_ mesh.
// Note the second method is of limited value because it won't work when
// the current mesh is NULL.  However we maintain this type of lookup
// for a sanity check during the call to a mesh's destructor.  Every
// time a new item is posted the client provides both the new mesh key and
// the old mesh key so the stack can update all references.
#ifndef gmeMeshUndoStack_h
#define gmeMeshUndoStack_h

// Begin Local Includes
#include <omiSingleton.h>
#include <omuVarrayPtr.h>
#include <QString>
#include <cowListInt.h>
// End Local Includes

// Forward declarations
class ftrFeatureList;
class gmeMesh;

//
// First define a barebones pure virtual base class for undo items that
// will go in the undo stack.
//
class gmeMeshUndoObject
{
    friend class gmeMeshUndoStack;

public:
    virtual ~gmeMeshUndoObject();

    virtual bool Undo(ftrFeatureList* flist);

    bool IsEmpty() const { return _isEmpty; }
    bool IsRedo() const { return _isRedo; }

    virtual float Size() const = 0;

    const QString& Description() const { return _description; }
    uint InstanceId() const { return _instId; }

    virtual void PrePost(const gmeMesh* newMesh);

    // Use this if this is a part undo object you want to reference in assembly
    void SetAuxilliaryFlist(ftrFeatureList* assyFlist, uint assyInstId)
    {
        _auxFlist = assyFlist;
        _auxInstId = assyInstId;
    }

protected:
    gmeMeshUndoObject(const QString& desc, uint instId);
    gmeMeshUndoObject(const gmeMeshUndoObject&); // not implemented

    bool _isEmpty, _isRedo; // 8, 8; 9, 9
    QString _description; // 16, 2; 24, 3
    uint _instId; // 32, 8

private:
    // These data members are here as lookup keys in the stack
    const ftrFeatureList *_refFlist, *_auxFlist; // 40, 5; 48, 6
    const gmeMesh* _refMesh; // 56, 7
    uint _auxInstId; // 64, 16

};

///////////////////////////////////////////////////////////////////////////////
//
// Undo Stack class definition
//
class gmeMeshUndoStack : public omiSingleton<gmeMeshUndoStack>
{
    friend class omiSingleton<gmeMeshUndoStack>;
public:
    gmeMeshUndoStack();
    ~gmeMeshUndoStack();

    bool Post(gmeMeshUndoObject* undoObj, const ftrFeatureList* flist,
        const gmeMesh* newMesh);

    bool Reserve(float size);

    void EnableCache(bool tf);
    bool CacheEnabled() const { return _enabled; }

    // Suspension is like disabling, but without clearing existing cache.
    void SuspendCache(bool tf) { _suspended = tf; }
    bool CacheSuspended() const { return _suspended; }

    void SetMaxCacheSize(float size);
    float MaxCacheSize() const { return _maxCache; }
    float CurrentCacheSize() const { return _cacheSize; }

    bool HasUndo(const ftrFeatureList* flist, uint instId,
        QString& desc) const;
    bool HasRedo(const ftrFeatureList* flist, uint instId,
        QString& desc) const;
    bool HasUndo(const ftrFeatureList* flist, const cowListInt& instIds,
        QString& desc, uint& instId) const;
    bool HasRedo(const ftrFeatureList* flist, const cowListInt& instIds,
        QString& desc, uint& instId) const;

    void ClearCache(const ftrFeatureList* flist, uint instId);
    void ClearCache(const gmeMesh* mesh);
    void ClearAllCache();

    void Reset();  // Sets values to defaults and clears cache

    bool Undo(ftrFeatureList* flist, uint instId);
    bool Undo(ftrFeatureList* flist, const cowListInt& instIds);
    bool Redo(ftrFeatureList* flist, uint instId);
    bool Redo(ftrFeatureList* flist, const cowListInt& instIds);

private:
    gmeMeshUndoStack(const gmeMeshUndoStack&); // not implemented
    gmeMeshUndoStack& operator=(const gmeMeshUndoStack&);

    int FindUndo(const ftrFeatureList* flist, const cowListInt& instIds,
        bool redo) const;

    void ClearCacheInternal(const ftrFeatureList* flist, uint instId,
        bool redoOnly);

    bool UpdateMeshPtr(const ftrFeatureList* flist, uint instId,
        const gmeMesh* mesh);

    bool UndoOrRedo(ftrFeatureList* flist, const cowListInt& instIds,
        bool doRedo);

    //
    // Class Data
    //

    // Pointers to undo objects
    omuVarrayPtr _stack; // 0, 0

    bool _enabled, _suspended; // 32, 32; 33, 33
    float _cacheSize, _maxCache; // 36, 9; 40, 10
    bool _clearingCache;            // 44, 44 Flag to avoid recursion
    bool _insideUndo;               // 45, 45 Flag to avoid loss of cache during undo

};

///////////////////////////////////////////////////////////////////////////////
//
// Utility 'Wrapper' class for undo objects
//
// This class is used to make the client code exception-safe by taking over
// the memory of an undo object until it is posted.  When you are
// ready to post this undo object to the undo stack, just call Post() on 
// the wrapper.  Otherwise, when the wrapper is destroyed (i.e. goes out 
// of scope) the undo object memory is freed.
//
class gmeMeshUndoWrapper
{
public:
    gmeMeshUndoWrapper(gmeMeshUndoObject* newUndoObj) : undoObj(newUndoObj) {}
    gmeMeshUndoWrapper() : undoObj(0) {}
    gmeMeshUndoWrapper& operator=(gmeMeshUndoObject* obj) 
    {
        if (undoObj != obj)
            delete undoObj;
        undoObj = obj;
        return *this;
    }
    ~gmeMeshUndoWrapper() { delete undoObj; undoObj = 0; }

    bool Post(const ftrFeatureList* flist, const gmeMesh* newMesh) 
    {
        bool success = false;
        if (undoObj)
            success = gmeMeshUndoStack::Instance().Post(undoObj, flist, newMesh);
        undoObj = 0;
        return success;
    }
    gmeMeshUndoObject* Get() const { return undoObj; }

private:
    gmeMeshUndoWrapper(const gmeMeshUndoWrapper&);
    gmeMeshUndoWrapper& operator=(const gmeMeshUndoWrapper&);

    gmeMeshUndoObject* undoObj;
};

#endif  // ifndef gmeMeshUndoStack_h