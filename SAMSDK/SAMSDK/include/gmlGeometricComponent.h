//* -*- mode: c++ -*- */
#ifndef gmlGeometricComponent_h
#define gmlGeometricComponent_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

 #include <caxEnum.h>
#include <caxStruct.h>
#include <gdyCompositeHit.h>
#include <gslBBox.h>
#include <idbUtils.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <omuVarrayPtr.h>
#include <gmlCompType.h>
#include <clsUid.h>

class gmlGeometricModel;
struct caxDisplayMesh;

class gslPoint;
class attAttrib;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//

//
// Class definition
//
enum gmlNodeType { gml_FREE, gml_SLIDE, gml_FIXED };

class gmlGeometricComponent
{
public:
    // Constructors, Destructor

    // constructor for a GC with an CAX representation
    gmlGeometricComponent(
        gmlGeometricModel&,           // owner of this GC
        caxENTITY const               // CAX representation
    );

    virtual gmlGeometricComponent* Copy(
        gmlGeometricModel&, // Owner of the new gc
        void* const          // Cax rep of the new GC
    ) const = 0;


    virtual ~gmlGeometricComponent();

    // Operators 

    //    gmlGeometricComponent& operator=(const gmlGeometricComponent&);
    bool operator==(const gmlGeometricComponent&) const;
    bool operator!=(const gmlGeometricComponent&) const;

    // Member functions
  // BEGIN CODE GRABBER BLOCK
    virtual gdyCompHitType GetGdyType() const = 0;
    virtual uint GetGdyGCId() const;

    const gmlGeometricModel& Model() const;
    gmlGeometricModel* ModelNonConst() { return _model; }

    void SetModel(gmlGeometricModel* it)
    {
        _model = it;
    };

    const gmlGeometricComponent* PtrOriginalGC() const;

    virtual void SetOriginalGC(
        const gmlGeometricComponent*
    );

    int GetOriginalGCIndex() const { return _orig_masked_index; }
    void SynchOriginalGCIndex() { _orig_masked_index = _masked_index; }
    void SetOriginalGCIndex(int idx) { _orig_masked_index = idx; }

    void RemoveFacets();
    void SetGenFacetsOnDemand(bool genFacetsOnDemand = true)
    {
        _genFacetsOnDemand = genFacetsOnDemand;
    }
    virtual void RewireDisplayMesh() {}
    void SetDisplayMesh(caxDisplayMesh* mesh) { _display_mesh = mesh; }


    virtual caxBBox GetCaxBox() const = 0;
    virtual gslBBox GetBBox() const;
    virtual void CopyBBox(const gmlGeometricComponent* from) {};
    virtual int CompMask() const = 0;
    virtual gmlCompType CompType() const = 0;

    attAttrib* GetAttrib() const;

    void SetAttribHook(attAttrib*);


    const caxENTITY& CaxRepresentation() const;

    caxDisplayMesh* CopyDisplayMesh() const;
    virtual caxDisplayMesh* DisplayMesh() const { return _display_mesh; }

    void AppendProperties(uint type, uint inst_feat_id,
        omuVarrayPtr& prop_array) const;

    // component order of creation, from 1 to n
    // each component type has range 1-n
    int GetGCIndex() const;

    void SetMaskedIndex(int the_value) {
        _masked_index = the_value;
    }

    // The relax_vtp_check only has relevance for virtual topology.
    virtual int GetModOpId(bool relax_vtp_checks = true) const;

    virtual int GetMaskedModOpId(bool relax_vtp_checks = true) const;

    virtual caxPersId GetPersId() const { return (_pers_id); }

    virtual caxPersId GetParentPersId() const { return (_parent_pers_id); }


    void SetPersId(caxPersId id) {

        _pers_id = id;
    }


    void SetParentPersId(caxPersId id) {
        _parent_pers_id = id;
    }

    virtual void CopyPersIds(const gmlGeometricComponent* from);

    caxGeneratorType GetGeneratorType() const;

    virtual bool IsVirtualTopology() const = 0;
    virtual bool IsVirtualTopologyByCombine() const = 0;

    bool IsCurrent() {
        return _is_current;
    }

    void SetAsCurrent(bool val) {
        _is_current = val;
    }

    // Does this component represent a body in physical sense (ie is this 
    // component of highest dimension in its model)
    virtual bool IsBodyCandidate() const = 0;

    virtual gslPoint GetArbitraryPointIn() const = 0;
    virtual caxContainment PointContainment(const gslPoint&) const = 0;
    //    virtual caxContainment CoedgeContainment(const gmlCoedgeGI&, bool) const;

    virtual void GetMassProp(gslPoint& centroid, double& size, double accuracy = 1e-6) const = 0;

    virtual bool GetClosestPoint(const gslPoint& point_in, gslPoint& found_pnt) const;

    void SetCaxEntity(caxENTITY);

    static gmlGeometricComponent* GetFromBackPointer(const caxENTITY&,
        bool original = false);

    // Gets ids of all sets created on this GC
    cowListInt GetSetIds()const;

    // Returns the reinforcement names on this component with a given name
    // Name will be of the form "HKS_ATTRIB_REINF_" + feature_id
    void GetReinforcementNames(const QString& name,
        cowListString& names) const;

    bool GetStringAttribute(
        const QString& name,
        QString& value
    ) const;
    // END CODE GRABBER BLOCK
private:


    caxPersId _pers_id;  // 8, 2;12,3; 16,4;persistent id 

    caxPersId _parent_pers_id;  // 20, 5;24, 6;28, 7;persistent id of parent 
                  // (unsplit) face or edge

    bool _is_current;   //32 NYI  - TRUE if this has a matching  Geom Kernel component

    gmlNodeType _smooth_flag;  // 36, 9, behavior of nodes lying on this GC during mesh smoothing

    attAttrib* _attrib_hook; // 40, 5

protected:

    void CopyBaseData(const gmlGeometricComponent*);

    gmlGeometricModel* _model;     // 48,6, owner of this GC
    caxDisplayMesh* _display_mesh; // 56,7
    bool _genFacetsOnDemand; // 64, 64
private:
    const gmlGeometricComponent* _original_gc; // 72, 9
    // pointer to corr. GC on original GM
                    // this member cannot be a reference 
                    // because in non-copy-GM cases it is NULL

    caxENTITY _caxentity;         // 80, 10, corr. ACIS entity

    int _feature_id;            // 88, 22, also called modOpId 

private:
    int _masked_index;     // 92, 23, order in which this component is encountered
    int _orig_masked_index; // 96, 24
    // in this gmlGeometricModel, masked to be unique

public:
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    
    gmlGeometricComponent* DeepCopy() const 
    {
        return (gmlGeometricComponent*)DDBDeepCopyPtr(this, DynTypeId());
    }
    
    bool IsA(typTypeTag) const;
public:
    // Messaging/Database interface
    gmlGeometricComponent(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid; // 104
};

#endif  // #ifdef gmlGeometricComponent_h