/* -*- mode: c++ -*- */
#ifndef sesCPickGC_h
#define sesCPickGC_h

// Begin local includes

#include <clsUid.h>
#include <clsxpListString.h>
#include <cowMapInt2BitVect.h>
#include <QString>
#include <cowListInt.h>
#include <cowListString.h>
#include <g3dTypes.h>
#include <omiBlkBitVect.h>
#include <omuPrimStrDictionary.h>
#include <omuVarrayInt.h>
#include <typTypeTag.h>

// End local includes

// used by mesh_filter
#define sesC_PICK_NODE                  (1<<0)
#define sesC_PICK_ELEM_EDGE             (1<<1)
#define sesC_PICK_ELEM_FACE             (1<<2)
#define sesC_PICK_ELEMENT               (1<<3)
#define sesC_PICK_MESH                  (1<<4)
#define sesC_PICK_BY_ANGLE              (1<<5)
#define sesC_PICK_EDGE_BY_FEATURE       (1<<6)
#define sesC_PICK_BY_SET                (1<<7)
#define sesC_PICK_BY_MATERIAL           (1<<8)
#define sesC_PICK_BY_SECTION            (1<<9)
#define sesC_PICK_BY_ELTYPE             (1<<10)
#define sesC_PICK_INSTANCE              (1<<11)
#define sesC_PICK_BY_LAYUP              (1<<12)
#define sesC_PICK_BY_PLY                (1<<13)
#define sesC_PICK_BY_CURVATURE          (1<<14)
#define sesC_PICK_FEAT_EDGE             (1<<15)
#define sesC_PICK_UNKNOWN               (1<<16) // todo

// used by datum_pick_filter
#define sesC_PICK_DATUM_POINT         (1<<0)
#define sesC_PICK_DATUM_AXIS          (1<<1)
#define sesC_PICK_DATUM_PLANE         (1<<2)
#define sesC_PICK_DATUM_CSYS          (1<<3)

// used by skin_pick_filter || stringer_pick_filter
#define sesC_FULL_PARTIAL_REINF (1<<0)    // Allow picking full / partial reinforcements
#define sesC_FULL_REINF         (1<<1)    // Allow picking only full reinforcements
#define sesC_PARTIAL_REINF      (1<<2)    // Allow picking only partial reinforcements
#define sesC_GEOM_MESH_REINF    (1<<3)    // Allow picking both geom and mesh reinforcements
#define sesC_GEOM_REINF         (1<<4)    // Allow picking only geom reinforcements
#define sesC_MESH_REINF         (1<<5)    // Allow picking only mesh reinforcements

// used by reference filter
#define sesC_REF_REG_GEOM      (1<<0)
#define sesC_REF_GEOM          (1<<1)

// used for controlling whether to 
// used by filter mask
#define sesC_NUM_ENTITIES       20
#define sesC_FILTER_VERTS      (1<<0)
#define sesC_FILTER_EDGES      (1<<1)
#define sesC_FILTER_FACES      (1<<2)
#define sesC_FILTER_CELLS      (1<<3)
#define sesC_FILTER_SKINS      (1<<4)
#define sesC_FILTER_PNTELMS    (1<<5)
#define sesC_FILTER_LINES      (1<<6)
#define sesC_FILTER_SHELLS     (1<<7)
#define sesC_FILTER_SOLIDS     (1<<8)
#define sesC_FILTER_MAX_DIM    (1<<9)
#define sesC_FILTER_ELEM_EDGES (1<<10)
#define sesC_FILTER_ELEM_FACES (1<<11)
#define sesC_FILTER_NODES      (1<<12)
#define sesC_FILTER_REF_PTS    (1<<13)
#define sesC_FILTER_INSTANCES  (1<<14)
#define sesC_FILTER_STRINGERS  (1<<15)
#define sesC_FILTER_ATT_PTS    (1<<16)
#define sesC_FILTER_ATT_LINES  (1<<17)
#define sesC_FILTER_ASM_WIRES  (1<<18)
#define sesC_FILTER_DATUMS     (1<<19)

#define sesC_PICK_CLOSEST      (1<<0)
#define sesC_PICK_THRU         (1<<1)
#define sesC_PICK_DRAG         (1<<2)
#define sesC_PICK_SHAPE        (1<<3)
#define sesC_PICK_ISO_LINES    (1<<4)
#define sesC_PICK_PRESELECT    (1<<5)

