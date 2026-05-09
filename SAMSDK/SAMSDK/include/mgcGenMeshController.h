/* -*- mode: c++ -*- */
#ifndef mgcGenMeshController_h
#define mgcGenMeshController_h

//
// Includes
//

// Begin local includes
#include <gmlInstanceGC.h>
#include <gmlListComponent.h>

//
// Class definition
//

class mgtMeshPart;
class mgtMeshPartArray;
class ftrPrimaryObject;
class gmlGeometricModel;
class mgrMeshGenerator;
class mshMesh;
class mshMesh3D;
class mshMesh2D;
class mshMesh1D;
class omeMesh;
class bmeMesh;

class gmlGCBitVect;
class gmlGeometricComponent;
class gmlShellGeometry;
class gmlWireframe;
class gmlCoedgeGI;
class gmlCellGI;
class gmlFaceGI;

class mshAdaptiveSize;

class mgcAssemblyFamily;

class mgcPartFamily;

class ftrFeatureList;
class gdyCompositeHitSet;



class mgcGenMeshController
{
public:
	// Constructors, Destructor

	mgcGenMeshController();

	// Construct controller for the given regions. The regions may be 
	// belong to different gm's and may be of different dimension.
	mgcGenMeshController(const ftrPrimaryObject*,
		gmlListInstanceGC&,
		bool ignore_unmeshable = true, // Ignore bottom-up and unmeshable
		bool bottom_up_meshing = false);

	// Construct controller for a bunch of parts
	mgcGenMeshController(const mgtMeshPartArray& parts);


	mgcGenMeshController(const mgcGenMeshController&);

	~mgcGenMeshController();

	// Operators 

	mgcGenMeshController& operator=(const mgcGenMeshController&);
	bool operator==(const mgcGenMeshController&) const;
	bool operator!=(const mgcGenMeshController&) const;

	// Member functions

	// Generates a mesh in the supplied geometry
	void GenerateMesh(ftrPrimaryObject* po,
		const QString& model_name,
		bool relax_seeds,
		bool apply_def_tech);
	void SetBoundaryMeshOverride(bool b) { _boundaryMeshOverride = b; }
	void SetMeshPreviewOnly(bool b) { _preview_only = b; }
	void GetFailedBoundaryGCs(gmlListInstanceGC& list) const;
	void GetFailedFaces(gmlListInstanceGC& list) const;

	void GetFailedRegions(gmlListInstanceGC& list,
		bool& all_rgns_failed,
		bool add_bndr_faces) const;

	bool SweptRgnHasBadGeometry(bool& all_failures_on_vt) const;

	gdyCompositeHitSet* GetFailedPreviewNodesAndElems() const;

	bool SingleMeshedRegion() const;

	bool RegionsHaveMesh();

	// Get a list of faces that correspond to interface between tet and hex 
	// elements.
	void GetMixShapeInterfaces(gmlListInstanceGC& interfaces) const;

	bool IsMixShape() const;

	// Get a list of faces that correspond to interface between regions that 
	// when meshed by the default meshing technique will contain incompatible 
	// elements
	void GetIncompatibleInterfaces(gmlListInstanceGC& interfaces,
		bool def_tech) const;

	// test the  interface with the neighboring regions that are meshed.
	// return true is a compatible mesh can be genearted along that
	// interface
	bool InterfaceWithMeshedRgnsCompatible(bool user_tech,
		bool ignore_shape_conflict) const;

	bool IsCompatibleDefTech() const;

	// Display the assembly and the mesh which has been generated
	void DispGeomAndMesh() const;

	// Return True if all regions are geometrically meshable    
	bool AllRgnsGeomMeshable(bool& has_unmehsable,
		bool& has_bottom_up);

	// Returns TRUE is the connected regions have potentially
	// a large number of even number constraints.
	bool RgnsTooChallengingForIntPro();

	// Return True if all regions have a valid element type.
	// i.e. no elements are unknown.    
	bool AllRgnsElemMeshable();

	// Return True if all regions are valid for Eulerian analysis,
	// i.e. are assigned Hex topology.
	bool AllRgnsEulerianMeshable();

	// get all the selected regions and the previously meshed regions
	void GetSelectedAndMeshedRgns(gmlListInstanceGC& gcs) const;

	void GetRgnsForResumeMeshing(gmlListInstanceGC& gcs,
		bool test_seed_conflict) const;

	// Highlight all regions which are non-meshable
	// on the basis of geometric meshability tests.
	void GetGeomNonMeshableRgns(gmlListInstanceGC& gcs) const;

