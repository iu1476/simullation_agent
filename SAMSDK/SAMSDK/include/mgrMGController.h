/* -*- mode: c++ -*- */
#ifndef mgrMGController_h
#define mgrMGController_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes
#include <omuObjVarray.h>

#include <caxMeshPropData.h>
#include <mgrMeshTechBucket.h>


//
// Forward declerations
//

class mgrMeshabilityGraph;

class gmlCoedgeGI;
class gmlCellGI;
class gmlGeometricComponent;
class gmlGeometricModel;
class ftrFeatureList;
class mshMesh;

typedef omuObjVarray<gmlGeometricComponent> gmlListComponent;

//
// Constants
//


//
// Class definition
//


class mgrMGController
{
public:

    // Constructors, Destructor

    mgrMGController(const gmlGeometricModel*);

    ~mgrMGController();

    // Member functions

    void BuildMeshabilityGraph(const mshMesh* mesh = 0);

    // Update the graph (after a partition operation or after changing 
    // mesh control). 
    // The algorithm removes the cells bounded by the gcs and later
    // add these cells back to the graph
    void UpdateGraphAfterPartition(const gmlListComponent& gcs,
        gmlListComponent& cells_tech_changed);

    void UpdateUserGraph(const gmlListComponent& gcs,
        gmlListComponent& cells_tech_changed);

    void UpdateGraphs(const gmlListComponent& gcs,
        gmlListComponent& cells_tech_changed);

    // Applies the system techniques to all cells
    void ApplySystemTech(gmlListComponent& cells_tech_changed) const;
    void ApplyUserTech(gmlListComponent& cells_tech_changed) const;

    mgrMeshTechniqueType GetActiveTechType(const gmlCellGI* this_cell,
        bool use_user_tech) const;

    bool IsAuxGMValid(const gmlGeometricComponent** gcs,
        const uint num_gcs) const;

    void ResetDefTech(const gmlCellGI* this_cell) const;

    void ResetUserSweepPathFtr(const gmlCellGI* this_cell,
        ftrFeatureList* flist,
        uint pid) const;

    // remove the graph associated with user defined techniques
    void ClearUserMGraph(gmlListComponent& cells_tech_changed);

    void SortByMeshingOrder(const gmlCellGI** in_cells,
        const gmlCellGI** sorted_cells,
        const uint num_cells,
        bool use_user_tech) const;

    // apply the appropriate mms_MeshRegion to the cell
    void ApplyMeshRegion(const gmlCellGI* this_cell,
        bool  use_user_tech,
        bool& tech_changed,
        bool& primary_tech_changed) const;

    // return the faces that should not be partition (in the aux_gm).
    // return false if none of the faces need to be partitioned.
    // only faces of swept/revolved regions are added to the list
    void GetFacesNotToAutoPartition(const gmlCellGI* this_cell,
        const gmlCellGI** cells_for_meshing,
        const uint num_cells,
        gmlListComponent& faces_not_partition,
        bool use_user_tech) const;

    // return true if the given set of cells can be generated with an 
    // incompatible mesh
    bool IsCompatible(const gmlCellGI** cells,
        const uint num_cells,
        bool use_user_tech) const;

    bool IsCompatible(bool use_user_tech) const;

    // return a list of faces that the mesh across them will be incompatible
    void GetIncompatibleInterfaces(const gmlCellGI** cells,
        const uint num_cells,
        gmlListComponent& interfaces,
        bool use_user_tech,
        bool allow_shape_conflict = true) const;

    // return a list of faces that the mesh across them will be incompatible
    void GetIncompatibleInterfaces(gmlListComponent& interfaces,
        bool use_user_tech,
        bool allow_shape_conflict = true) const;

    bool HasShapeConflict(bool use_user_tech) const;

    bool HasShapeConflict(const gmlCellGI** active_cells,
        const uint num_cells,
        bool use_user_tech) const;


    void GetShapeConflictInterfaces(gmlListComponent& interfaces,
        bool use_user_tech) const;

    void GetShapeConflictInterfaces(const gmlCellGI** active_cells,
        const uint num_cells,
        gmlListComponent& interfaces,
        bool use_user_tech) const;


    // This method return true if the systemMGraph has a smaller number
    // of incompatible interfaces than the userMGraph
    bool IsSystemMGraphLessIncompatible(const gmlCellGI** cells,
        const uint num_cells) const;


    // Update the meshability graph after meshing is applied at the given set
    // of cells. This method was introduced to support incremental meshing
    void UpdateGraphsAfterMeshing(const gmlCellGI** meshed_cells,
        const uint num_cells) const;

    void UpdateGraphsAtMeshedCells(const mshMesh* mesh,
        gmlListComponent& cell_list) const;

    // Update the meshability graph after mesh deletion is applied at 
    // the given set of cells. This method was introduced to support 
    // incremental meshing
    void UpdateGraphsAfterMeshErasing(const gmlCellGI** erased_meshed_cells,
        const uint num_cells) const;


    // return true if there in no conflict along the interfaces of the target
    // and the neighbors cells
    bool CompatibleWithNgbrs(const gmlCellGI** target_cells,
        const uint num_cells,
        const gmlCellGI** ngbr_cells,
        const uint num_ngbr_cells,
        bool user_tech,
        bool ignore_shape_conflict) const;

    void SetIsMeshed(bool flag) const;
    void SetIsMeshed(const gmlCellGI** target_cells,
        const uint num_cells,
        bool flag) const;

    void SetTimeStamp(double this_time) { timeStamp = this_time; }
    double TimeStamp() const { return timeStamp; }

    mgrMeshabilityGraph* GetSystemGraph() { return systemMGraph; }
    mgrMeshabilityGraph* GetUserGraph() { return userMGraph; }

protected:

private:

    // data members
    const gmlGeometricModel* gm;

    // meshability graph based on the recommended techniques by the system
    mgrMeshabilityGraph* systemMGraph;

    // meshability graph based on the techniques selected by the user.
    mgrMeshabilityGraph* userMGraph;

    // flag indicating the last time the meshability graphs were updated
    double timeStamp;

    void GetCellsToUpdateAfterPartition(const gmlListComponent& partitioned_gcs,
        const gmlCellGI** cells,
        uint& ncells) const;

    void AddCellToCellArray(const gmlCellGI* this_cell,
        const gmlCellGI** cells,
        uint& ncells) const;

    void AddCellsAroundCoedge(const gmlCoedgeGI* this_ce,
        const gmlCellGI** cells,
        uint& ncells) const;

    void UpdateGraphsAtCells(const gmlCellGI** cells,
        uint& ncells);

    bool UpdateGraphAtCells(const gmlCellGI** cells,
        uint& ncells,
        mgrMeshabilityGraph* graph);

    void BuildMeshabilityGraph(const gmlListComponent& cell_list,
        mgrMeshabilityGraph* graph);

    bool UserDefinedTech(const gmlCellGI** cells,
        const uint num_cells) const;

    bool UserDefinedTech(const gmlListComponent& cell_list) const;

    //
    //  operators & constructors not implemented
    //

    mgrMGController(const mgrMGController&);
    mgrMGController& operator=(const mgrMGController&);
    bool operator==(const mgrMGController&) const;
    bool operator!=(const mgrMGController&) const;
};


#endif  // #ifdef mgrMGController_h