#define sesC_ALLOW_INDIVIDUAL  (1<<0)
#define sesC_ALLOW_FACE_ANGLE  (1<<1)
#define sesC_ALLOW_CURVATURE   (1<<2)
#define sesC_ALLOW_FEAT_EDGE   (1<<3)

#define sesC_NUM_FILTER_VALUES   8

#define sesC_FILTER_MASK         0
#define sesC_PICK_CLOSEST_BOOL   1
#define sesC_PICK_THRU_ENUM      2
#define sesC_PICK_DRAG_ENUM      3
#define sesC_PICK_SHAPE_ENUM     4
#define sesC_PICK_ENABLE_MASK    5
#define sesC_PICK_ISO_LINES_BOOL 6
#define sesC_PICK_PRESELECT_BOOL 7

enum sesCPickThruEnum 
{
    sesC_INTERIOR,
    sesC_EXTERIOR,
    sesC_BOTHINTEXT
};

enum sesCPickApertureTypeEnum 
{
    sesC_CLICK,
    sesC_DRAG_BOX,
    sesC_CIRCLE,
    sesC_POLYGON
};

// filter for primary sketch pick
enum sesCSkcObjectType
{
    sesC_Skc_VERTEX = 0x1,
    sesC_Skc_GEOM = 0x2,
    sesC_Skc_DIM = 0x4,
    sesC_Skc_POINT = 0x8,
    sesC_Skc_CONSTRAINT = 0x10
};
// filter for sketch sub-mask
enum sesCSSTypes {
    sesC_SS_BACKGROUND = 0x1,
    sesC_SS_FOREGROUND = 0x2,
    sesC_SS_STRAIGHT = 0x4,
    sesC_SS_CIRCULAR = 0x8,
    sesC_SS_VERTICAL = 0x10,
    sesC_SS_HORIZONTAL = 0x20,
    sesC_SS_CONSTRUCTION = 0x40,
    sesC_SS_NO_CONSTRUCTION = 0x80,
    sesC_SS_SPOT = 0x100,
    sesC_SS_USER_CONSTRUCTION = 0x200,
    sesC_SS_ALL_CONSTRUCTION = 0x400, // includes all constructions
    sesC_SS_ALL_FOREGROUND = 0x800  // includes foreground and user construction
};

//
// Forward Declarations
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


class sesCPickGC
{
public:

    sesCPickGC();
    ~sesCPickGC();

    ///////////////////////////////////////////////////////////////////
    // Pick settings [defaults]:
    // Flags:
    //        PickVertices [false],
    //        PickEdges [false],
    //        PickFaces [false],
    //        PickCells [false],
    //        PickSurfaces [false], (special flag, will pick different entities)
    //        PickBody [false],
    //        PickAllBodies [false]
    //        PickFeatures [false]
    //
    //
    // Special pick flag PickMaxDimEntities means that for solid
    // bodies, the PDO should pick cells; for shell bodies, faces;
    // for wire bodies, edges.
    //
    //        PickMaxDimEntities [false]
    //
    // Special pick flag PickDepth means that the actual
    // depth of the pick ray to the target is returned along with the
    // hit record.
    //
    //        PickDepth [false]
    //
    // Special pick flag PickSample means that a world-coordinate
    // point which is an approximate mean of the target hit is returned
    // along with the hit record.
    //
    //        PickSample [false]
    //
    // PickDepth and PickSample are not allowed when picking is
    // turned on for cells, body, and allbodies.
    //
    // Filter flags: modify the way some of the above flags behave.
    //        FilterStraightEdges [false], FilterPlanarFaces [false],
    //        FilterConicalFaces [false]
    //        (Note: planar and conical filters cannot be used at once).
    //
    //        FilterSolidBodies [false],
    //        FilterShellBodies [false],
    //        FilterWireBodies [false]
    //        These three filters are used with SetPickBody.
    //

    void SetPickVertices(bool = true);
    void SetPickEdges(bool = true);
    void SetPickFaces(bool = true);
    void SetPickCells(bool = true);
    void SetPickIPs(bool = true);

    void SetPickIgnoredVertices(bool = true);
    void SetPickIgnoredEdges(bool = true);

    void SetPickGeomSurfaces(bool = true);
    void SetPickMeshSurfaces(bool = true);

