/* -*- mode: c++ -*- */
#ifndef mgrMeshGenerator_h
#define mgrMeshGenerator_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes
#include <omiBlkBitVect.h>
#include <QString>

#include <gmlListComponent.h>
#include <mgtMeshPart.h>

/* todo
#include <dnsEdgeDensity.h>
*/

//
// Forward declarations
//

class mshMesh;
class mshMesh2D;

class mdpIntPro;

class gmlGeometricComponent;
class gmlGeometricModel;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlCellGI;
class mgrMGController;

class mshAdaptiveSize;
class mmsMeshRegion;
class mmsMRBottomUp3D;

//
// Class declaration
//
class mgrMeshGenerator
{
public:
    // Constructors, Destructor


    mgrMeshGenerator(const mgtMeshPart&);

    mgrMeshGenerator(const mgtMeshPart&,
        const gmlGeometricComponent**,
        int num_gcs,
        bool bottom_up_meshing = false);

    ~mgrMeshGenerator();


    // Member functions

    mshMesh* GenerateMesh(bool relax_fixed_seeds,
        bool complete_part,
        bool use_user_tech);

    void SetSeedsInConflicts(bool relax_fixed_seeds);

    const gmlCoedgeGI** GetConflictingEdges(int&);

    bool Interrupted() const { return interrupted; }

    mshMesh* DelTriFace(int stop_after_face_num,
        int space_type) const;

    uint PartInstId() const { return _inst_id; }
    uint NumCellsPrimaryTechChanged() const {
        return numCellsPrimaryTechChanged;
    }

    uint NumCellsTechChanged() const { return numCellsTechChanged; }

    const gmlCellGI** CellsPrimaryTechChanged() const {
        return cellsPrimaryTechChanged;
    }

    const gmlCellGI** CellsTechChanged() const { return cellsTechChanged; }

    bool SeedConflictFailure() const { return seedConflictFailure; }

    // Get all the GCs that need to be meshed.
    const gmlGeometricComponent** GetTargetAndMeshedGCs(int& num_gcs_to_mesh);
    const gmlGeometricComponent** GetTargetAndNgbrMeshedGCs(int& num_gcs) const;
    const gmlGeometricComponent** GetNgbrGCsShareEdge(const gmlGeometricComponent* this_gc,
        int& num_ngbr_gcs) const;
    const gmlGeometricComponent** GetNgbrMeshedGCs(
        const gmlGeometricComponent** given_gcs,
        int num_given_gcs,
        int& num_gcs
    ) const;

    void GetUnchangedMeshedGCs(gmlListComponent& prev_meshed_gcs) const;

    void SetBoundaryMeshOverride(bool b) { _boundaryMeshOverride = b; }
    void SetMeshBoundaryOnly(bool b) { _boundary_only = b; }

    void SetAdaptiveSize(mshAdaptiveSize* size) {
        _adaptiveSize = size;
    }

    bool WedgeInAllHexRgn() const { return  wedgeInAllHexRgn; }

    // Variables.  MUST be declared const since they're public

protected:

private:

    int _inst_id;
    mgtMeshPart _the_part;
    const gmlGeometricModel* targetGM;
    const gmlGeometricComponent** targetGCs;
    int numTargetGCs;

    bool meshGM;      // true if we want to mesh the entire GM

    bool _boundary_only;  // true if we want to only do preview mesh (if avail)

    bool _boundaryMeshOverride;

    mdpIntPro* _active_intpro_ptr;

    // This data is set based in the outcome of the above flags
    // for the current analysis
    const gmlCoedgeGI** _conflicting_coeds;
    int _no_conf_coeds;

    bool interrupted;

    // true if the whole part is meshed
    bool completePart;

    const gmlCellGI** cellsPrimaryTechChanged;
    uint numCellsPrimaryTechChanged;

    const gmlCellGI** cellsTechChanged;
    uint numCellsTechChanged;

