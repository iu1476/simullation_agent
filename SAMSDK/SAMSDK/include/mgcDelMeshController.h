/* -*- mode: c++ -*- */
#ifndef mgcDelMeshController_h
#define mgcDelMeshController_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes
#include <gmlInstanceGC.h>
#include <gmlICell.h>
#include <gmlIFace.h>
#include <gmlICoedge.h>

//
// Forward declarations
//

class gmlGeometricComponent;
class ftrPrimaryObject;
class gmlCoedgeGI;
class mshMesh;
class mgtMeshPart;
class mgtMeshPartArray;

//
// Class definition
//

class mgcDelMeshController
{
public:

// The array of GC's passed into this may be from 
// different GM or indeed different PI's
    
    mgcDelMeshController(ftrPrimaryObject*, gmlListInstanceGC&);

    mgcDelMeshController( mgtMeshPartArray &parts );

    ~mgcDelMeshController();

    void DeleteMesh();

private:
    
    void DeletePIsMesh() const;
    void DeleteGCsMesh();

    void ResetMeshabilityGraphNodes(const mgtMeshPart &part) const;

    void ResetMeshabilityGraphNodes(const mgtMeshPart &part,
				    const mshMesh* new_mesh,
				    const gmlGeometricComponent** gcs,
				    const uint num_gcs) const;


// The GC array or the PI array may be null depending 
// which constructor was used to set the target.
    

    gmlListInstanceGC _target_gc_list;

    mgtMeshPartArray *_target_part_array;

    ftrPrimaryObject* _the_po;
};
    
///////////////////////////////////////////////////////////
// Set of methods to delete meshes assys, parts, regions 
// and coedges


// Deletes any meshed regions which contain the coedge, face, or cell

extern void mgcDeleteMeshesAroundGCs(
    ftrPrimaryObject* assy,
    const gmlListInstanceGC& gc_list,
    bool preserve_bottom_up=true);

extern void mgcDeleteMeshesAroundCells(
    ftrPrimaryObject* assy,
    const gmlListICell& cell_list,
    bool preserve_bottom_up=true);

extern void mgcDeleteMeshesAroundFaces(
    ftrPrimaryObject* assy,
    const gmlListIFace& face_list,
    bool preserve_bottom_up=true);

extern void mgcDeleteMeshesAroundCoedges(
    ftrPrimaryObject* assy,
    const gmlListICoedge& coedge_list,
    bool preserve_bottom_up=true);


// Deletes any meshed regions which are bounded in
// part by the given set of coedges

extern void mgcDelMeshesBoundedByEdges(ftrPrimaryObject*, gmlListInstanceGC&, bool preserve_bottom_up=true);

//    Delete meshes in the current assembly
extern void mgcDeleteMeshInAssembly(ftrPrimaryObject*, bool preserve_bottom_up=false);


//  Delete a mesh in a set of regions. The regions may be belong to 
//  different part instances. 
//  After the meshes are deleted the part mesh is updated.

extern void mgcDeleteMeshInRegions(ftrPrimaryObject*, gmlListInstanceGC&, bool preserve_bottom_up=false);

//    Delete the mesh in a single region. This method assumes that
//    the discrete assembly contains a single part with a single region
extern void mgcDeleteMeshInRegion(ftrPrimaryObject* assy, bool preserve_bottom_up=false);


//    Delete mesh in a single part 
extern void mgcDeleteMeshInPart( mgtMeshPart &part, bool preserve_bottom_up=false);


//    Delete  mesh in a set of parts 
extern void mgcDeleteMeshInParts( mgtMeshPartArray &parts, bool preserve_bottom_up=false);

#endif  // #ifdef mgcDelMeshController_h