    // allows regular surfaces + 3d shell edges
    void SetPick3DShellEdgeSurfaces(bool tf = true)
    {
        pick_3DShellEdge_surfaces = tf;
    }
    // allows surfaces with only 3d shell edges
    void SetPickOnly3DShellEdgeSurfaces(bool tf = true)
    {
        pick_Only3DShellEdge_surfaces = tf;
    }

    void SetPickBody(bool = true);
    void SetPickAllBodies(bool = true);

    void SetPickMaxDimEntities(bool = true);

    // The filter used in the following two methods should be used carefully.
    // It is used to determine whether geom/mesh can be picked
    void SetPickSkins(bool tf,
        uint entityType = sesC_GEOM_MESH_REINF,
        uint pickType = sesC_FULL_PARTIAL_REINF);
    void SetPickStringers(bool tf,
        uint entityType = sesC_GEOM_MESH_REINF,
        uint pickType = sesC_FULL_PARTIAL_REINF);

    void SetPickFeatures(bool = true);

    void DisallowRefPoints(bool = true);

    void SetFilterStraightEdges(bool = true);
    void SetFilterPlanarFaces(bool = true);
    void SetFilterConicalFaces(bool = true);
    void SetFilterShellFaces(bool = true);
    void SetFilterWireEdges(bool = true);
    void SetFilterNonWireEdges(bool = true);
    void SetFilterSolidBodies(bool = true);
    void SetFilterShellBodies(bool = true);
    void SetFilterWireBodies(bool = true);

    // allow exclusion of lower dimension geometry entities
    // e.g. exclude an edge of a selected face
    void SetPickExcludeLowerDimEntities(bool tf = true);

    void SetPickOne(bool tf) { pick_one = tf; }
    bool PickOne() const { return pick_one; }


    ///////////////////////////////////////////////////////////////////
    // Interface for allowing point keyin
    void AllowPointKeyin(bool two_dim = false,
        double x = 0.0,
        double y = 0.0,
        double z = 0.0,
        bool display_default = true);

    bool UsingPointKeyin() const { return usingPointKeyin; }
    bool TwoDimensionalKeyin() const { return twoDimensionalKeyin; }
    bool DisplayDefaultKeyin() const { return displayDefaultKeyin; }

    void GetKeyinDefault(double& x, double& y) const { x = xKeyin; y = yKeyin; }
    void GetKeyinDefault(double& x, double& y, double& z) const { x = xKeyin; y = yKeyin; z = zKeyin; }

    ///////////////////////////////////////////////////////////////////
    // Interface for allowing integer keyin
    void AllowIntegerKeyin(int = 1);

    bool UsingIntegerKeyin() const { return usingIntegerKeyin; }
    void GetIntegerKeyin(int& value) const { value = intKeyin; }

    void SetHighlightLevel(int level);
    int GetHighlightLevel()const { return highlightLevel; }

    ///////////////////////////////////////////////////////////////////
    //
    //  FilterMasks:
    //
    //  FilterMasks can be used to specify precisely which
    //  components of which bodies will be candidates for
    //  picking.
    //
    //  Note 1: Components that the PDO is not displaying
    //  will not be picked in any case (see comments on Data
    //  Filtering in brp_PDO.h).
    //
    //  Note 2: When a filter is set (e.g., PickFaces), the
    //  other entities will not be picked in any case.
    //
    //
    //
    //  FilterMaskVertices(vertices) [no vertices]:
    //
    //        Specifies particular vertices from given body to be
    //        made non-pickable.
    //
    //  FilterMaskEdges(edges)
    //  FilterMaskFaces(edges)
    //  FilterMaskCells(edges)
    //
    //        Analogous meanings and defaults as for FilterMaskVertices.
    //
    //  For example, say you want the user to not be able to pick one of two faces
    //  on a particular body (say, faces 3 and 11 on instance 1
    //  Then, you should call:
    //
    //      omuVarrayInt faces;
    //      faces.Add(3);
    //      faces.Add(11);
    //      gc.SetFilterMaskFaces(1,&faces);
    //      gc.SetPickFaces(true);
    //
    //  Now the PDO not allow picking only for those two faces.

