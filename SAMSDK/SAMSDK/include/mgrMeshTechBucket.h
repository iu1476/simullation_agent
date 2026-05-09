/* -*- mode: c++ -*- */
#ifndef mgrMeshTechBucket_h
#define mgrMeshTechBucket_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes
#include <caxMeshPropData.h>

typedef enum
{
    mgr_UNMESHABLE,
    mgr_FREE,
    mgr_MAP,
    mgr_SWEEP,
    mgr_GEN_SWEEP,
    mgr_REVOLVE,
    mgr_BOTTOM_UP
} mgrMeshTechniqueType;

//
// Forward declerations
//

class gmlCellGI;
class mmsMeshRegion;
//
// Constants
//


//
// Class definition
//


class mgrMeshTechBucket
{
public:

    // Constructors, Destructor

    mgrMeshTechBucket(const mgrMeshTechBucket&);

    mgrMeshTechBucket(const gmlCellGI* this_cell,
        mgrMeshTechniqueType mt_type,
        mmsMeshRegion* this_technique);

    ~mgrMeshTechBucket();

    // Member functions

    const gmlCellGI* GCell() const { return gCell; }
    mmsMeshRegion* Technique() const { return technique; }
    mgrMeshTechniqueType MeshTechType() const { return meshTechType; }

    void SetGCell(const gmlCellGI* cell) { gCell = cell; }
    void SetTechnique(mmsMeshRegion* rgn) { technique = rgn; }
    void SetMeshTechType(mgrMeshTechniqueType t) { meshTechType = t; }

private:

    const gmlCellGI* gCell;
    mmsMeshRegion* technique;
    mgrMeshTechniqueType meshTechType;

    //
    //  operators & constructors not implemented
    //
    mgrMeshTechBucket();

    mgrMeshTechBucket& operator=(const mgrMeshTechBucket&);
    bool operator==(const mgrMeshTechBucket&) const;
    bool operator!=(const mgrMeshTechBucket&) const;

};

// return true if the user defined the technique
extern bool mgrUserDefinedTech(const gmlCellGI* this_cell, caxMeshTechnique& tech);

#endif  // #ifdef mgrMeshTechBucket_h
