/* -*- mode: c++ -*- */
#ifndef occUtil_h
#define occUtil_h

//
// Includes
//


// Begin local includes

#include <caxConstants.h>
#include <caxEnum.h>
#include <caxStruct.h>

// End local includes

class occBodyWrapper;

class occUtil
{
    friend class occGeometricModel;
    friend class occFace;

private:

    static double in_plane_toler_;

    static double shortest_model_length_;

    static double shortest_parameter_length_;

    static bool split_cells_;


public:

    static void SetGSLTol();

    // usage: occUtil::InPlaneToler()
    static double InPlaneToler() {
        return occUtil::in_plane_toler_;
    }

    // usage: occUtil::ShortestModelLength()
    static double ShortestModelLength() {
        return occUtil::shortest_model_length_;
    }

    // usage: occUtil::ShortestParameterLength()
    static double ShortestParameterLength() {
        return occUtil::shortest_parameter_length_;
    }

    /*
    static outcome occinvalidate_body_cells(BODY* body);
    */

    // These need to be public also.
    // They must be out-of-line to avoid exporting the datum on NT
    static void SetSplitCell();
    static void ClearSplitCell();
    static bool SplitCell();

    /// delete all bodies in the list and then clear the list
    static void ClearList(caxENTITY_LIST& in);
    /*
    // wrapper for occUtil::FaceFaceIntersection
    static outcome FaceFaceIntersection(
        FACE*,
        FACE*,
        BODY*&
    );
    */
    // wrapper for api_boolean
    static bool Boolean(
        occBodyWrapper*, // tool
        occBodyWrapper*, // blank
        caxBoolOp, // cax_ADDITION, cax_DIFFERENCE
        bool regular,
        bool remove_seams = true,
        bool clean_boundaries = true
    );

    /*

    // wrapper for calling api_boolean and then fuzzy boolean as fallback
    static outcome BooleanWithFuzzyFallback(BODY* tool, BODY* blank, BOOL_TYPE op,
        NDBOOL_KEEP ndbool_keep = NDBOOL_KEEP_NEITHER,
        BODY*& result_body = *(BODY**)NULL_REF,
        AcisOptions* ao = NULL);

    // wrapper for calling api_sweep_with_options with annotations
    static outcome SweepWithOptions(ENTITY* profile, ENTITY* path, sweep_options* opts,
        BODY*& new_body, int bodyIter = 0, AcisOptions* ao = NULL);

    static void TagSweepEntitiesWithAnnotations(BODY* new_body, int bodyIter, int numPaths);
    static void TagSweepEntitiesWithoutAnnotations(BODY* new_body, int numPaths);

    static void GetArea(void* ent, double& area, double accuracy = 1.e-6);
    //from aci-solid.h
    static bool EvalEdgeOnSurface(const EDGE* edge, const surface& surf);

    // remove the wire edges from the body...
    // will clean-up list of wire_edges
    static bool RemoveWireEdges(const BODY* body,
        ENTITY_LIST& wire_edges);

    // remove the wire edges from the body...
    static bool RemoveWireEdgesReturnBody(occBodyWrapper* body,
        BODY*& wire_body);

    static bool RemoveWiresReturnBody(const BODY* body,
        ENTITY_LIST& wire_edges,
        BODY*& wire_body, bool uniteEdges);

    ////////////////////////////////////////////////////////
    //
    // Functions for supporting virtual topology

    static bool IsSoftVirtTopo_CONST(const ENTITY*);

    static bool IsSoftVirtTopo_CONST(const ENTITY*, int&);

    static bool HasVirtTopoAttrib_CONST(const ENTITY*, int&);

    static void DisableVirtualTopoAttrib(const ENTITY*);

    static void DisableVirtualTopoAttribs(cax_ENTITY_LIST*);

    static void DeleteVirtualTopoAttrib(const ENTITY*);

    static void RecoverSoftVirtComps(void* body, int feat_id, occVarrayPtr& comps);

    static bool IsChildVirtTopo_CONST(const ENTITY*);

    static bool IsChildVirtTopo_CONST(const ENTITY*, int&);

    static void DeleteVirtualTopoAttribs(cax_ENTITY_LIST*);

    static void StripVtpSoftFlagsFromCoincidentEdges(BODY*);

    static void VirtualTopoFtrListOwner_CONST(const ENTITY* acis_ent,
        bool& on_parent,
        bool& on_child);

    static void VirtualTopoFtrListOwner_CONST(const ENTITY* acis_ent,
        bool test_bndr,
        bool& on_parent,
        bool& on_child);


    /////////////////////////////////////////////////////////



    static void* MakeSheetFromWire(void*,     // ACIS coedge on wire
        void*,     // ACIS face on which wire lies .. may be null
        cax_Transform*);    // wire matrix

    static BODY* PlanarWireSheetBody(occBodyWrapper* booledWireBodies);


    static bool DistanceUpToFace(void* profile, // ACIS face
        const cax_Vector& caxN, // normal to plane
        const cax_Point& caxP,  // point on plane
        const cax_Vector& sweep_vector, // direction+length
        void* bound_face,     // to ACIS face
        const cax_Transform& transform,
        double tol,
        double& dist);

    static int CountFacesInShell(void* face_vp);
    static void DebugEntity(void* ent);
    static void PushEntityFeatureIds(ENTITY* ent, int id);

    static bool
        ProjectLoopOnLeastSquarePlane(ENTITY_LIST& coedges,
            double required_tol,
            ENTITY_LIST& new_edges,
            double& achieved_tol);


    static bool
        ProjectLoopOnSurface(ENTITY_LIST& coedges, surface* surf,
            ENTITY_LIST& new_edges);



    static bool LeastSquarePlane(const occVarrayPtr& pnts,
        cax_Point& center,
        cax_Vector& norm,
        double required_tol,
        double& achieved_tol,
        double& spread);

    static bool DeviationFromPlane(const occVarrayPtr& pnts,
        cax_Point& root,
        cax_Vector& nrm,
        double required_tol,
        double& achieved_tol,
        double& spread);


    // only for use within aci itself, breaks encapsulation
    static void* GetOwningBody(void*);   // input is a component of body


    static void GetWireEntities(const ENTITY* owner, ENTITY_LIST& coedges,
        ENTITY_LIST& verts);

    /// Function for compressing free lists, use with care! will free 
    ///unallocated blocks in ACIS free lists
    static void CompressFreeLists();

    /// Establishes if a given point is inside a body
    static cax_Containment EvalPointIn(BODY* body,  ///< ACIS body
        const SPAposition& pt ///< given point
    );


public:


    static bool EvaluateEdgePlaneDist(EDGE* edge,
        const cax_Vector& caxN,
        const cax_Point& caxP,
        const cax_Vector& direction,
        double tol,
        double& dist);

    static void*
        MakeSheetFromWire_PRIV(
            void* wire_coedge_vp,
            void* face_vp,
            cax_Transform* wire_matrix_vp);


    static void CleanDeltaState();
    static void CleanAllDeltaStates();

    static bool GoToState(const QString& name,
        int* steps = 0);
    
    static bool GoToPreviousState(
        const QString& name,
        int* steps = 0);

    static bool NoteNameAndAddState(const QString& name);

    static bool MarkStart();

    static bool RollbackToMarkStart();
    */
};




#endif  // #ifdef occUtil_h