/* -*- mode: c++ -*- */
#ifndef rgnKRegion_h
#define rgnKRegion_h

//
// Begin Local Includes
//
#include <bdoDefaultInstId.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapInt2ListInt.h>
#include <cowMapInt2ArrayString.h>

#include <g3dPoint.h>
#include <g3dVector.h>
#include <gmlInstanceGC.h>
#include <gmlListComponent.h>
#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <rgnKTypes.h>
//
// Forward Declarations.
//
class ftrPrimaryObject;
class ftrFeatureList;
class rgnFSet;


class gdyDisplayRep;
class gdyCompositeHitSet;
class gdyEditor;
class sesCDisplayOptions;
class gmeReinforcementData;

enum rgnKVisibility
{
    rgnK_VISIBLE,
    rgnK_SOME_VISIBLE,
    rgnK_NOT_VISIBLE
};

//
// Class for accessing sets created on a primary object.
//
class rgnKRegion
{
public:
    enum rgnKClashType {
        SAME,      // 2 regions are identical
        SUBSET,    // this region is a complete subset of another
        SUPERSET,  // this region is a complete superset of another
        INTERSECT, // this region overlaps with another
        TOUCH,     // this region does not overlap with another but
        // some lower-order members (e.g. vertices) are shared
        DISJOINT   // 2 regions do not overlap or touch
    };

    // to retrieve normal or tangent vectors for display
    enum rgnKVector {
        rgnK_NORMAL,
        rgnK_TANGENT,
        rgnK_NOVECTOR
    };

    // to restrict display points to certain entity types--used for sets
    // that contain mixed-types, e.g. node+element
    enum rgnKDisplayFilter {
        rgnK_DISPLAY_ON_ALL,     // glyphs are displayed on all types of entity
        rgnK_DISPLAY_ON_NODES,   // glyphs are displayed only on nodes
        rgnK_DISPLAY_ON_ELEMENTS // glyphs are displayed only on elements
    };

    // Constructors, Destructor
    rgnKRegion();

    // Use next for regions with single owners
    rgnKRegion(const ftrFeatureList& flist,
        const QString& owner_name,
        const rgnFSet* set);

    // use next 2 for regions with multiple owners -
    // Eg: Part region transfered to instance has part and instance as
    // the 2 owners
    rgnKRegion(const ftrFeatureList& owner_flist,
        const ftrFeatureList& accessor_flist,
        const cowListString& ownerNames,
        const rgnFSet* set);

    rgnKRegion(const ftrFeatureList& owner_fl,
        const ftrFeatureList& accessor_fl,
        const rgnCRegion& ref);

    // Use this constructor if owner of region is not known
    rgnKRegion(const ftrPrimaryObject& accessor_po,
        const QString& modelName,
        const rgnCRegion& ref);


    rgnKRegion& operator=(const rgnKRegion& rgn);

    // copy constructor
    rgnKRegion(const rgnKRegion& rgn);

    // does not delete the set
    virtual ~rgnKRegion();

    // to delete internal set
    void DeleteSet();

    // Query
    const rgnCRegion& Ref() const
    {
        return _ref;

    } // Ref

    // Returns true if _set is NonNull, false otherwise
    //   - checkForReferenceGeom - will return false if reference geom exists
    bool IsValid(bool checkForReferenceGeom = true) const;

    // Returns T if all the original part instance ids are still present among
    // the set's active members. Returns F if a) some of the original part
    // instances have been deleted or suppressed or b) the set is now empty
    bool OriginalPartInstancesStillExist() const;

    void Highlight(
        gdyEditor* editor,
        bool qHighlight = true,
        int highlightLevel = 1,
        rgnKDoRefreshEnm refresh = rgnK_Refresh,
        bool highlight_both_sides = false,
        bool show_surface = true
    ) const;

    const rgnFSet& GetSet() const
    {
        return *_set;

    } // GetSet

    // return value from the similar rgnF_GeomSet call if set is valid,
    // 0 otherwise
    int NumGeomComponents(uint) const;
    int NumCells() const;
    int NumFaces() const;
    int NumEdges() const;
    int NumVertices() const;
    int NumRefPoints() const;
    int NumMeshNodes() const;
    int NumMeshElements() const;
    bool IsBodySet() const; // is this a set of bodies/elements only?
    bool IsPointSet() const; // Is this a set of points/nodes only
    bool IsRefPointSet() const; // Is this a set of points/nodes only
    bool IsNonMeshableWires() const; // is this a set of non meshable wires only
    bool IsNonMeshableWiresOrAttachmentLines() const; // is this a set of only non meshable wires and/or attachment lines
    bool IsSinglePoint() const;
    bool IsContinuumRegion()const;
    bool IsGeomRegion() const;
    bool IsMeshRegion() const;
    bool IsSurfaceRegion() const;
    bool ContainsAnalRigidSurf() const;
    bool IsReinforcement()const;

