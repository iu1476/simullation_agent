/* -*- mode: c++ -*- */
#ifndef mgcElemTypeController_h
#define mgcElemTypeController_h

//
// Includes
//

// Begin local includes
#include <attAttrib.h>
#include <caxMeshPropData.h>
#include <bmeElementData.h>
/*todo
#include <gmeElemTypeAssigner.h>
*/
#include <QString>
#include <cowListString.h>
#include <cowListInt.h>
#include <gmlInstanceGC.h>

#include <mgnCElemTypeTypes.h>

/*todo
#include <mmsElemTypeAttribs.h>
*/
#include <gmlListComponent.h>


//
// Class definition
//

class gmlGeometricComponent;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlCellGI;
class gmlScopedGCBitVect;
class ftrPrimaryObject;
class ftrFeatureList;
class ftrEvaluatedRep;
class gdyCompositeHitSet;
class mgtMeshPart;


class mgcElemTypeController
{
public:
    // Constructors, Destructor

    mgcElemTypeController(const QString& model_name,
        const ftrPrimaryObject* po,
        const gdyCompositeHitSet* hits);

    ~mgcElemTypeController();

    // Member functions

        // Check validity of selection.

    bool RgnsHaveSamePartTypes() const;

    bool RgnsHaveSameDimension() const;

    bool HasDRSSolidNYI() const { return _has_drs_solid_nyi; }

    bool HasAnalyticRigidSurf() const { return _has_analytic_rigid_surf; }

    bool OrphanOrderConflict() const;

    bool ElemLibCorrect() const { return _elem_lib_correct; }

    // General query
    mgnCIdealization GetRgnsIdzn() const;

    bool Has1DTopologies() const;

    bool Has2DTopologies() const;

    bool Has3DTopologies() const;

    bool RgnsAreDiscRigid() const;

    bool RgnsAreEulerian() const;

    bool OrphanMeshSelection() const { return _num_gc_entities == 0; }

    bool HasUnsupportedOrphanElems() const;

    bool HasNoSupportedElems() const;

    const cowListString& GetUnsupportedElems() const { return _unsupported_elems; }

    caxElemLibrary GetElemLibrary() const { return _elem_library; }

    mgnCAnalysisFamily GetFamilySetting() const { return _family_setting; }

    caxGeomOrder GetOrderSetting() const { return _order_setting; }

    void GetElemSettings(cowListString&) const;

    bool LineElemConflict()  const;
    bool QuadElemConflict()  const;
    bool TriElemConflict()   const;
    bool HexElemConflict()   const;
    bool WedgeElemConflict() const;
    bool TetElemConflict()   const;

    bool LibFamOrderConflict() const;

    caxElemCtrlParams GetLineQuadHexParams() const;
    caxElemCtrlParams GetTriWedgeParams() const;
    caxElemCtrlParams GetTetParams() const;

    bool HasActiveLQHShape() const { return _has_active_lqh_shape; }
    bool HasActiveTWShape() const { return _has_active_tw_shape; }
    bool HasActiveTETShape() const { return _has_active_tet_shape; }

    bool AllRgnsSwept() const { return _all_rgns_swept; }

    bool AllRgnsSweptOnly() const { return _all_rgns_swept_only; }

    bool AllRgnsRevolvedNoDegen() const { return _all_rgns_revolvedNoDegen; }

    bool SkinRgnIsSourceOrTarget() const { return _skin_rgn_is_source_target; }

    bool KnownElemType(const QString&) const;

    // get the orders of the neighbors to the selected regions/elements
    void NgbrOrders(bool& first_order, bool& second_order);


    ///////////////////////////////////////////////
    // 
    // FUNCTIONS CALLED FROM DassyIntObj
    //
    ///////////////////////////////////////////////


    void SortElemTypes(caxElemCtrlParams[], int) const;

    bool RecoverDefaultArgs(caxElemCtrlParams[]) const;

    bool AssigningUnsupportedTypes(caxElemCtrlParams elem_ctrl_params[],
        bool& assignment_is_illegal) const;

    bool ElemAssignmentIsValid(caxElemCtrlParams[], QString&) const;


    void SetElemTypes(caxElemCtrlParams[], int, ftrFeatureList*);

    void AppendDeletedNodeHits(gdyCompositeHitSet& node_hit_set,
        const cowListInt& node_ids_to_delete,
        uint pid) const;

private:

    const ftrPrimaryObject* _the_po;

    QString _the_model_name;

    bool _rgns_have_same_part_types;

    bool _rgns_have_same_dimension;

    bool _has_drs_solid_nyi;

    bool _has_analytic_rigid_surf;

    bool _has_eulerian_solid;

    bool _elem_lib_correct;

    cowListString _supported_elems;
    cowListString _unsupported_elems;

    // Stuff related to geometry hits
    gmlListInstanceGC _gc_entity_list;
    cowListInt _layerId;         // Reinforcement ID for each GC
    int _num_gc_entities;
    int _num_coeds;
    int _num_faces;
    int _num_cells;

    int _has_1d_topo;
    int _has_2d_topo;
    int _has_3d_topo;

    // This list holds the mesh status of each
    // of the GC's on the _gc_list.
    // E.g. the gc with index `i' is meshed if
    // _gc_mesh_status_list.Get(i) == 1 (TRUE)
    // else _gc_mesh_status_list.Get(i) == 0 (FALSE)
    cowListInt _gc_mesh_status_list;