    void SetFilterMaskVertices(int instId, const omiBlkBitVect& vertices);
    void SetFilterMaskEdges(int instId, const omiBlkBitVect& edges);
    void SetFilterMaskFaces(int instId, const omiBlkBitVect& faces);
    void SetFilterMaskCells(int instId, const omiBlkBitVect& cells);
    void SetFilterMaskElements(int instId, const omiBlkBitVect& elems);
    void SetFilterMaskElementFaces(int instId, const omiBlkBitVect& elemFaces);
    void SetFilterMaskElementEdges(int instId, const omiBlkBitVect& elemEdges);
    void SetFilterMaskNodes(int instId, const omiBlkBitVect& nodes);
    void SetFilterMaskIPs(int instId, const omiBlkBitVect& ips);
    void SetFilterMaskRefPoints(int instId, const omiBlkBitVect& refNodes);
    void SetFilterMaskDatums(int instId, const omiBlkBitVect& datums);



    // Interface to allow the user to access the blkbit vects
    omiBlkBitVect& GetFilterMaskVertices(int instId);
    omiBlkBitVect& GetFilterMaskEdges(int instId);
    omiBlkBitVect& GetFilterMaskFaces(int instId);
    omiBlkBitVect& GetFilterMaskCells(int instId);
    omiBlkBitVect& GetFilterMaskElements(int instId);
    omiBlkBitVect& GetFilterMaskElementFaces(int instId);
    omiBlkBitVect& GetFilterMaskElementEdges(int instId);
    omiBlkBitVect& GetFilterMaskNodes(int instId);
    omiBlkBitVect& GetFilterMaskIPs(int instId);
    omiBlkBitVect& GetFilterMaskRefPoints(int instId);
    omiBlkBitVect& GetFilterMaskDatums(int instId);



    // Mesh pick settings

    void SetPickNodes(bool tf = true);
    void SetPickNodeSets(bool tf = true);
    void SetPickElemEdges(bool tf = true);
    void SetPickElemEdgeByFeature(bool tf);
    void SetPickElemFaces(bool tf = true);
    void SetPickElements(bool tf = true);
    void SetPickElemSets(bool tf = true);
    void SetPickMaterials(bool tf = true);
    void SetPickSections(bool tf = true);
    void SetPickLayups(bool tf = true);
    void SetPickPlies(bool tf = true);
    void SetPickElTypes(bool tf = true);
    void SetPickInstances(bool tf = true);
    void SetPickMesh(bool tf = true);
    void SetPickNonMeshableEdges(bool tf = true) { pick_nonMeshable_edges = tf; }
    void SetPickNonMeshableVertices(bool tf = true) { pick_nonMeshable_vertices = tf; }
    void SetPickAttachmentPoints(bool tf = true) { pick_attachmentPoints = tf; }
    void SetPickAttachmentLines(bool tf = true) { pick_attachmentLines = tf; }
    void SetPickAttachmentLineVertices(bool tf = true) { pick_attachmentLineVertices = tf; }
    void SetPickSolidElements(bool tf = true);
    void SetPickShellElements(bool tf = true);
    void SetPickWireElements(bool tf = true);
    void SetPickPointElements(bool tf = true);

    /// Input is of the form sesC_PICK_DATUM_PLANE|sesC_PICK_DATUM_AXIS|...
    void SetPickDatums(int df);

    // Input is of the form sesC_REF_REG_GEOM or sesC_REF_GEOM or 0
    void SetPickRefGeom(int df = sesC_REF_REG_GEOM) { ref_geom_filter = df; }

    // pick by feature angle, a.k.a. face angle
    void SetPickFacesByAngle(bool tf = true);
    void SetPickFeatureAngle(double a) { featureAngle = a; }

    void SetPickNumFaceLayers(int num) { numFaceLayers = num; }

    void SetPickFacesByCurvature(bool tf = true);
    void SetPickFilter(uint pf) { pick_filter = pf; }

    void SetSketchPickMask(uint spm) { sketch_pick_mask = spm; }
    void SetSketchSubMask(uint ssm) { sketch_sub_mask = ssm; }

    bool NativeMeshPickAllowed() const { return allow_native_pick; }
    void SetNativePickPermission(bool tf) { allow_native_pick = tf; }

    void SetPickXyCoord(bool tf) { pick_xy_coord = tf; }
    bool PickXyCoord() const { return pick_xy_coord; }

    void SetPickXyPoint(bool tf) { pick_xy_point = tf; }
    bool PickXyPoint() const { return pick_xy_point; }