    bool GCsAssociatedWithMesh(bool& partially_associated) const;

    rgnCDimBits GetParentDim()const;

    cowListInt InstanceIds(bool includeRefPoints = true) const;

    // get nodes and elements
    // If instId is passed in, only nodes/elements belonging to that
    // instance are obtained.

    void GetNodeIds(
        cowMapInt2ListInt& idMap,
        int instId = bdoDefaultInstId,
        bool userLabels = false,
        bool ignoreExcludedInstances = false
    ) const
    {
        GetNodeIds(idMap, instId, userLabels, false, ignoreExcludedInstances);

    } // GetNodeIds

    // Get hits for all nodes belonging to the region
    // For geometry based region, gets all nodes associated with the geometry
    // If instId is passed in, only node hits belonging to that
    // instance are obtained.
    /* todo
    void GetNodeHits(gdy_CompositeHitSet& hitSet,
        int instId = bdoDefaultInstId,
        bool ignoreExcludedInstances = false) const;
        */
    void GetPorePressureNodeIds(
        cowMapInt2ListInt& idMap,
        int                  instId = bdoDefaultInstId,
        bool                 userLabels = false,
        bool                 ignoreExcludedInstances = false) const
    {
        GetNodeIds(idMap, instId, userLabels, true, ignoreExcludedInstances);

    } // GetPorePressureNodeIds

    void GetElementIds(
        cowMapInt2ListInt& idMap,
        cowMapInt2ListInt& faceIdxMap,
        cowMapInt2ArrayString& faceCodeMap,
        int instId = bdoDefaultInstId,
        bool userLabels = false,
        bool ignoreExcludedInstances = false
    ) const;

    void GetElementIds(
        cowMapInt2ListInt& idMap,
        cowMapInt2ArrayString* faceCodeMap,
        int instId = bdoDefaultInstId,
        bool userLabels = false,
        bool ignoreExcludedInstances = false
    ) const;

    void GetElementIds(
        cowListInt& elemIds,
        cowListInt& faceIndices,
        int instanceId,
        bool userLabels,
        bool ignoreExcludedInstances = false
    ) const;

    void GetRefPointNodeNumbers(
        cowMapInt2ListInt& idMap,
        const cowListInt& instIds,
        bool  userLabels = false,
        bool ignoreExcludedInstances = false)const;

    // getMeshReinfElemIds flag is applicable to orphan mesh ONLY.
    // Determines whether to get to get the underlying mesh region (element face/edge)
    // or the actual skin/stringer elements
    void GetHitRecords(omuVarrayPtr& recs, bool getMeshReinfElemIds = true, bool ignoreExcludedInst = false)const;

    // getElemIdsForSurf  - determines whether to get the element ids for surface regions
    // getNativeMeshHits  - gets the native mesh elements for their geometry counterparts
    // onlyExcluded       - only excluded entities
    // getElemIdsForReinf - *applicable to orphan mesh regions* determines whether to get
    //                       the underlying mesh or the actual skin/stringer elements

    void GetCompositeHits(
        gdyCompositeHitSet& hitset,
        bool                   getElemIdsForSurf = false,
        bool                   getNativeMeshHits = false,
        bool                   onlyExcluded = false,
        bool                   getElemIdsForReinf = true,
        bool                   ignoreExcludedInstances = false)const;
    /*
    void GetExcludedCompositeHits(
        gdyCompositeHitSet& hitset,
        bool                  getElemIdsForSurf = false,
        bool                  getNativeMeshHits = false,
        bool                  ignoreExcludedInstances = false)const;
        */
        // Return map of instance id to array of reinf ids
    void GetReinforcementElementIds(
        cowMapInt2ListInt& reinfIdMap,
        int                  instanceId,
        bool                 userLabels = false,
        bool                 ignoreExcludedInstances = false)const;

    // returns array of ome_Reinforcements corresponding to entities of set,
    // if the set is created on a reinforcement
    /*todo
    void FindReinforcements(int                           instId,
        const gme_ReinforcementData* rData,
        omuVarrayPtr& reinfs)const;
    */
    int NumAttachmentPts(int& others)const;
    int NumAttachmentLines(int& others)const;
    int NumAttachments(int& others) const;

    void GetGeomComponents(int instId,
        gmlListComponent& comps,
        omuVarrayInt& flips,
        cowMapInt2ArrayString& reinfs) const;
    void GetAllGeomComponents(gmlListInstanceGC& comps,
        omuVarrayInt& flips) const;
    void GetAllGeomComponents(gmlListInstanceGC& comps,
        omuVarrayInt& flips,
        cowMapInt2ArrayString& reinfs) const;
    void GetGeomHitRecords(int instId, omuVarrayPtr& recs, bool ignoreExcludedInst = false) const;
    void GetGeomHitRecords(omuVarrayPtr& recs, bool ignoreExcludedInst = false) const;