    bool seedConflictFailure;

    bool hasSeamCrack;

    // list of gcs that have bben meshed before and their mesh did not change
    gmlListComponent prevMeshedGCs;

    // true if a swept region that should have been meshed with all hex mesh
    // contain some wedge elements
    bool wedgeInAllHexRgn;

    // Flag that boundary region of a 2nd order region was successfully meshed
    bool _boundaryMeshedSORgn;

    // Background sizing for adaptivity
    mshAdaptiveSize* _adaptiveSize;

    bool bottomUpMeshing;

    //
    // methods for generating mesh
    //
    mshMesh* GenerateMeshInGM(bool relax_fixed_seeds,
        bool use_user_tech);

    mshMesh* GenerateMeshInGCs(bool relax_fixed_seeds,
        bool use_user_tech);

    mshMesh* GenerateMesh(const gmlGeometricComponent** gcs,
        const int num_gcs,
        bool relax_fixed_seeds,
        bool use_user_tech);

    mshMesh* GenerateAndMergeMeshes(mgrMGController* mg_controller,
        bool use_user_tech,
        const gmlGeometricComponent** gcs,
        const int num_gcs,
        const gmlCellGI** cells,
        const uint num_cells,
        bool relax_fixed_seeds);

    mshMesh* MeshGC(const gmlGeometricComponent* this_gc);

    // compute minimum seed sizes at each vertex for further smoothing of adjacent seed sizes
    void ComputeMinSeedSizesAtVertices(double* targetSize);

    // generate final seed positions prior to meshing
    void SmoothSeedSizeDiscontinuitiesAtVertices(
        const gmlGeometricComponent** gcs,
        const int num_gcs
    );

    // this method determines whether mesh region assigned to the face allows seed size smoothing
    /* todo
    void SetSmoothSzJumpTypeBasedOnMeshRegion(const gmlFaceGI*, dnsSmoothSzJump_Type&);
    */

    // Get all the Geometric Components that should be meshed in the
    // targetGM
    const gmlGeometricComponent** GetMeshableGCsInGM(uint& num_gcs);
    const gmlGeometricComponent** GetToBeMeshedGCsInGM(uint& num_gcs);

    // Return true if the user request a mixture of hex and tet mesh
    bool IsMixHexTetMeshing(const gmlGeometricComponent** gcs,
        const int num_gcs);



    // Get all the Gcs of the GM  that were meshed
    const gmlGeometricComponent** GetPrevMeshedGCs(int& num_meshed_gcs,
        bool include_ce) const;

    const gmlCellGI** GetPrevMeshedCells(int& num_meshed_cells) const;

    void SetAuxSubRegions(const gmlGeometricComponent** gcs,
        const uint num_gcs);


    void InitIntproSeeds() const;
    //
    // methods to suppport seed propagation
    //
    bool PropagateSeeds(const gmlGeometricComponent** gcs,
        const int num_gcs,
        const gmlListComponent& faces_not_to_merge,
        bool relax_fixed_seeds);

    void PreIntPro(const gmlGeometricComponent** gcs,
        const int num_gcs,
        int& num_gcs_for_ip,
        double* targetSize);

    bool ApplyIntPro(const gmlGeometricComponent** gcs,
        const int num_gcs,
        const gmlListComponent& faces_not_to_merge,
        bool relax_fixed_seeds,
        bool complete_part);

    void PostIntPro(const gmlGeometricComponent** gcs,
        const int num_gcs,
        bool relax_fixed_seeds);

    void SetSeedsPostIntPro(const gmlGeometricComponent** gcs,
        const int num_gcs,
        bool relax_fixed_seeds);


    void MoveSeedsToOriginalEdges(const gmlGeometricComponent** gcs,
        const int num_gcs) const;

    const gmlGeometricComponent** GetGCsForIntPro(
        const gmlGeometricComponent** gcs,
        const int num_gcs,
        int& num_gcs_for_ip) const;

