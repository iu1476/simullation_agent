/* -*- mode: c++ -*- */
#ifndef mgtMeshPart_h
#define mgtMeshPart_h

// Begin local includes
#include <ftrConstants.h>
#include <BasicConstants.h>
#include <bdoTypes.h>
// End local includes

// Forward declarations
class ftrPrimaryObject;
class ftrFeatureList;
class asoFPartInstance;
class ptoKPart;
class gmlGeometricModel;
class gmeMesh;
class gmeMeshUndoWrapper;
class mshMesh;
class omeMesh;
class gdyEditor;
class QString;

//
// Class declaration

class mgtMeshPart
{
public:
    mgtMeshPart(const ftrPrimaryObject* po, uint instId);
    mgtMeshPart(const ptoKPart* part);
    mgtMeshPart();  // default constructor for lists

    // Copy & assign permitted; using default implementations.
    //mgtMeshPart( const mgtMeshPart &p );
    //mgtMeshPart& operator=( const mgtMeshPart& );

    bool IsEmpty() const { return ((_instance || _part) ? false : true); }
    bool IsPart() const { return (_part == 0 ? false : true); }
    bool IsInstance() const { return (_instance == 0 ? false : true); }

    const asoFPartInstance* Instance() const { return _instance; }
    const ptoKPart* Part() const { return _part; }
    const ftrPrimaryObject* PrimaryObj() const { return _po; }

    uint InstanceID() const { return _instId; }
    const ftrFeatureList* ConstFeatureList() const;

    bool HasGeometry() const { return _has_geometry; }
    bool HasOrphanMesh() const { return _has_orphan; }
    bool HasOrphanElements() const;
    bool HasNativeMesh() const;
    bool HasMesh() const;

    gmlGeometricModel* GetGM();
    const gmlGeometricModel* ConstGetGM() const;

    gmeMesh* GetMesh();
    const gmeMesh* ConstGetMesh() const;
    mshMesh* GetNativeMesh();
    const mshMesh* ConstGetNativeMesh() const;
    omeMesh* GetOrphanMesh();
    const omeMesh* ConstGetOrphanMesh() const;

    // Delete old mesh, hand over memory for new.
    void SetMesh(gmeMesh*, gmeMeshUndoWrapper* undo = 0);

    bdoSpace GetSpace() const;

    bool IsDiscreteRigid() const;
    bool IsAnalyticRigid() const;
    bool IsEulerian() const;
    bool IsDisplayBody() const;
    bool IsLocked() const;

    // Check if an instance is LW.  Use mgc_PartInstancedHeavyweight for parts.
    bool IsLightweightInstance() const;

    // Check if an instance is associated with an initial state field.
    bool HasInitialStateField() const;

    bool IsExcludedInstance() const;  // Is it to be excluded from simulation?

    // Get an instance timestamp.
    double GetTimestamp(ftrTimeStamp = anyTS) const;

    // Get the part or instance name from the feature.
    QString GetName() const;


private:

    const ftrPrimaryObject* _po; // 0, 0
    uint _instId; // 8, 2
    bool _has_geometry; // 12, 12
    bool _has_orphan; // 13, 13
    const asoFPartInstance* _instance; // 16, 2
    const ptoKPart* _part; // 24, 3
};

//
// Define a list class for mesh parts where all members must belong to the 
// same primary object and no duplicates are allowed.
// (So for parts, the list can only contain a single item!)
//

// Begin Local Includes
#include <cowList.h>
// End local Includes
COWLIST_DECL(mgtMeshPart, mgtMeshPartArrayImpl);

class mgtMeshPartArray
{
public:
    mgtMeshPartArray(uint initial_size = 0);

    // Creates a list with the given part, or all instances in assembly.
    mgtMeshPartArray(const ftrPrimaryObject* po,
        bool active_only = true);

    // Copy & assignment permitted.
    mgtMeshPartArray(const mgtMeshPartArray& array);
    mgtMeshPartArray& operator=(const mgtMeshPartArray&);

    int Size() const { return _impl.Length(); }
    const ftrFeatureList* ConstFeatureList() const { return _flist; }

    bool Add(const mgtMeshPart& part);
    bool Insert(mgtMeshPart& part, int pos);
    bool Remove(int pos);
    void Clear();

    bool IsMember(uint instId) const;

    // These throw an exception if pos is out of range.
    const mgtMeshPart& ConstGet(int pos) const;
    mgtMeshPart& Get(int pos);
    mgtMeshPart& operator[](int pos) { return Get(pos); }

    // If the model is changed, part objects may become invalid
    // (pointers to parts, instances, primary object etc. change).
    // Use this method to rebuild the array using the given primary object.
    bool Rebuild(const ftrPrimaryObject* po);

    // Member queries
    bool HasGeometry() const;
    bool HasOrphanElements() const;
    bool HasOrphanMesh() const;
    bool HasMesh() const;
    bool HasNativeMesh() const;
    bool HasNativeElements() const;

    // Returns true if list contains single part / 1 or more instances.
    bool HasPart() const;
    bool HasInstances() const;

private:

    void UpdateMaxId(uint id);

    mgtMeshPartArrayImpl _impl;  // 0
    const ftrFeatureList* _flist; // 32, 4
    uint _maxId; // 40, 10
};

#endif