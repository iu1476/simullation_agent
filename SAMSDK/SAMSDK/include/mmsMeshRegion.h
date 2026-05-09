/* -*- mode: c++ -*- */
#ifndef mmsMeshRegion_h
#define mmsMeshRegion_h

//
// Includes
//
// Begin local includes


#include <mshMesh.h>
#include <attAttrib.h>
/* todo
#include <mutMesherTypes.h>
*/
#include <gmlInstanceGC.h>
#include <gmlListComponent.h>

//
// Constants
//

typedef enum
{
    mms_HexMapRgn,
    mms_HexMidPtRgn,
    mms_HexSweepRgn, 
    mms_HexRevolveRgn,
    mms_TetDelRgn,
    mms_BottomUpRgn,
    mms_QuadMapRgn,
    mms_QuadMidPtRgn,
    mms_QuadRevolveRgn,
    mms_QuadSweepRgn,
    mms_QuadMASRgn,
    mms_QuadMorphRgn,
    mms_TriDelRgn,
    mms_LineRgn,
    mms_MRUnknown
} mmsMeshRegionType;


//
// Class definition
//

class mmsRgnMeshingOutcome;
class mshMesh;
class gmlGeometricComponent;
class gmlCellGI;
class gmlFaceGI;
class bdoDPartInstance;
class mshAdaptiveSize;



class mmsMeshRegion: public attAttrib
{
public:
// Constructors, Destructor

    mmsMeshRegion();

    mmsMeshRegion(const gmlGeometricComponent*, 
		   bool on_front_cell = true,
		   bool attach_to_owner = true,
		   bool is_active = true);

    // a shallow copy is applied to the mesh object
    mmsMeshRegion(const mmsMeshRegion &region);


    virtual ~mmsMeshRegion();

    void AttachAttribToOwner();

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


// Member functions

    virtual mshMesh* GenerateMesh();

    virtual bool CanBeMeshed() { return true;}
    virtual bool ApplyGlobalSmoothing() const {return false;}

    virtual bool Previewable() const { return false; }
    virtual bool NeedsAutoPartition() const {return false;} 

    virtual bool SupportsAdaptivity() const { return false; }
    void SetAdaptiveSize(mshAdaptiveSize *sizes) {
        _adaptiveSize = sizes;
    }

    const mshMesh* GetPIMesh() const {return piMesh;}
    void SetPIMesh(const mshMesh* pi_mesh) {piMesh = pi_mesh;}

// Support for attributes

    bool OnFrontCell() const;   // Applies to 3D only

    void SetSense(bool on_front_cell);


    virtual void CopyTo(const gmlGeometricComponent*) = 0;   // Performs a deep copy


    const gmlGeometricComponent* OwningGc() const {return owning_gc;}


    // main method to smooth a mesh. Smoothing parameters are
    // derived from the attribute of this region.
    virtual void SmoothMesh(mshMesh* mesh);

    virtual void InitForIntProPtOne();
    virtual void InitForIntProPtTwo();
    virtual void UpdateAfterIntPro();
    virtual bool AuxGMIsConsistent() {return true;}

// *******************************************
// General region attribute enquiries
// These are just handy links the the attributes 
// *******************************************

    void SetCornerSmoothing(bool flag)   {cornerSmoothing = flag;}
    void SetEdgeSmoothing(bool flag)      {edgeSmoothing = flag;}
    void SetBndrFaceSmoothing(bool flag) {bndrFaceSmoothing = flag;}
    void SetToSmooth(bool flag)          {toSmooth = flag;}
    virtual void SetActive(bool flag) {active = flag;}
    void SetMeshBoundaryOnly(bool flag) { _boundary_only = flag; }

    void SetProjectOntoFaces(bool flag) {projectOntoFaces = flag;}
    void SetRMesh(const mshMesh* this_mesh) {rMesh = this_mesh;}
    const mshMesh* RMesh() const { return rMesh;}

    // Return a list of GC's which failed in boundary meshing
    virtual const gmlGeometricComponent** GetFailedBoundaryGCs(int &n) const{
        n = 0;
        return (const gmlGeometricComponent **)0;
    }

    bool ToSmooth() const;

    virtual int MaxNumIter() const;

    bool MeshabilityTested() const;

    mmsRgnMeshingOutcome* Outcome() const {return outcome;}

    bool Active() const {return active;}

    mmsMeshRegionType MRType() const {return mrType;}