    void SetPickAlongFeatureEdge(bool tf = true);

    // These control what options show up in the combo box 
    // when selecting relevant entities
    // (i.e.,) if selecting a geometry face curvature is a valid option,
    // but it can be disabled by the client during picking
    void SetOptionsFilter(uint pf) { options_filter = pf; }
    uint GetOptionsFilter() { return options_filter; }
    void AllowOptionIndividual(bool tf);
    void AllowOptionFaceAngle(bool tf);
    void AllowOptionCurvature(bool tf);
    void AllowOptionFeatEdge(bool tf);

    // aperture shape
    sesCPickApertureTypeEnum GetApertureShape() const
    {
        return apertureShape;
    }

    void SetApertureShape(sesCPickApertureTypeEnum shape)
    {
        apertureShape = shape;
    }

    void EnableAperture(bool tf) { enableAperture = tf; }

    g3dHitCriteriaEnum GetHitCriteria() const
    {
        return insideOutsideCrossing;
    }

    void  SetHitCriteria(g3dHitCriteriaEnum criteria)
    {
        insideOutsideCrossing = criteria;
    }


    bool AllowsPicking()const;
    void SetPickDepth(bool = true);
    void SetPickSample(bool = true);

    void AllowDisambiguation(bool tf) { allow_disambiguation = tf; }
    bool AllowDisambiguation()const { return allow_disambiguation; }

    void AllowPreselection(bool tf) { allow_preselection = tf; }
    bool AllowPreselection()const { return allow_preselection; }

    void AllowRepeatedSelections(bool tf) { allow_RepeatedSelections = tf; }
    bool AllowRepeatedSelections() const { return allow_RepeatedSelections; }

    void AddGeometrySetSelection(const QString& name);
    cowListString GetGeometrySetSelections()const { return geometrySetSelections; }

    void AddNodeSetSelection(const QString& name);
    cowListString GetNodeSetSelections()const { return nodeSetSelections; }

    void AddElementSetSelection(const QString& name);
    cowListString GetElementSetSelections()const { return elementSetSelections; }

    void AddSurfaceSelection(const QString& name);
    cowListString GetSurfaceSelections()const { return surfaceSelections; }

    void ShowIsolines(bool tf) { isoLines = tf; }
    bool ShowIsolines() { return isoLines; }

    void SetPickTranslucency(bool geom, bool mesh)
    {
        pickGeomTranslucency = geom; pickMeshTranslucency = mesh;
    }
    bool ShowPickGeomTranslucency()
    {
        return pickGeomTranslucency;
    }
    bool ShowPickMeshTranslucency()
    {
        return pickMeshTranslucency;
    }

    void EnablePickThru(bool tf) { enablePickThru = tf; }
    void SetPickThru(sesCPickThruEnum pickthru);
    sesCPickThruEnum PickThru()const { return pickThru; }
    void GetPickThruFlags(bool& ext_flag, bool& int_flag)const;

    void SetPickDefaults();
    void SetFilterDefaults(bool entityTypesOnly = false);
    int GetFilterMask() const;
    void Merge(const sesCPickGC& userPickGC);
    // reset selection options from given GC.  Called on user singleton gc to reset options
    // from gui GC.
    void SetSelectionOptions(const sesCPickGC& otherPickGC);
    void SetFilterVisibility(const sesCPickGC& userPickGC, omuPrimStrDictionary& dict)const;
    void SetFromUserFilters(const cowListInt& filters);
    bool PickNonMeshableEdges()const { return pick_nonMeshable_edges; }
    bool PickNonMeshableVertices() const { return pick_nonMeshable_vertices; }
    bool PickAttachmentPts()const { return pick_attachmentPoints; }
    bool PickAttachmentLines()const { return pick_attachmentLines; }
    bool PickAttachmentLineVertices() const { return pick_attachmentLineVertices; }