    // Stuff related to orphan mesh hits.
    cowListInt _orphan_pid_array;
    bmeElementClassList _orphan_elem_classes;
    /*todo
    gmeElTypeAssignerList _el_assigner_list;
    */

    caxElemLibrary _elem_library;

    mgnCAnalysisFamily _family_setting;

    caxGeomOrder _order_setting;

    // TRUE if any of the following shapes
    // are active within the selected GCs
    bool _has_active_lqh_shape;
    bool _has_active_tw_shape;
    bool _has_active_tet_shape;

    bool _same_line_elements;
    bool _same_quad_elements;
    bool _same_tri_elements;
    bool _same_hex_elements;
    bool _same_wedge_elements;
    bool _same_tet_elements;

    bool _all_rgns_swept, _all_rgns_swept_only;
    bool _all_rgns_revolvedNoDegen;

    bool _skin_rgn_is_source_target;

    QString _line_elem;
    QString _quad_elem;
    QString _tri_elem;
    QString _hex_elem;
    QString _wedge_elem;
    QString _tet_elem;
    const QString _not_applicable;

    void CtorInit();

    void SetGCHits(const gdyCompositeHitSet* compHitSet);
    void AddGCHits(const gdyCompositeHit*, const ftrEvaluatedRep*);
    void SetElementHits(const gdyCompositeHitSet* compHitSet);


    // Consistency checking - Geometry selected

    bool GCsAreAnalyticRigid() const;

    void CheckGCsPartTypes();

    void CheckGCsSameDim();

    void CheckGCsElemConsistency();  // Order, Library, Type

    void CheckGCsSameFamilies();

    void DetermineGCsActiveShapes();

    void SetGCMeshStatus();

    void CheckSweptRgns(); //swept and bottom-up

    void CheckSweptOnlyRgns(); //swept only

    void CheckRevolvedNonDegenRgns();

    bool ClassIsGasket(const bmeElementClass*) const;
    bool ClassIsCylindrical(const bmeElementClass*) const;

    const bmeElementClass* GetGCsElementClass(const gmlInstanceGC& this_igc,
        uint layerId) const;

    // Consistency checking - Orphan Mesh selected
    void BuildElemClassAndInstInfo(const gdyCompositeHitSet&);

    /*todo
    int GetElTypeAssignerIndex(int pid, gmeMesh*);
    */
    void CreateOrphanElemAssigners(const gdyCompositeHitSet&);

    void CheckOrphanPartTypes();

    void CheckOrphanTopo();      // Checks dimension and order

    void CheckOrphanElemConsistency(); // Library, Type

    void CheckOrphanSameFamilies();

    void CheckElemLibCorrectness();

    bool ElemIsValid(QString, mgnCSpaceParam, mgnCShapeParam,
        mgnCElemLibrary, mgnCIdealization,
        bool, bool, QString&) const;

    bool RecoverOrderAndLibrary(caxElemCtrlParams[]) const;

    bool ElemIsUnknownType(const QString&) const;

    void ConvertNativeMesh(caxElemCtrlParams elem_ctrl_params[],
        int num_elem_params,
        ftrFeatureList* fl) const;
    void ConvertOrphanMesh(caxElemCtrlParams elem_ctrl_params[],
        int num_elem_params,
        ftrFeatureList* fl);

    void CreateFeatures(ftrFeatureList* flist, caxElemControls& ctrls);
    void ConvertMeshTopology(mgtMeshPart& part,
        gmlScopedGCBitVect& meshedGCs,
        caxGeomOrder reqOrder,
        bool reqGasket, bool reqCylindrical, bool reqQuadIntrpInRadial) const;
    void GetGCsForMeshConversion(const mgtMeshPart& part,
        gmlScopedGCBitVect& meshedGCs) const;

    //
    // Methods for checking mesh order assignment in neighborhood
    //
    void NgbrOrdersOrphan(bool& first_order, bool& second_order);
    void NgbrOrdersNative(bool& first_order, bool& second_order);
    bool NgbrOrdersNative(uint instId, bool& firstOrder, bool& secondOrder);
    bool CoedgeNgbrOrders(const gmlCoedgeGI* coedge,
        gmlScopedGCBitVect& toCheckVect,
        bool& firstOrder, bool& secondOrder);
    bool FaceNgbrOrders(const gmlFaceGI* face,
        gmlScopedGCBitVect& toCheckVect,
        bool& firstOrder, bool& secondOrder);
    bool GetGCOrders(const gmlGeometricComponent* gc,
        gmlScopedGCBitVect& toCheckVect,
        bool& firstOrder, bool& secondOrder);
    ////

    bool CoedgeBoundsSweepRgn(const gmlCoedgeGI*, bool&) const;
    bool FaceBoundsSweepRgn(const gmlFaceGI*, bool&) const;

    /*todo
    void ResetMidPtPosAtCracks(ftrPrimaryObject* po,
                   const QString& model_name,
                   mshMesh* mesh,
                   const uint inst_id) const;
                   */


    bool operator==(const mgcElemTypeController&) const;
    bool operator!=(const mgcElemTypeController&) const;
    mgcElemTypeController& operator=(const mgcElemTypeController);
};


//
// global utility methods
//

extern void mgcSanityCheckElemTypeAssignments(const mgtMeshPart& part);

#endif  // #ifdef mgcElemTypeController_h