    void mgrMeshGenerator::FindConnectedNeighboringIPGCs(
        const gmlGeometricModel* model,
        uint gcIdx,
        gmlCompType gcType,
        omiBlkBitVect& activeFaces,
        omiBlkBitVect& activeCells,
        omiBlkBitVect& connectedFaces,
        omiBlkBitVect& connectedCells,
        bool& IPGCGroupLimitApplied
    );

    bool ApplyIntProToGCs(
        const gmlGeometricComponent** gcs_for_ip,
        const int num_gcs_for_ip,
        const gmlListComponent& faces_not_to_merge,
        bool relax_fixed_seeds,
        bool apply_to_complete_part
    );

    const gmlCellGI** GetCells(const gmlGeometricComponent** gcs,
        const uint num_gcs,
        uint& num_cells) const;

    void ApplyMeshRegions(mgrMGController* mg_controller,
        bool use_user_tech,
        const gmlCellGI** cells,
        const uint num_cells);


    void IdentifyFacesNotToPartition(mgrMGController* mg_controller,
        bool use_user_tech,
        const gmlCellGI** cells,
        const uint num_cells) const;

    void IdentifyDerivedFacesFromMeshedRgns(const gmlCellGI** cells,
        const uint num_cells) const;

    const gmlGeometricComponent** SortGCs(mgrMGController* mg_controller,
        bool use_user_tech,
        const gmlGeometricComponent** gcs,
        const uint num_gcs,
        const gmlCellGI** cells,
        const uint num_cells) const;

    void GetHexHexTiedFaces(mgrMGController* mg_controller,
        bool use_user_tech,
        const gmlCellGI** cells,
        const uint num_cells,
        gmlListComponent& hex_hex_tied_faces) const;

    void GetFacesNotToMerge(mgrMGController* mg_controller,
        bool use_use_tech,
        const gmlCellGI** cells,
        const uint num_cells,
        gmlListComponent& faces_not_to_merge) const;

    void GetFacesNotToMerge(const mshMesh** meshes,
        const uint num_meshes,
        bool use_user_tech,
        gmlListComponent& faces_not_to_merge) const;

    void UpdateMGsAfterMeshing(const gmlCellGI** meshed_cells,
        const uint num_meshed_cells) const;

    const gmlCellGI** GetMeshedCells(const mshMesh* this_mesh,
        uint& num_meshed_cells) const;

    const mshMesh* GetPIMesh() const;

    void FixSeedsBeforeMeshingGCs();
    void FixSeedsBeforeMeshingGM();
    void FixSeedsBeforeBottomUpMeshing();
    void FixSeeds(gmlListComponent& coedges_to_fix) const;

    void ResetSeedsAfterMeshing() const;

    void GetCoedgesToFixFromMeshed(gmlListComponent& coedges_to_fix) const;
    void LockSweptMeshes() const;

    const gmlGeometricComponent** GetMeshedGCsNotTarget(uint& num_gcs) const;

    mshMesh* RemoveTargetGCsMesh(mshMesh* oldMesh,
        omiBlkBitVect& bottom_up_faces);

    mshMesh* RemovePreviewBUMesh(mshMesh* oldMesh,
        mshMesh* bu_mesh) const;

    mshMesh* RemoveNativePreviewBUMesh(mshMesh* old_mesh,
        const mmsMRBottomUp3D* bu_rgn) const;

    mshMesh* MergeWithOldMesh(mshMesh* newMesh, bool use_def_tech);

    bool AllTechEdgeSeedConforming(const gmlGeometricComponent** gcs,
        uint num_gcs) const;

    bool IsConnected(const gmlGeometricComponent* gc1,
        const gmlGeometricComponent* gc2) const;

    const gmlGeometricComponent** GetOtherMeshedGCs(int& num_gcs) const;

