/* -*- mode: c++ -*- */
#ifndef rgnFGeomSet_h
#define rgnFGeomSet_h

//
// Includes
//


//
// Begin local includes
//

#include <rgnCSetType.h>
#include <rgnFSet.h>
#include <bdoTypes.h>
#include <clsxo1DArrayList.h>
#include <omuVarray.h>

#include <cowListInt.h>
#include <cowMapInt2ArrayString.h>
#include <gmlListComponent.h>
#include <gmlInstanceGC.h>

#include <typTypeTag.h>
#include <omiBlkBitVect.h>
#include <omuTablePtr.h>
#include <omuVarrayInt.h>
#include <clsUid.h>

class geuCellDescriptor;
class geuFaceDescriptor;
class geuEdgeDescriptor;
class geuVtxDescriptor;
class geuGeomDescriptor;
class geuFeatureDescriptor;
class gmlGeometricComponent;
class gmlGeometricModel;
class gmlBoolMap;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

#ifndef SetCompTypeDefined
#define SetCompTypeDefined

enum rgnFCompType
{
    rgnF_VERT,
    rgnF_EDGE,
    rgnF_FACE,
    rgnF_CELL
};

#endif

//
// This class manages geometry related sets.
//
class rgnFGeomSet : public rgnFSet
{
public:
    ///
    // Constructs rgnFGeomSet object.
    //
    // fList        - Pointer to the feature list.
    // vrec         - Array of pointers to brp_HitRecord of vertices.
    // erec         - Array of pointers to brp_HitRecord of edges.
    // frec         - Array of pointers to brp_HitRecord of faces.
    // crec         - Array of pointers to brp_HitRecord of cells.
    // rrec         - Array of pointers to brp_RefHitRecord of reference points.
    // name         - Name of the region.
    // how_to_split - ???
    // how_to_merge - ???
    //
    rgnFGeomSet(ftrFeatureList* fList,
        const omuVarrayPtr* vrec,
        const omuVarrayPtr* erec,
        const omuVarrayPtr* frec,
        const omuVarrayPtr* crec,
        const omuVarrayPtr* rrec,
        const QString& name,
        caxMigrationType     how_to_split = cax_SPLIT_COPY,
        caxMigrationType     how_to_merge = cax_MERGE_EXPAND,
        rgnCSetTypeBits      setTypeBits = rgnC_GEOMETRY_SET_TYPE,
        cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());

    ///
    // Constructs rgnFGeomSet object.
    //
    // fList          - Pointer to the feature list.
    // vGcAndInstId   - List of pairs (geometric component and instance id).
    // how_to_split   - ???
    // how_to_merge   - ???
    // is_vtp_feature - Flag to indcate if it is virtual topology feature.
    //
    // NOTE: Does not support reference points and set exclusion.
    //
    rgnFGeomSet(ftrFeatureList* fList,
        const gmlListInstanceGC& vGcAndInstId,
        caxMigrationType          how_to_split = cax_SPLIT_COPY,
        caxMigrationType          how_to_merge = cax_MERGE_EXPAND,
        bool                       is_vtp_feature = false,
        rgnCSetTypeBits           setTypeBits = rgnC_GEOMETRY_SET_TYPE,
        cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString(),
        bool ignored_gcs = false);  // true if vGcAndInstId are ignored (virtual entities


 ///
 // Destroys the rgnFGeomSet object.
 //
    virtual ~rgnFGeomSet();

    ///
    // Method invoked before deletion of this feature.
    //
    // deleteFromIntermediateGMS - ???
    // deletingAllFeatures       - ???
    //
    void PreDelete(bool deleteFromIntermediateGMs, bool deletingAllFeatures);

    ///
    // Suppresses the feature.
    //
    // user_supp - Flag to indicate if this is suppressed by user.
    //
    void Suppress(bool user_supp = true);

    ///
    // Returns suffix for building the id map.
    //
    // NOTE: Used internally by ftrfeaturelist to build name-id map.
    //
    virtual const QString IdMapSuffix() const;

    ///
    // Copy constructor.
    //
    rgnFGeomSet(const rgnFGeomSet&);

    ///
    // Assignment operator.
    //
    rgnFGeomSet& operator=(const rgnFGeomSet&);

    ///
    // Creates and returns a new copy of 'this' object.
    //
    virtual ftrFeature* Copy() const;

    ///
    // Checks if 'this' set is a element set.
    //
    bool IsGeomElemSet() const;