	void GetBottomUpRgns(gmlListInstanceGC& gcs) const;
	void GetBottomUpRgns(mgcPartFamily* this_part_family,
		gmlListInstanceGC& gcs) const;

	bool HasBottomUpRgns() const;
	bool HasBottomUpRgns(mgcPartFamily* this_part_family) const;

	void GetDegenRvlvVTRgns(gmlListInstanceGC& rvlv_cells) const;
	void GetDegenRvlvVTRgns(mgcPartFamily* this_part_family,
		gmlListInstanceGC& rvlv_cells) const;

	bool HasDegenRvlvVTRgns() const;
	bool HasDegenRvlvVTRgns(mgcPartFamily* this_part_family) const;

	// Highlight all regions which are non-meshable
	// because an active element type is UNKNOWN
	void GetElemNonMeshableRgns(gmlListInstanceGC& gcs) const;

	// Highlight all regions which are invalid for Eulerian analysis,
	// i.e. assigned mesh topology is non-hex.
	void GetEulerianNonMeshableRgns(gmlListInstanceGC& gcs) const;

	void DelTriFace(const gmlFaceGI* this_face,
		mgtMeshPart& this_part,
		int stop_after_split_num,
		int space_type);


	// map the mesh from one part instance to another
	void FitMesh(const mgtMeshPart& source_part,
		mgtMeshPart& target_part);

	// compute the shape variations of the meshes of two given part 
	// instances
	void ComputeShapeVariations(const mgtMeshPart& original_part,
		const mgtMeshPart& target_part,
		const QString& file_name);

	// Set sizing function for adaptive meshing
	void SetAdaptiveSize(mshAdaptiveSize* size) {
		_adaptiveSize = size;
	}

	mgcAssemblyFamily* GetAssyFamily() const { return _active_assy_family; }
	void GetEdgesWithSeedInConflict(const ftrPrimaryObject*, gmlListInstanceGC&);
	void GetEdgesWithSeedInConflict(const mgtMeshPartArray&, gmlListInstanceGC&);

protected:


private:

	mgcAssemblyFamily* _active_assy_family;

	// True if fixed seeding is relaxed on the currently meshing task
	bool _relax_seeds;
	bool interrupted;
	bool resume_meshing;
	bool _preview_only; // Flag to make preview mesh only (if available)
	bool _boundaryMeshOverride;
	bool bottomUpMeshing;
	bool _unprojectedMidNodes;  // Flag to prevent multiple warnings

	mshAdaptiveSize* _adaptiveSize;  // for adaptivity

	/////////////////////////////////////////////////////////////////////////

	void InitializeData();

	// Generate a mesh in a part family.
	void GenerateMeshInPartFamily(ftrPrimaryObject* po,
		const QString& model_name,
		mgcPartFamily*,
		bool apply_def_tech);

	mshMesh* GenerateMeshInGM(ftrPrimaryObject* po,
		mgcPartFamily*,
		const gmlGeometricModel*,
		bool apply_def_tech);

	mshMesh* GenerateMeshInGMsGCs(ftrPrimaryObject* po,
		mgcPartFamily*,
		gmlListInstanceGC&,
		bool apply_def_tech,
		gmlListComponent& unchanged_meshed_gcs);

	// Test whether the order of some of the elements need to be converted 
	// into second-order, and update the mesh if needed
	mshMesh* UpdateMeshOrder(mshMesh* this_mesh,
		const gmlGCBitVect&,
		const gmlGCBitVect&,
		const gmlGCBitVect&,
		const gmlGCBitVect&,
		const gmlGCBitVect&);

	// Test whether the order of the elements along the given GC should 
	// be higher than first-order
	void LogIfConvertRequired(const gmlGeometricComponent* gc,
		const gmlGCBitVect& unchanged_meshed_gcs,
		gmlGCBitVect& toFOgk,
		gmlGCBitVect& toSOgk,
		gmlGCBitVect& toFOcyl,
		gmlGCBitVect& toSOcyl,
		gmlGCBitVect& toSO);

	void GetGCsForMeshConversion(const mshMesh* this_mesh,
		const gmlGCBitVect& unchanged_meshed_gcs,
		gmlGCBitVect& toFOgk,
		gmlGCBitVect& toSOgk,
		gmlGCBitVect& toFOcyl,
		gmlGCBitVect& toSOcyl,
		gmlGCBitVect& toSO);

