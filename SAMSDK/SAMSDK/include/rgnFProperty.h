/* -*- mode: c++ -*- */
#ifndef rgnFProperty_h
#define rgnFProperty_h

//
// Includes
//

// Begin local includes

#include <rgnFGeomSet.h>
#include <caxEnum.h>
#include <clsUid.h>
#include <gmlInstanceGC.h>
#include <omiIntTablePtr.h>
#include <omuVarrayInt.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//
class rgnFPartInstEntityCnt
{
public:
    rgnFPartInstEntityCnt(int iPartInstId)
    {
        m_PartInstId = iPartInstId;
        m_CellCnt = m_FaceCnt = m_EdgeCnt = m_VtxCnt = 0;
    }

    int m_CellCnt;
    int m_FaceCnt;
    int m_EdgeCnt;
    int m_VtxCnt;

private:
    int m_PartInstId;
};

// enum rgnFGeomEntType {
//     rgn_AllCells = 1000,
//     rgn_AllFaces,
//     rgn_AllEdges,
//     rgn_AllVertices,
//     rgn_UnknownGeoEntity
// };

class rgnFProperty : public rgnFGeomSet
{
public:

    // Constructor for GEOM set (heterogeneous)
    rgnFProperty(
        ftrFeatureList*,                  	// Previous Feature
        const omuVarrayPtr* vrec,          	// brp_HitRecord* of verts
        const omuVarrayPtr* erec,          	// brp_HitRecord* of edges
        const omuVarrayPtr* frec,          	// brp_HitRecord* of faces
        const omuVarrayPtr* crec,          	// brp_HitRecord* of cells
        omuVarrayInt& set_ids,		// sets, if any
        const QString& name,                 // Name of Region
        caxMigrationType how_to_split,
        caxMigrationType how_to_merge,
        caxPropertyKind property_kind,      // section, load, etc
        uint dominance_level = 0
    );

    rgnFProperty(
        ftrFeatureList*,                  	// Previous Feature
        gmlListInstanceGC prop_carriers,       // List of carriers
        caxMigrationType how_to_split,
        caxMigrationType how_to_merge,
        caxPropertyKind property_kind,      // section, load, etc
        uint dominance_level = 0,
        bool ignored_gcs = false  // true if carriers are ignored (virtual) entities
    );


    // Operators
    rgnFProperty(const rgnFProperty&);
    rgnFProperty& operator=(const rgnFProperty&);

    // Does this feature occlude another feature (which one?)
    virtual bool IsOccludeProp(typTypeTag& occludedType) const;

    // Member functions

    bool Regenerate(ftrFeatureList*);

    void RegeneratePostRecover(ftrFeatureList* fl,
        gmlListComponent& carriers,
        omuVarrayInt& part_inst);

    virtual bool AttachValue(gmlGeometricComponent* comp,
        uint inst_feat_id) = 0;

    virtual void GetFeatureEntities(omuVarrayPtr& primaryHits,
        omuVarrayPtr& secondaryHits)const {};

    virtual bool EditableInLockedList() const;

    // if an instance is being deleted, should the associated 
    // entities in the property be deleted?
    virtual bool OkToDeleteInstanceEntities()const { return true; }

    int NumCarriers() const 
    {
        return (_num_vertices + _num_edges + _num_faces + _num_cells);
    }

    /////////////////////////////////////////////////////////////////
        // Messaging/database interface
        //

    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    /* todo
    rgnFProperty* DeepCopy() const
    {
        return (rgnFProperty*)(this->rgnFGeomSet::DeepCopy());
    }
    */

protected:

    omuVarrayInt _set_ids;
    caxPropertyKind _property_kind;      // section, load, etc
    uint _dominance_level;    //

    /////////////////////////////////////////////////////////////////
    // Operators (hidden)

    ////////////////////////////////////////////////////////////////////////////////////
    // Dhiraj (05/04/09): If we decide to add the property to the entire part or
    // assembly uncomment the methods below - you should probably be able to reuse
    // quite a bit of it (will also depend on how you decide to do it at that time).
    // You will also need to add database support for the enum variable m_EntType,
    // create a new constructor and modify the commands and the GUI.

//     void GetComponents(ftrFeatureList *fl, gmlListComponent& components,
//                        omuVarrayInt& part_inst);

//     bool WholeModel(ftrFeatureList *fl);
//     void GetWholeModel(ftrFeatureList *fl, gmlListComponent& components,
//                        omuVarrayInt& part_inst);
//     void GetPartInstIdEntCountMap(omiIntTablePtr& partInstIdEntCnt);
//     void DeletePartInstIdEntCntMap(omiIntTablePtr& partInstIdEntCnt);

    bool operator==(const rgnFProperty&) const;
    bool operator!=(const rgnFProperty&) const;

public:

    // Messaging/Database interface
    rgnFProperty(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_IdsClsUid;

    //rgnFGeomEntType m_EntType;
    omuVarrayInt m_PartInstIds;
};

#endif  // #ifdef rgnFProperty_h