    ///
    // Records given input.
    //
    // fList        - Pointer to the feature list.
    // vrec         - Array of pointers to brp_HitRecord of vertices.
    // erec         - Array of pointers to brp_HitRecord of edges.
    // frec         - Array of pointers to brp_HitRecord of faces.
    // crec         - Array of pointers to brp_HitRecord of cells.
    // rrec         - Array of pointers to brp_RefHitRecord of reference points.
    // how_to_split - ???
    // how_to_merge - ???
    void RecordInput(ftrFeatureList* fList,
        const omuVarrayPtr* vrec,
        const omuVarrayPtr* erec,
        const omuVarrayPtr* frec,
        const omuVarrayPtr* crec,
        const omuVarrayPtr* rrec,
        caxMigrationType     how_to_split,
        caxMigrationType     how_to_merge,
        cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());


    ///
    // Records the given input.
    //
    // fList          - Pointer to the feature list.
    // vGcAndInstId   - List of pairs (geometric component and instance id).
    // how_to_split   - ???
    // how_to_merge   - ???
    // is_vtp_feature - Flag to indcate if it is virtual topology feature.
    //
    void RecordInput(ftrFeatureList* fList,
        const gmlListInstanceGC& vGcAndInstId,
        caxMigrationType          how_to_split,
        caxMigrationType          how_to_merge,
        bool                       is_vtp_feature,
        cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());

    void RecordIgnoredGCsInput(ftrFeatureList* fList,
        const gmlListInstanceGC& vGcAndInstId,
        caxMigrationType          how_to_split,
        caxMigrationType          how_to_merge);

    ///
    // Returns list of instance ids associated with 'this' set.
    //
    virtual cowListInt InstanceIds() const;

    ///
    // Appends given records to the geometric set.
    //
    // featList   - in - Reference to the feature list.
    // vVertexRec - in - Reference to the vertex record.
    // vEdgeRec   - in - Reference to the edge record.
    // vFaceRec   - in - Reference to the face record.
    // vCellRec   - in - Reference to the cell record.
    //
    virtual void AppendRecords(ftrFeatureList& featList,
        const omuVarrayPtr& vVertexRec,
        const omuVarrayPtr& vEdgeRec,
        const omuVarrayPtr& vFaceRec,
        const omuVarrayPtr& vCellRec,
        cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());

    ///
    // Gets the carrier data.
    //
    // carriers  - List to be updated with carries.
    // instances - List to be updated with instance ids.
    // original  - ???
    //
    void GetCarriers(gmlListComponent& carriers, omuVarrayInt& instances, bool original = false);

    ///
    // Checks if the given geometric component is a carrier.
    //
    bool IsCarrier(gmlGeometricComponent* comp, bool original = false);

    ///
    // Checks if this is a mapped set.
    //
    bool IsMapped() const
    {
        return _is_Mapped;

    } // isMapped

    ///
    // Sets the mapped flag.
    //
    void SetMapped(bool qMapped)
    {
        _is_Mapped = qMapped;

    } // SetMapped

    ///
    // Gets the dimension bits.
    //
    rgnCDimBits Dim() const;

    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    ///
    // Regenerates the feature.
    //
    // fList - Pointer to the feature list.
    //
    bool Regenerate(ftrFeatureList* fList);

    ///
    // Recovers the input based on the descriptors.
    //
    // components   - List of recovered components.
    // part_inst    - Array of instance ids.
    // flips        - Array of flip flags.
    // vtpMatches   - Array of flags to indicate if the component was recovered
    //                as vtp entity.
    // allowLWInsts - Flag to allow recovering from light weight instances. 
    // fromInstId   - Recover from given instance id. -1 for all instances.
    //
    virtual void RecoverInput(gmlListComponent& components,
        omuVarrayInt& part_inst,
        omuVarrayInt& flips,
        omuVarrayInt& vtpMatches,
        cowMapInt2ArrayString& reinfNames,
        bool                allowLWInsts = false,
        int                 fromInstId = -1);

    ///
    // Retruns 'true' to allow geometry catalog update.
    //
    bool ShouldUpdateGeomCat() const
    {
        return true;

    } // ShouldUpdateGeomCat

    ///
    // Returns number of reference point descriptors this geom set contains.
    //
    int NumRefPointDescriptors() const
    {
        return _num_ref_points;

    } // NumRefPointDescriptors

    ///
    // Returns array of reference point descriptor pointers.
    //
    const geuFeatureDescriptor** ConstGetRefPointDescriptors() const
    {
        return (const geuFeatureDescriptor**)_ref_point_descriptors;

    } // ConstGetRefPointDescriptors

    ///
    // Returns array of vertex descriptor pointers.
    // Intentionally made it non_const
    geuVtxDescriptor** GetVtxDescriptors(int& oNumVertices) const
    {
        oNumVertices = _num_vertices;
        return (geuVtxDescriptor**)_vtx_descriptors;
    }