    bool PickVertices() const { return pick_vertices; }
    bool PickEdges() const { return pick_edges; }
    bool PickFaces() const { return pick_faces; }
    bool PickCells() const { return pick_cells; }
    bool PickIPs() const { return pick_ips; }
    bool PickIgnoredVertices() const { return pick_ignored_vertices; }
    bool PickIgnoredEdges() const { return pick_ignored_edges; }
    bool PickGeomSurfaces() const { return pick_geom_surfaces; }
    bool PickMeshSurfaces() const { return pick_mesh_surfaces; }
    bool Pick3DShellEdgeSurfaces() const { return pick_3DShellEdge_surfaces; }
    bool PickOnly3DShellEdgeSurfaces() const
    {
        return pick_Only3DShellEdge_surfaces;
    }
    bool PickBody() const { return pick_body; }
    bool PickAllBodies() const { return pick_all_bodies; }
    bool PickMaxDimEntities() const { return pick_max_dim_entities; }
    bool PickElemEdges() const { return pick_filter & sesC_PICK_ELEM_EDGE; }
    bool PickElemFaces() const { return pick_filter & sesC_PICK_ELEM_FACE; }
    bool PickNodes() const { return pick_filter & sesC_PICK_NODE; }
    bool PickElements() const;
    bool DisallowReferencePoints() const { return disallow_ref_points; }
    bool AllowFeatAngleExpansion(bool useFilterCombo = false) const;
    bool AllowFaceAngleExpansion() const;
    bool AllowHitRecordComposition() const;
    bool AllowGeometryPicking() const;
    bool AllowMeshPicking() const;
    bool PickSkins() const { return pick_skins; }
    bool PickStringers() const { return pick_stringers; }
    bool PickGeomSkins() const;
    bool PickMeshSkins() const;
    bool PickGeomStringers() const;
    bool PickMeshStringers() const;
    bool PickReinfGroup() const;
    bool PickExcludeLowerDimEntities() const { return pick_exclude_lower_dim_entities; }
    bool PickFeatures() const { return pick_features; }

    void setSelectionFromDG(bool val) { selectionFromDG = val; }
    bool selectionIsFromDG() const { return selectionFromDG; }

    uint GetPickFilter() const { return pick_filter; }
    double GetPickFaceAngle() const { return featureAngle; }

    uint GetDatumPickFilter()const
    {
        uint filter = (allow_datums) ? datum_pick_filter : 0;
        return filter;
    }
    uint GetSkinPickFilter()const { return skin_pick_filter; }
    uint GetStringerPickFilter() const { return stringer_pick_filter; }
    uint GetSketchPickMask()const { return sketch_pick_mask; }
    uint GetSketchSubMask()const { return sketch_sub_mask; }

    uint GetRefGeomPickFilter()const { return ref_geom_filter; }

    // this and other have the same pickable entities
    bool SamePickTypes(const sesCPickGC& other);
    bool AllowFaces()const;

    // Methods for picking attributes/glyphs
    void SetPickBCs(bool pickable) { pick_bcs = pickable; }
    void SetPickConnectors(bool pickable) { pick_connectors = pickable; }
    void SetPickInteractions(bool pickable) { pick_interactions = pickable; }
    void SetPickLoads(bool pickable) { pick_loads = pickable; }

    bool PickBCs() const { return pick_bcs; }
    bool PickConnectors() const { return pick_connectors; }
    bool PickInteractions() const { return pick_interactions; }
    bool PickLoads() const { return pick_loads; }

    bool SetUserSetNameEnabled(bool tf) { return userSetNameEnabled = tf; }
    bool UserSetNameEnabled() const { return userSetNameEnabled; }