    // Get mesh contents
    // reinfElemids - determines whether to get the underlying mesh(element face/edge)
    //                or the actual skin/stringer elements
    void GetMeshHitRecords(omuVarrayPtr& comp_data,
        bool reinfElemIds = true,
        bool ignoreExcludedInstances = false) const;

    // Get list of journal numbers corrsponding to members.
    cowListInt GetVertexJournalNumbers(uint instId) const;
    cowListInt GetEdgeJournalNumbers(uint instId) const;
    cowListInt GetFaceJournalNumbers(uint instId) const;
    cowListInt GetCellJournalNumbers(uint instId) const;

    void GetGCJournalNumbers(
        cowMapInt2ListInt& instId_gcids,
        uint tag
    ) const;

    // returns names of part instacnes containing the region
    cowListString GetPartInstanceNames(const gdyDisplayRep& dispRep) const;

    // set this, and display will only be computed for visible entities
    rgnKVisibility SetDisplayVisibility(
        const sesCDisplayOptions& dO,
        const gdyDisplayRep& dispRep
    );

    void ClearDisplayVisibility();

    rgnKVisibility GetInvisibleInstances(
        cowListString& iList,
        const gdyDisplayRep& dispRep
    ) const;

    ////////////////////////////////////////////////////////////////////////
    // Intersection, overlapping and containment queries

    // The two regions (this and otherRegion) may be either geometric
    // or mesh type regions. If the two regions are of opposite type,
    // the method will return DISJOINT. Firstly, the method compares
    // the members of the two sets (i.e. regions) to determine if
    // they are either the SAME, a SUBSET, a SUPERSET, or INTERSECT.
    // If the two sets do not fall into one of these  categories the
    // method will perform the more extensive (and more expensive)
    // calculations to determine if lower-order  members of the two
    // sets TOUCH or if they are completely DISJOINT. The argument
    // 'clashList' returns the hit records  of all entities which
    // are shared.
    rgnKClashType Clash(
        const rgnKRegion& otherRegion,	// another region
        omuVarrayPtr& clashList		// hit records of the clash
    ) const;

    // Returns indexes to otherRegions list that are wholely
    // contained within this->rgnK_Region
    cowListInt GetSubregionsList(const QString& modelName,
        const ftrPrimaryObject& otherAccessor,
        rgnCRegionList& otherRegions) const;

    // Returns true if otherRegion is wholely within this->rgnK_Region
    bool Contains(const rgnKRegion& otherRegion) const;

    // Find if a region is made of more than one patch
    bool IsDisjoint() const;

    // is this region a special double-sided surface
    bool IsDoubleSidedSurface() const;

    // is this region a special 3D shell-edge surface
    bool Is3DShellEdgeSurface() const;

    // does this region contain only free edges
    bool ContainsOnlyFreeEdges() const;

    // is accessor flist
    bool IsAccessor(const ftrFeatureList*) const;

    // is owner
    bool IsOwner(const ftrFeatureList*) const;

protected:
    rgnKClashType GeomClash(const rgnKRegion& otherRegion,
        omuVarrayPtr& clashList) const;
    rgnKClashType MeshClash(const rgnKRegion& otherRegion,
        omuVarrayPtr& clashList) const;

    void DecomposeToVertices(omuVarrayPtr& regionVertices) const;
    void DecomposeToEdges(omuVarrayPtr& regionVertices) const;

    const rgnFSet* FindSet()const;

    // Returns Unique list of instance ids of reference points in the set
    void GetRefPointInstanceIds(cowListInt&) const;

    void RemovePartialVtpEntities(
        gmlListComponent& components,
        omuVarrayInt& flips,
        const omuVarrayInt& vtpMatches,
        cowMapInt2ArrayString& reinfs,
        int instId
    )const;

private:
    void GetNodeIds(
        cowMapInt2ListInt& idMap,
        int instId,
        bool userLabels,
        bool pore_pressure_nodes_only,
        bool ignoreExcludedInst
    ) const;

protected:
    rgnCRegion             _ref; // 8, 1

    const ftrFeatureList* _owner_flist; // 128, 16

    const ftrFeatureList* _accessor_flist; // 136, 17

    const rgnFSet* _set; // 144, 18

    double _time_stamp; // 152, 19

    cowListInt _invisibleInstanceIds; // 160, 

    gmlListInstanceGC _geomComponents; // 192

    omuVarrayInt _geomFlips; // 224

    cowMapInt2ArrayString _reinfNames; // 256 Map of index to reinfNames

};

#endif  // #ifdef rgnKRegion_h