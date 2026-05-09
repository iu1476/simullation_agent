#ifndef rgnFSet_h
#define rgnFSet_h

#include <cow2DArrayString.h>
#include <bdoTypes.h>
#include <ftrFeature.h>
#include <rgnCSetType.h>
#include <rgnCSpaceDimBits.h>
#include <rgnFMeshSetData.h>

#include <typTypeTag.h>
#include <clsUid.h>

//
// Forward declarations
//
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class rgnFSet : public ftrFeature
{
public:
    ///
    // Constructs rgnFSet object.
    //
    // pFList - in - Pointer to the feature list.
    // scName - in - Name of the set.
    //
    rgnFSet(ftrFeatureList* pFList, const QString& scName);

    ///
    // Copy constructor.
    //
    // objSet - in - Set to be copied.
    //
    rgnFSet(const rgnFSet& objSet);

    ///
    // Destructs rgnFSet object.
    //
    virtual ~rgnFSet()
    {
    } // Destructor rgnFSet

    virtual FeatureWeight GetWeight() const { return ftr_ZERO; }

    ///
    // Checks if the feature is detachable.
    //
    bool IsDetachable() const
    {
        return true;

    } // IsDetachable

    ///
    // Checks if the feature is displayable.
    //
    virtual bool IsDisplayable() const
    {
        return false;

    } // IsDisplayable

    const ftrFeatureList* ConstFeatureList() const;

    const rgnFMeshSetData* ConstMeshSetData() const;

    rgnFMeshSetData* MeshSetData();

    void SetMeshSetData(rgnFMeshSetData* = 0);

    bool HasSubstructureEntities() const;

    bool IsAllSubstructureRegion() const;

    ///
    // Returns the id of the instances referred by the set.
    //
    virtual cowListInt InstanceIds() const;

    virtual bool Regenerate(ftrFeatureList*);

    ///
    // Gets the id of instances edited by the set.
    //
    // qGeomChange - in  - ???
    // vInstId     - out - List of edited instance identifiers.
    //
    virtual void GetEditedInstances(bool qGeomChange, omiBlkBitVect& vInstId) const;

    ///
    // Checks if the set is internal
    //
    bool IsInternal() const
    {
        return _internal;

    } // IsInternal

    ///
    // Sets the internal flag.
    //
    void SetInternal(bool qInternal)
    {
        _internal = qInternal;

    } // SetInternal

    ///
    // Checks if the set is surface region.
    //
    virtual bool IsSurfaceRegion() const;

    ///
    // Checks if this set is a reinforcement
    //
    bool IsReinforcement() const
    {
        return _is_reinforcement;

    } // isReinforcement

    ///
    // Sets the reinforcement flag.
    //
    void SetReinforcement(bool qReinforcement)
    {
        _is_reinforcement = qReinforcement;

    } // SetReinforcement
        ///
    // Checks if this set is to be written to the input deck
    //
    bool IsWriteable() const
    {
        return _is_writeable;

    } // isWritable

    ///
    // Set _is_writeable flag
    ///
    void SetWriteable(bool tf = true)
    {
        _is_writeable = tf;
    }

    ///
    // Updates the instance time stamps.
    //
    void UpdateInstanceTimestamps();

    ///
    // Updates feature time stamps.
    //
    virtual void UpdateTimeStamps();

    ///
    // Get the feature entities as hit records.
    //
    // vPrimaryHit   - out - ???
    // vSecondaryHit - out - ???
    //
    virtual void GetFeatureEntities(
        omuVarrayPtr& vPrimaryHit,
        omuVarrayPtr& vSecondaryHit) const
    {

    } // GetFeatureEntities

    ///
    // Checks if the feature is editable in the locked state.
    //
    virtual bool EditableInLockedList() const
    {
        return true;

    } // EditableInLockedList

    ///
    // Checks if the feature can be allowed on invalid geometry.
    //
    virtual bool AllowOnInvalidGeometry() const;

    ///
    // Adds the feature to the dependency graph.
    //
    // graph - in - Reference to the graph.
    //
    virtual void AddToGraph(depGraph& graph) const;

    ///
    // Checks if the feature is ok. What kind of interface is this?
    //
    virtual bool OK() const
    {
        return  true;

    }

    ///
    // Gets the type bits of the set.
    //
    rgnCSetTypeBits GetTypeBits() const;

    ///
    // Sets the type bits of the set.
    //
    void SetTypeBits(rgnCSetTypeBits eSetType)
    {
        _setTypeBits = eSetType;

    }

    ///
    // Checks if the set contains any geometry.
    //
    bool ContainsGeometry() const
    {
        return _setTypeBits & rgnC_GEOMETRY_SET_TYPE;

    }

    ///
    // Checks if the set contains nodes.
    //
    bool ContainsNodes() const
    {
        return GetTypeBits() & rgnC_NODE_SET_TYPE;

    } // ContainsNodes

    ///
    // Checks if the set contains elements.
    //
    bool ContainsElements() const
    {
        return GetTypeBits() & rgnC_ELEMENT_SET_TYPE;
    }

    ///
    // Checks if the set contains only nodes.
    //
    bool ContainsOnlyNodes() const;

    ///
    // Checks if the set contains only geometry.
    //
    bool ContainsOnlyGeometry() const;

    ///
    // Checks if the set is a skin region.
    //
    bool IsSkinRegion() const
    {
        return _setTypeBits & rgnC_SKIN_SET_TYPE;

    } // IsSkinRegion

    ///
    // Checks if the set is a stringer region.
    //
    bool IsStringerRegion() const
    {
        return _setTypeBits & rgnC_STRINGER_SET_TYPE;

    } // IsStringerRegion

    ///
    // Sets the skin region type mask.
    //
    void SetSkinRegion()
    {
        _setTypeBits |= rgnC_SKIN_SET_TYPE;

    } // SetSkinRegion

    ///
    // Sets the stringer region type mask.
    //
    void SetStringerRegion()
    {
        _setTypeBits |= rgnC_STRINGER_SET_TYPE;

    } // SetStringerRegion

    ///
    // Checks if the set is a geometry region.
    //
    bool IsGeomRegion() const;

    ///
    // Checks if the set is a mesh region.
    //
    bool IsMeshRegion() const;

    //
    // Does it contain any native nodes/elements?
    //
    virtual bool ContainsNativeMesh() const;

    bool ContainsNativeElements() const;

    bool ContainsNativeNodes() const;

    ///
    // Gets the space type mask.
    //
    rgnCSpaceBits Space() const
    {
        return _space;

    }

    ///
    // Sets the space type mask.
    //
    void SetSpace(rgnCSpaceBits eSpaceType)
    {
        _space = eSpaceType;
    }

    ///
    // Gets the dimension type mask.
    //
    virtual rgnCDimBits Dim() const;

    ///
    // Checks if the set is point set.
    //
    virtual bool IsPointSet() const;

    ///
    // Checks if the set is reference point set.
    //
    virtual bool IsRefPointSet() const;

    ///
    // Checks if the set is a continuum region.
    //
    virtual bool IsContinuumRegion() const;

    ///
    // Checks if the set is a body set.
    //
    virtual bool IsBodySet() const;

    ///
    // Checks if the set is non-meshable wires.
    //
    virtual bool IsNonMeshableWires() const;

    ///
    // Checks if this contains only non-meshable wires or attachment lines
    //
    virtual bool IsNonMeshableWiresOrAttachmentLines() const { return false; }

    ///
    // Checks if this contains only attachment points
    //
    virtual bool IsAttachmentPoints() const { return false; }

    ///
    // Checks if this contains only attachment lines
    //
    virtual bool IsAttachmentLines() const { return false; }

    ///
    // Checks if this contains only attachments (points and/ lines)
    //
    virtual bool IsAttachments() const { return false; }

    ///
    // Checks if this contains only non-conforming nodes
    //
    virtual bool IsNonConformNodes() const;

    ///
    // Returns number of entities in the set.
    //
    virtual int NumberOfEntities() const;

    ///
    // Returns true if owner feature id exists (!= -1)
    ///
    virtual int OwnerFeatureId() const { return _ownerFeatureId; }

    ///
    // Sets the owner feature id
    ///
    virtual void SetOwnerFeatureId(int featId) { _ownerFeatureId = featId; }

    void GetRegionSummary(cow2DArrayString& summary) const;

public:
    //---------------------------------------------------------------------
    // Operator methods.
    //---------------------------------------------------------------------

    ///
    // Assignment operator.
    //
    rgnFSet& operator=(const rgnFSet& obj);

public:
    //---------------------------------------------------------------------
    // Runtime type defintion methods.
    //---------------------------------------------------------------------
    virtual const QString IdMapSuffix() const;
    ///
    // Returns dynamic type identifier.
    //
    virtual typTypeTag DynTypeId() const;

    ///
    // Returns the type identifier of the class.
    //
    static typTypeTag TypeId();

public:
    //---------------------------------------------------------------------
    // Database related methods
    //---------------------------------------------------------------------
    // Copy of Set ( for use by assemblies )
    virtual ftrFeature* Copy() const;

    ///
    // Constructor used during database read.
    //
    // readVisitor - in - Reference to the read visitor.
    //
    rgnFSet(const clsReadVisitor& readVisitor);

    ///
    // Writes the set data using the write visitor.
    //
    // writeVisitor - in - Reference to the write visitor.
    //
    virtual void DBWrite(const clsWriteVisitor& writeVisitor) const;

    ///
    // Initializes the meta data for database operations.
    //
    // classRegistrar - Reference to the class registrar.
    //
    static void InitializeMetadata(clsClassRegistrar& classRegistrar);

private:
    //---------------------------------------------------------------------
    // Hidden Operator methods.
    //---------------------------------------------------------------------

    ///
    // Equality operator
    //
    bool operator==(const rgnFSet&) const;

    ///
    // InEquality operator.
    //
    bool operator!=(const rgnFSet&) const;

protected:
    ///
    // Set type mask.
    //
    rgnCSetTypeBits    _setTypeBits; // 456, 114

    ///
    // Space type mask.
    //
    rgnCSpaceBits      _space; // 460, 115

    ///
    // Flag to indicate if the set is internal or external.
    //
    bool                _internal; // 464

    ///
    // Flag to indicate if the set contains any reinforcements.
    //
    bool                _is_reinforcement; // 465

    ///
    // Flag to indicate whether this set is to be written to the input deck
    //
    bool               _is_writeable; // 466

    ///
    // The feature id that owns this set
    ///
    int                _ownerFeatureId; // 468, 117

    rgnFMeshSetDataCOW _meshSetData; // 472, 59; 480, 60

private:
    //---------------------------------------------------------------------
    // Data for database operations.
    //---------------------------------------------------------------------

    ///
    // Unique identifier of the class.
    //
    clsUid m_ClsUid; // 488
};

#endif // !rgnFSet1_h