	void SetIgnoreT(bool tf) { ignoreT = tf; }
	bool GetIgnoreT() const { return  ignoreT; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    ///////////////////////////////////////////////////////////////////
private:

    friend class brpPDO;
    friend class bmgPDO;
    friend class sesKPickOptionIntObj;
    friend class bmgPickMgr;
    friend class pslPickStep;
    friend class refRefPointPDO;

    bool AllowIntExtControl()const;
    void SetFilterMask(int mask);

    // Rest of private section contains only data members.
    bool pick_nonMeshable_edges; // 8
    bool pick_nonMeshable_vertices; // 9
    bool pick_attachmentPoints; // 10
    bool pick_attachmentLines; // 11
    bool pick_attachmentLineVertices; // 12

    bool pick_vertices; // 13
    bool pick_edges; // 14
    bool pick_faces; // 15
    bool pick_cells; // 16
    bool pick_ips; // 17
    bool pick_ignored_vertices; // 18
    bool pick_ignored_edges; // 19
    bool pick_geom_surfaces; // 20
    bool pick_mesh_surfaces; // 21
    bool pick_3DShellEdge_surfaces; // 22
    bool pick_Only3DShellEdge_surfaces; // 23
    bool pick_body; // 24
    bool pick_all_bodies; // 25
    bool pick_skins; // 26
    bool pick_stringers; // 27
    bool pick_one; // 28
    bool pick_retainedNodes; // 29
    bool pick_substructureElems; // 30
    bool pick_allSubstructureNodes; // 31
    bool pick_substructureElemsOnly; // 32

    bool pick_depth; // 33
    bool pick_sample; // 34

    bool pick_max_dim_entities; // 35

    bool pick_exclude_lower_dim_entities; // 36
    bool pick_features; // 37

    bool pick_xy_coord; // 38
    bool pick_xy_point; // 39

    bool disallow_ref_points; // 40
    bool filter_straight_edges; // 41
    bool filter_planar_faces; // 42
    bool filter_conical_faces; // 43
    bool filter_shell_faces; // 44
    bool filter_wire_edges; // 45
    bool filter_nonwire_edges; // 46
    bool filter_solid_bodies; // 47
    bool filter_shell_bodies; // 48
    bool filter_wire_bodies; // 49

    uint ref_geom_filter; // 52, 13
    uint options_filter; // 56, 14

    // Boolean maps for setting up masks
    cowMapInt2BitVect vertices; // 64
    cowMapInt2BitVect edges; // 88
    cowMapInt2BitVect faces; // 112
    cowMapInt2BitVect cells; // 136

    cowMapInt2BitVect elements; // 160
    cowMapInt2BitVect elementfaces; // 184
    cowMapInt2BitVect elementedges; // 208
    cowMapInt2BitVect nodes; // 232

    cowMapInt2BitVect ips; // 256
    cowMapInt2BitVect refPoints; // 280

    cowMapInt2BitVect datums; // 304

    // Mesh specific
    bool pick_solid_elements; // 328
    bool pick_shell_elements; // 329
    bool pick_wire_elements; // 330
    bool pick_point_elements; // 331

    uint pick_filter; // 336, 84
    uint datum_pick_filter; // 340, 85
    uint sketch_pick_mask; // 344, 86
    uint sketch_sub_mask; // 348, 87
    uint skin_pick_filter; // 352, 88
    uint stringer_pick_filter; // 356, 89

    double featureAngle; // 360, 45

    int numFaceLayers; // 368, 92

    bool allow_native_pick;  // 372, Allow native mesh ents to be picked?
    bool allow_disambiguation; // 373,
    bool allow_preselection; // 374
    bool allow_datums; // 375

    // Picking for attributes/glyphs
    bool pick_bcs; // 376
    bool pick_connectors; // 377
    bool pick_interactions; // 378
    bool pick_loads; // 379

    // picking mask for interior and exterior entities
    sesCPickThruEnum pickThru; // 380, 95

    // aperture shape and criteria
    sesCPickApertureTypeEnum apertureShape; // 384, 96
    g3dHitCriteriaEnum insideOutsideCrossing; // 388, 97

    //enabling flags for picking controls
    bool enablePickThru; // 392
    bool enableAperture; // 393

    // For keying in points
    bool usingPointKeyin; // 394
    bool twoDimensionalKeyin;// 395
    bool displayDefaultKeyin;// 396
    double  xKeyin; // 400, 50
    double  yKeyin; // 408, 51
    double  zKeyin;// 416, 52

    // For keying in integers
    bool usingIntegerKeyin; // 424
    int intKeyin; // 428, 107

    int highlightLevel;// 432, 108
    bool allow_RepeatedSelections; // 436

    clsxpListString geometrySetSelections;  // 440, Names of the geometry sets added to the selection
    clsxpListString nodeSetSelections;      // 480, Names of the node sets added to the selection
    clsxpListString elementSetSelections;   // 520, Names of the element sets added to the selection
    clsxpListString surfaceSelections;      // 560, Names of the surfaces added to the selection

    // TODO: isolines
    bool isoLines; // 600
    bool selectionFromDG; // 601

    // show translucency during picking
    bool pickGeomTranslucency; // 602
    bool pickMeshTranslucency; // 603
    bool pickSomeUnknown; // 604, todo, check name
    bool userSetNameEnabled; // 605

	bool ignoreT;

public:

    // Messaging/Database interface
    sesCPickGC(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid; // 608
};
#endif /* sesCPickGC_h */