	void GetGCsForBottomUpMeshConversion(mgcPartFamily* part_family,
		gmlGCBitVect& convert_to_FO_GK,
		gmlGCBitVect& convert_to_SO_GK,
		gmlGCBitVect& convert_to_FO_CYL,
		gmlGCBitVect& convert_to_SO_CYL,
		gmlGCBitVect& convert_to_SO);

	// Return a portion of the original mesh that include the given array 
	// of GMs.
	mshMesh* RecoverMeshInGMs(mshMesh* orig_mesh,
		const gmlGeometricModel** gms,
		const int num_gm,
		bool& old_mesh_reused) const;

	bool RegionsInPartFamilyHaveMesh(mgcPartFamily* this_part_family);

	bool IsGCsMeshed(const mshMesh* this_mesh,
		gmlListInstanceGC& gcs_list);

	void ResetViolatedFixedSeeds(const ftrPrimaryObject* po) const;

	void ResetViolatedFixedSeeds(const gmlGeometricComponent** gcs,
		int num_gcs,
		int pi_id) const;

	void ClearSeedInConflict(const ftrPrimaryObject* po) const;

	void GetMixShapeInterfacesInPart(mgcPartFamily* this_part_family,
		gmlListInstanceGC& interfaces) const;

	void GetInterfacesWithHex(gmlInstanceGC& tet_icell,
		gmlListInstanceGC& hex_cells,
		gmlListInstanceGC& interfaces) const;

	void GetMeshedCells(mgcPartFamily* this_part_family,
		gmlListInstanceGC& meshed_cells) const;

	bool GCInList(const gmlListInstanceGC& list,
		const gmlInstanceGC& gc) const;

	bool IsPartMixShape(mgcPartFamily* this_part_family) const;


	const gmlCellGI** GetTargetCells(mgcPartFamily* this_part_family,
		uint& num_cells) const;

	const gmlCellGI** GetTargetAndMeshedCells(mgcPartFamily* part_family,
		uint& num_cells) const;

	const gmlCellGI** GetMeshedCellsNotTarget(mgcPartFamily* part_family,
		const gmlCellGI** target_cells,
		const uint num_target_cells,
		uint& num_cells) const;

	bool IsPartCompatibleDefTech(mgcPartFamily* this_part_family) const;

	void GetIncompatibleInterfaces(mgcPartFamily* this_part_family,
		gmlListInstanceGC& interfaces,
		bool def_tech) const;

	void BuildMeshTechProp(ftrPrimaryObject* po,
		mgcPartFamily* part_family,
		const mgrMeshGenerator* generator);

	void BuildMeshTechProp(ftrPrimaryObject* po,
		const gmlCellGI* this_cell,
		const uint part_inst_id);

	void GetSelectedAndMeshedRgns(mgcPartFamily* this_part_family,
		gmlListInstanceGC& regions) const;

	void GetRgnsForResumeMeshing(mgcPartFamily* this_part_family,
		bool test_seed_conflict,
		gmlListInstanceGC& regions) const;

	bool InterfaceWithMeshedRgnsCompatible(mgcPartFamily* this_part_family,
		bool user_tech,
		bool ignore_shape_conflict) const;

	void SetMGIsMeshed(mgcPartFamily* part_family,
		const mshMesh* this_mesh) const;


	void AssignElemTypeToGMsMesh(mshMesh*, const gmlGeometricModel*) const;

	void AssignElemTypeToGCsMesh(mshMesh*,
		const gmlListInstanceGC&) const;

	void BuildReinforcements(ftrPrimaryObject* po,
		int inst_id,
		mshMesh* pi_mesh);

	bool SameTopology(const mgtMeshPart& source_part,
		const mgtMeshPart& target_part);

	void CreateDegenerateElements(ftrPrimaryObject* po,
		const QString& model_name,
		mshMesh* mesh,
		const uint inst_id) const;

	void ResetMidPtPosAtCracks(ftrPrimaryObject* po,
		const QString& model_name,
		mshMesh* mesh,
		const uint inst_id) const;
	void GetAutoMeshableGCs(const mgcPartFamily* this_part_family,
		gmlListInstanceGC&) const;
};


extern bool
mgcContainSubCrackWithDegenElem(const QString& model_name,
	const ftrPrimaryObject* po,
	const gmlListInstanceGC& gcs,
	const bool bottom_up_meshing = false);

extern bool
mgcContainSubCrackWithDegenElem(const QString& model_name,
	const ftrPrimaryObject* po,
	const gmlListInstanceGC& gcs,
	const int inst_id,
	const bool bottom_up_meshing = false);

#endif  // #ifdef mgcGenMeshController_h