    bool ReplaceVertexRecords(int iNumRecs, geuVtxDescriptor** ipVtxRecs);

    ///
    // Gets reference point hit records.
    //
    void GetRefPoints(omuVarrayPtr& vRefPt) const;

    ///
    // Checks if the set contain lower dimension exclusion data.
    //
    bool HasLowerDimensionExclusionData() const;

    ///
    // Gets the feature entities. This is a stub method.
    //
    virtual void GetFeatureEntities(omuVarrayPtr& primaryHits,
        omuVarrayPtr& secondaryHits) const
    {
    } // GetFeatureEntities

    ///
    // Checks if this is a point set.
    //
    virtual bool IsPointSet() const;

    ///
    // Checks if this is a reference point set.
    //
    virtual bool IsRefPointSet() const;

    ///
    // Checks if this is continuum region.
    //
    virtual bool IsContinuumRegion() const;

    ///
    // Checks if this is a body set.
    //
    virtual bool IsBodySet() const;

    ///
    // Checks if this contains only non meshable wires
    //
    virtual bool IsNonMeshableWires() const;

    ///
    // Checks if this contains only non meshable wires or attachment lines
    //
    virtual bool IsNonMeshableWiresOrAttachmentLines() const;

    ///
    // Checks if this contains only attachment points
    //
    virtual bool IsAttachmentPoints() const;

    ///
    // Checks if this contains only attachment lines
    //
    virtual bool IsAttachmentLines() const;

    ///
    // Checks if this contains only attachments
    //
    virtual bool IsAttachments() const;

    ///
    // Checks if relaxed virtual topology checks is used.
    //
    virtual bool UseRelaxedVtpChecks() const;

    ///
    // Checks if it has virtual topology feature. Simply returns false.
    //
    virtual bool IsVtpFtr() const
    {
        return false;

    } // IsVtpFtr

    ///
    // Returns number of entities in the set.
    //
    int NumberOfEntities() const;
    int NumVertices() const { return _num_vertices; }
    int NumEdges() const { return _num_edges; }
    int NumFaces() const { return _num_faces; }
    int NumCells() const { return _num_cells; }

    ///
    // Returns a flag to indicate if an instance is being deleted, if it is
    // okay to delete the associated entities in the property be deleted.
    //
    virtual bool OkToDeleteInstanceEntities()const
    {
        return false;

    } // OkToDeleteInstanceEntities

    ///
    // Deletes the entities associated with the given instance identifiers.
    //
    // instIds - Vector of instance identifiers.
    //
    virtual bool DeleteInstanceEntities(const omiBlkBitVect& instIds);

    ///
    // Updates the set with new persistance identifiers.
    //
    void Update(omuTablePtr* persIdMaps);

    ///
    // Updates the set with new descriptors using the boolean map.
    //
    // featList - in - Reference to the feature list.
    // boolMap  - in - Persistent id mapping.
    // iInstId  - in - Id of the affected instance.
    //
    void UpdateDescriptors(ftrFeatureList& featList,
        gmlBoolMap& boolMap,
        int               iInstId);

    ///
    // Gets the flip flag.
    //
    // type  - Geometrice component type.
    // index - ???
    //
    virtual int GetFlip(gmlCompType type,
        int          index);

    ///
    // Updates the surface type.
    //
    // type      - Geometrice component type.
    // surfArray - ???? 
    //
    virtual void UpdateSurfType(gmlCompType         type,
        const omuVarrayInt& surfArray);

    ///
    // Cleans up all member variables. Deletes all the allocated memory.
    //
    void Clean();


