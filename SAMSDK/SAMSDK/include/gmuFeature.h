/* -*- mode: c++ -*- */
#ifndef gmuFeature_h
#define gmuFeature_h

// Begin local includes

#include <ftrFeature.h>
// todo, #include <caxEnum.h>
#include <omuVarrayPtr.h>
#include <clsUid.h>
// End local includes

class gmlBaseSketch;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class gmuFeature : public ftrFeature 
{
public:
    // Constructors, destructor
    gmuFeature(ftrFeatureList*);
    gmuFeature(const gmuFeature&);
    gmuFeature& operator=(const gmuFeature&);
    ~gmuFeature();

    // Get the sketched section of the feature 
    const gmlBaseSketch* GetProfileSketch() const;

    // Get the sketch sweep path of the feature
    const gmlBaseSketch* GetPathSketch() const;

    bool SubstituteSketch(gmlBaseSketch*, int = 0); // 0.._nmr_sketches-1

    virtual gmlBaseSketch* GetSketchWithId(uint id) const;

    bool GMBecameInvalid() const { return gmBecameInvalid; }

    // Backup and Restore Mechanisms
    virtual bool Backup(); ///<   return success
    virtual void Restore();

    gmlBaseSketch* GetSketch(
        int = 0) const;                             // 0.._nmr_sketches-1
    int GetNmrSketches()const { return _nmr_sketches; }

protected:

    /// This takes control of the sketches memory.. 
    // in reality adds to existing list of sketches.. one past end
    void SetSketch(gmlBaseSketch*,
        int = 0);                        // 0.._nmr_sketches-1

    int               _nmr_sketches;
    omuVarrayPtr       _sketches;
    // a profile sketch is the 0th
    // path sketch is 1st (not used
    // in non-sketched features)

    omuVarrayPtr        _bck_sketches;

    bool gmBecameInvalid;

private:
    void Init();

public:
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    gmuFeature(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_SketchesClsUid;
    clsUid m_BckSketchesClsUid;

};


// Do not instantiate for abstract class 'gmuFeature'


#endif /* gmuFeature.h */