    // Seed conforming indicates that this method can always follow user's seeds.
    // Today (7-3-2003), only free tet and tri and seed conforming. AF is conforming
    // only with quad dominated.
    virtual bool EdgeSeedConforming() const {return false;}

    void FlagForMeshing(bool tf) { 
        _toBeMeshed = tf; }
    bool FlaggedForMeshing() const { 
        return _toBeMeshed; }
    void FlagForRemeshing(bool tf) { 
        _toBeRemeshed = tf; }
    bool FlaggedForRemeshing() const { 
        return _toBeRemeshed; }
    void FlagHasPrevMesh(bool tf) { 
        _hasPrevMesh =tf; }
    bool FlaggedHasPrevMesh() const { 
        return _hasPrevMesh; }

protected:
    

    bool onFrontCell;  // This is set in a derived class

    const gmlGeometricComponent* owning_gc;  // The GC that owns the region

    mmsRgnMeshingOutcome* outcome;

    int _part_inst_id;  // The instance to which the region belongs

    // by default the following flags are FALSE
    bool cornerSmoothing;  
    bool edgeSmoothing;
    bool bndrFaceSmoothing;
    bool toSmooth;
    bool _boundary_only;
    
    // flag used to indicate whether the position of nodes that are internal
    // to a face should be projected onto the face. By default, this is true.
    // mid-point meshing sets it to false, since this projection is not needed.
    bool projectOntoFaces;

    // This may be used to hold a pointer to the region's mesh.
    // Caution:  The region does not own this mesh.
    const mshMesh* rMesh;

    bool attachToOwner;

    // true if this technique should be used during meshing
    bool active;

    mmsMeshRegionType mrType;

    // the following is introduced to support incremental meshing. When
    // the mesh of this region is derived from an existing mesh generated
    // by previous meshing command, we need to have a mean to get a hand
    // of this mesh.
    const mshMesh* piMesh;

    // Pointer to adaptive size information. NOT owned by this class.
    mshAdaptiveSize *_adaptiveSize;

    // Temporary flag used during meshing to indicate this rgn will be meshed
    bool _toBeMeshed;
    bool _toBeRemeshed;
    bool _hasPrevMesh;

    bool CommonEdge(const gmlListComponent&, const gmlCoedgeGI*) const;


private:

// Operators 

    mmsMeshRegion& operator=(const mmsMeshRegion&);
    bool operator==(const mmsMeshRegion&) const;
    bool operator!=(const mmsMeshRegion&) const;
};


extern mmsMeshRegion* 
mmsGetMeshRegion(const gmlFaceGI*);  // Can only be called for faces that belong to shells

extern mmsMeshRegion*
mmsGetMeshRegion(const gmlCellGI*);  

extern mmsMeshRegion* 
mmsGetMeshRegion(const gmlFaceGI*, const gmlCellGI*);

extern mmsMeshRegion* 
mmsGetMeshRegion(const gmlFaceGI*, bool on_front);  // Only to be used when the given face bounds a cell

extern mmsMeshRegion* 
mmsGetMeshRegion(const gmlGeometricComponent*);  

// need to use another name because it has the "same" signature as
// ms_GetMeshRegion(const gmlFaceGI*, bool on_front)
extern mmsMeshRegion* 
mmsGetMeshRegionByType(const gmlGeometricComponent*, mmsMeshRegionType);

// get the next mesh region of a given type
extern mmsMeshRegion* 
mmsGetNextMeshRegionByType(const mmsMeshRegion*, mmsMeshRegionType);


extern mmsMeshRegion* 
mmsGetMeshRegion(const gmlGeometricComponent*, 
		  mmsMeshRegionType, 
		  bool get_front);  

extern mmsMeshRegion* 
mmsGetMeshRegion(const gmlFaceGI*, 
		  mmsMeshRegionType, 
		  const gmlCellGI*);  

extern mmsMeshRegion* 
mmsGetFirstMeshRegion(const gmlGeometricComponent*);


extern mmsMeshRegion* 
mmsGetFirstMeshRegion(const gmlGeometricComponent*, bool get_front);


extern mmsMeshRegion* 
mmsGetNextMeshRegion(const mmsMeshRegion* prev_region);

extern mmsMeshRegion* 
mmsGetNextMeshRegion(const mmsMeshRegion* prev_region, bool get_front);


extern void
mmsClearMeshRegions(const gmlGeometricComponent* this_gc);


extern void
mmsClearFaceRegions(const gmlCellGI* this_cell);

extern void
mmsDeactivateAllRegions(const gmlGeometricComponent* this_gc);


#endif  // #ifdef mms_MeshRegion_h