    /////////////////////////////////////////////////////////////////
    // Messaging/database interface
    //
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    /* todo
    ///
    // Performs a deep copy.
    //
    rgnFGeomSet * DeepCopy() const
    {
        return (rgnFGeomSet*)(this->rgnFSet::DeepCopy());

    } // DeepCopy
    */
public:
    /////////////////////////////////////////////////////////////////
    // Messaging/Database interface
    //
    rgnFGeomSet(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

protected:
    ///
    // Flattens virtual components.
    //
    // vGC     - List of recovered geometric components.
    // vInstId - List of instance identifiers.
    //
    void FlattenVirtualComponents(gmlListComponent& vGc,
        omuVarrayInt& vInstId,
        cowMapInt2ArrayString& reinfs) const;

    ///
    // Sets warning message if necessary.
    //
    // nVertex_Found - Number of vertices found in the set.
    // nEdge_Found   - Number of edges found in the set.
    // nFace_Found   - Number of faces found in the set.
    // nCell_Found   - Number of cells found in the set.
    //
    void SetWarningMessage(int nVertex_Found,
        int nEdge_Found,
        int nFace_Found,
        int nCell_Found);
    ///
    // Recovers the geometric component.
    //
    const gmlGeometricComponent* RecoverComponent(
        geuGeomDescriptor* descr,
        uint                 ind,
        rgnFCompType        type,
        bool                 allowLWInsts,
        bool& isLightweight);

    ///
    // Recovers the geometric component.
    //
    // pDescr - Pointer to the descriptor.
    //
    const gmlGeometricComponent* RecoverComponent(
        geuGeomDescriptor* pDescr);

    ///
    // Recover the geometric component using the descriptor and given model.
    //
    // pDescr     - Pointer to the descriptor.
    // pGeomModel - Pointer to the geometric model.
    //
    virtual gmlGeometricComponent* RecoverGC(
        geuGeomDescriptor* pDesc,
        const gmlGeometricModel* pGeomModel);

    ///
    // Recovers the geometric component during creation from the array of
    // geometric components.
    //
    // iNdx      - Index to the fetch the geometric component.
    // eCompType - Component type to recover.
    //
    const gmlGeometricComponent* RecoverComponent(uint          iNdx,
        rgnFCompType eCompType);

    ///
    // Removes acis attributes associated with 'this' set.
    //
    void RemoveAcisAttrs();

    ///
    // ?????
    //
    void UpdateIsBodyCandidate(const gmlGeometricComponent* comp);

    ///
    // Clears temporary entity arrays.
    //
    void ClearTemporaryEntityArrays();

    /////////////////////////////////////////////////////////////////
    // Operators (hidden)
    //
    bool operator==(const rgnFGeomSet&) const;
    bool operator!=(const rgnFGeomSet&) const;

private:
    ///
    // Assigns the member attributes from the given object to 'this' object.
    //
    void Assign(const rgnFGeomSet& obj);

protected:
    ///
    // Vertex data.
    //
    int                        _num_vertices;
    geuVtxDescriptor** _vtx_descriptors;
    omuVarrayInt              _vertIsExcluded;

    ///
    // Edge data.
    //
    int                       _num_edges;
    geuEdgeDescriptor** _edge_descriptors;
    omuVarrayInt             _edgeIsExcluded;

    ///
    // Face data.
    //
    int                     _num_faces;
    geuFaceDescriptor** _face_descriptors;
    omuVarrayInt           _faceIsExcluded;


    // Reinforcement data (use IsSkinRegion() and IsStringerRegion()
    // to determine what type of reinforcement this is
    // One set cannot hold both
    cowMapInt2ArrayString  _reinfNames;

    ///
    // Cell data.
    //
    int                     _num_cells;
    geuCellDescriptor** _cell_descriptors;

    ///
    // Reference point data.
    //
    int                      _num_ref_points;
    geuFeatureDescriptor** _ref_point_descriptors;

    //
    // Flag to indicate how the mark has to be propagated when the
    // geometric entity is split by boolean operation.
    //
    caxMigrationType _how_to_split;

    //
    // Flag to indicate how the mark has to be propagated when the
    // geometric entity is merged by boolean operation.
    //
    caxMigrationType _how_to_merge;

    //
    // Flag to indicate if this is a body set.
    //
    bool              _is_bodySet;

    //
    // Flag to indicate if this is a mapped set. Set created by mapping
    // from another primary object to the owning primary object.
    //
    bool _is_Mapped;

    ///
    // Transient, not saved to database.
    //
    omiBlkBitVect    _instIdsVect;

    //
    // Transient, flag to indicate if regeneration is happening.
    //
    // We cannot rely on _mode variable, as there are only two modes (Create
    // or Regenr). RecoverInput is also called from outside directly.
    //
    bool              _qRegenerating;

private:
    const gmlGeometricComponent** _verts;
    const gmlGeometricComponent** _edges;
    const gmlGeometricComponent** _faces;
    const gmlGeometricComponent** _cells;

    //
    // Transient data NOT saved to DB.
    //
    bool _useRelaxedVtpChecks;

private:
    clsUid m_ClsUid;
    clsUid m_VertexDescriptorsClsUid;
    clsUid m_EdgeDescriptorsClsUid;
    clsUid m_FaceDescriptorsClsUid;
    clsUid m_CellDescriptorsClsUid;
    clsUid m_RefPointDescriptorsClsUid;
    clsUid m_VertIsExcludedClsUid;
    clsUid m_EdgeIsExcludedClsUid;
    clsUid m_FaceIsExcludedClsUid;
    clsUid m_reinfNamesKeysClsUid;
    clsUid m_reinfNamesValuesClsUid;
    clsUid m_reinfNamesValSizesClsUid;

}; // Class rgnFGeomSet

#endif  // #ifdef rgnFGeomSet_h