    bool BoundRegion(const gmlCoedgeGI* this_ce,
        const gmlGeometricComponent** gcs,
        const uint num_gcs) const;

    bool BoundMeshedBURgn(const gmlCoedgeGI* this_ce,
        const gmlGeometricComponent** gcs,
        const uint num_gcs) const;

    void LogUnchangedMeshedGCs(const mshMesh* mesh);

    void InitRgnPtrsToMesh(const gmlGeometricComponent**, int) const;

    void SetPIMeshInRegions(const gmlCellGI** cells,
        const uint num_cells) const;

    void FlagCellRegionsToMesh(const gmlCellGI** cells, uint num_cells);

    void ClearAuxGMIfNeeded(const gmlGeometricComponent** gcs,
        const uint num_gcs) const;

    void IncreaseSeedsForFreeMeshing(const gmlGeometricComponent** gcs,
        int num_gcs);

    bool ApplySeedsFromAdaptiveSizes(const gmlGeometricComponent** gcs,
        int num_gcs);

    void SetAllowMapFlags(const gmlGeometricComponent** gcs,
        int num_gcs);

    void AddRegionsToSmooth(const gmlGeometricComponent** gcs,
        const int num_gcs,
        const mshMesh* mesh,
        gmlListComponent& gcs_to_smooth) const;

    void FlipElemOrientation(mshMesh* mesh,
        const gmlGeometricComponent* gc) const;

    void RemoveDuplicateRgns();

    void CreateSeamCrack(mshMesh* mesh) const;

    void GetFreeTriDependentFaces(const gmlGeometricComponent** gcs,
        const int num_gcs,
        gmlListComponent& face_list);

    void AdjustCurvatureBasedSeeds(const gmlGeometricModel* the_gm,
        gmlListComponent& face_list);


    void AddFaceEdges(const gmlFaceGI* face,
        omiBlkBitVect& coedge_vect) const;

    bool AcceptableSeedsInConflict();
    bool AcceptableSeedsInConflict(const gmlCoedgeGI* ce) const;
    bool AcceptableSeedsInConflict(const gmlFaceGI* face) const;

    void AddBUMeshedFaces(const mshMesh* mesh,
        const gmlCellGI* cell,
        omiBlkBitVect& bottom_up_faces) const;

    void AddFacesAndCoedges(const gmlCellGI* cell,
        omiBlkBitVect& bottom_up_faces,
        omiBlkBitVect& bottom_up_coedges) const;

    void IdentifyBottomUpFaces(const mshMesh* mesh,
        omiBlkBitVect& bottom_up_faces) const;

    const gmlGeometricComponent** GetBottomGCsForIntPro(const gmlGeometricComponent* bu_gc,
        int& num_gcs_for_ip) const;

    bool ApplyIntProBottomUp(const gmlGeometricComponent** gcs,
        const int num_gcs);

    //
    // methods to suppport 1D mesh revolving
    //
    mshMesh2D* GenerateRevolvedMesh();
    void PropagateSeedsInRevolvedRegions();
    bool ApplyMeshRevolving();
    void DeletePrevMesh();
    void DeletePrevMeshInGCs(const gmlGeometricComponent** gcs,
        const int num_gcs);
    void SetBUPreviewFlagIfNeeded(mshMesh* mesh,
        const gmlGeometricComponent* this_gc,
        const mmsMeshRegion* gc_region) const;


    bool AllGCsTetPreview(const gmlGeometricComponent** gcs_for_ip,
        const int num_gcs_for_ip) const;

    // constructors - not implemented
    mgrMeshGenerator(const mgrMeshGenerator&);
    mgrMeshGenerator();

    // Operators - not implemented
    mgrMeshGenerator& operator=(const mgrMeshGenerator&);
    bool operator==(const mgrMeshGenerator&) const;
    bool operator!=(const mgrMeshGenerator&) const;


};

#endif  // #ifdef mgrMeshGenerator_h