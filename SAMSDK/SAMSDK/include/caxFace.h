/* -*- mode: c++ -*- */
#ifndef caxFace_h
#define caxFace_h


// Begin local includes
#include <caxDisplayMesh.h>
#include <caxStruct.h>
#include <caxEnum.h>
#include <omuVarrayInt.h>
// End local includes



extern "C"
{

    /// Returns number of loops in the face
    int caxFace_CountLoops(caxFACE* pFace, ///< CAX Face
        int* pCount  ///< number of loops
    );

    /// Computes triangular facets for the face, for meshing purpose.
    int caxFace_ComputeFacets(caxENTITY_LIST* pCaxChildFaceList,
        caxDisplayMesh** pCaxMesh,
        int iter_id,
        double max_edge_len);

    /// Computes triangular facets for the face, for distances, etc.
    int caxFace_GenerateFacets(caxENTITY_LIST* pCaxChildFaceList, caxDisplayMesh** pCaxMesh,
        double normal_tol, double surface_tol);


    /// calculates distance upto given face
    int caxFace_DistanceUpToFace(caxENTITY* pProfile,		///< CAX ENITITY
        const	caxPoint* pPlanePt,	///< plane point		
        const	caxVector* pPlaneVec,	///< plane vector
        const	caxVector* pSweepVec,	///< direction+length
        caxENTITY* pBoundFace,		///< CAX ENITITY
        const caxTransform* pTransform,	///< CAX Transform
        double			tolerance,		///< tolerance
        double* distance		///< output distance
    );

    /// Computes points on isolines of a face
    int caxFace_EvalIsolines(caxFACE* pFace, ///< CAX Face
        int numRequestedIsolines, ///< in each direction
        caxIntArray* numPointsPerEdge, ///< number of points per edge
        caxPointArray* pPoints ///<points coordinates
    );


    /// Computes normal at the given parametric coordinates
    int caxFace_EvalNormalAtParam(caxFACE* pFace,		///< CAX face
        caxVector* pNormal, ///< returned normal
        double u,   ///< given u parameter
        double v   ///< given vparameter
    );

    /// Computes normal at the given point
    int caxFace_EvalNormalAtPoint(caxFACE* pFace,  ///< CAX face
        caxVector* pNormal, ///< returned normal
        const caxPoint* pIn_point ///< given point
    );

    /// Evaluates u range and v range of the surface of face lying inside the bounding box
    int caxFace_EvalParamRange(caxFACE* pFace, ///< CAX face
        const caxBBox* pBbox, ///< input Bounding Box
        double* min_u,   ///< returned value for min_u
        double* max_u,   ///< returned value for max_u
        double* min_v,   ///< returned value for min_v
        double* max_v  ///< returned value for max_v
    );

    /// Given a point finds the corresponding u and v parameters							
    int caxFace_EvalParams(caxFACE* pFace, ///< CAX face
        double* u,	///< returned u parameter
        double* v,  ///< returned v parameter
        caxPoint* pInput_point  ///< given Input point
    );


    /// Evaluate if the given point lies in/ on or off the face
    int caxFace_EvalPoint(caxFACE* pFace,  ///< CAX face
        caxPoint* pInput_point, ///< given point
        caxContainment* pResult ///< enum returned 
    );

    /// Evalute if the given point lies in/ on or off the face
    //Guess values of U and V are provided to make search faster
    int caxFace_ContainsUVPoint(caxFACE* pFace,
        caxPoint* pInput_point,
        caxContainment* pResult, double u, double v);

    /// Evaluates the point on surface given the parametric position
    int caxFace_EvalPosition(caxFACE* pFace,  ///< CAX face
        caxPoint* pOutPoint, ///< returned point
        double u,	///< given u,
        double v	///< given v,
    );
    /// Evaluates the principal curvatures 
    int caxFace_EvalPrincipalCurvature(caxFACE* pFace,
        double* max_val,
        double* min_val,
        double u,	///< given u,
        double v	///< given v,
    );


    /// Evaluates the principal curvatures and their vectors 
    int caxFace_EvalPrincipalCurvatureVectors(caxFACE* pFace,
        double* rad1,
        double* rad2,
        double u,	///< given u,
        double v,	///< given v,
        caxVector* curv1,
        caxVector* curv2
    );

    /// Evaluates the Facets of given body
    int caxFace_FacetingIsValid(const caxENTITY* pEnt,
        caxFaceQuality* quality,
        int* attempted,
        caxDisplayMesh** pOutMesh
    );

    /// Evaluates bounding box of the face
    int caxFace_GetBBox(const caxENTITY* pFace, ///< CAX face
        caxBBox* pBbox  ///< Returned BBox
    );


    /// Evaluates bounding box of the face
    int caxFace_GetBBoxPoints(caxFACE* pFace, ///< CAX face
        caxPoint* pLow,  ///< Returned Point
        caxPoint* pHigh  ///< Returned Point
    );



    ///Compute a face centroid for non planar faces, just average the outer loop vertices
    int caxFace_GetCentroid(caxFACE* pFace,	///< CAX face
        caxPoint* pCentroid, ///< centroid coords
        caxVector* pNormal, ///< normal at centroid
        double relative_accuracy, ///< requested relative accuracy
        caxDisplayMesh* _display_mesh = 0
    );


    /// Returns all the coedges associated with the face 						
    int caxFace_GetCoedges(const caxFACE* pFace,   ///< Input CAX face
        caxENTITY_LIST* pCoedges ///< List of coedges returned
    );


    /// Returns unique coedges associated with the face 
    int caxFace_GetCoedgesUnique(const caxFACE* pFace,	///< Input CAX face
        caxENTITY_LIST* pCoedges ///< List of coedges returned
    );


    /// Returns a coedge on the ith Loop of the face
    int caxFace_GetLoop(caxFACE* pFace,  ///< CAX face
        int loopIndex,	///< Loop Index
        caxBackPointer* pBackpointer ///< returned GC
    );

    /// returns index of external loop
    int caxFace_GetOutsideLoopIndex(caxFACE* pFace, ///< CAX face
        int* count ///< returned index
    );


    ///Checks whether the edge shared by the given coedge bounds the given
    /// face. Returns the coedge sharing the edge that bounds the given face
    /// Returns the coedgeA on this face that is a partner of the coedgeB on another face 
    int caxFace_GetPartnerCoedge(caxFACE* pFace,  ///< Input CAX face
        caxCOEDGE* pCoedge,///<coedge on face
        caxBackPointer* pBackpointer ///< coedge on other face
    );


    /// Finds the point on the surface nearest to the given point and
    /// optionally, the normal to and the principle curvatures of the surface at that point
    int caxFace_GetPointPerpendicular(caxFACE* pFace, ///< CAX face
        caxPoint* pApprox_point, ///< approx point
        caxPoint* pExact_point	//< point on surface
    );


    /// returns whether normal to face and normal to surface are in same direction
    int caxFace_GetSense(caxFACE* pFace, ///< CAX face
        int* pSense  ///< returned sense 
    );


    ///Returns the parameter range of the underlying surface
    int caxFace_GetSurfaceRange(caxFACE* pFace, ///< CAX face
        double* minu, ///< returned value for min_u 
        double* maxu, ///< returned value for max_u
        double* minv, ///< returned value for min_v
        double* maxv  ///< returned value for max_v
    );


    ///Return surface type
    int caxFace_GetSurfaceType(caxFACE* pFace,  ///< CAX face 
        caxSurfaceType* pSurftype /// enum surface type
    );


    /// Add vertices asociated with the face
    int caxFace_GetVertices(const caxFACE* pFace,  ///< CAX face
        caxENTITY_LIST* pVertices ///< List of vertices returned
    );


    /// checks if backcell to the face exists
    int caxFace_HasBackCell(const caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );

    /// checks if both cells associated to the face exists
    int caxFace_HasBothCells(const caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    /// checks whether any cells are associated to the face 
    int caxFace_HasNoCells(const caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    ///Returns TRUE is the underlying surface mapping has a  singularity on its boundary
    ///or interior
    int caxFace_HasSingularity(caxFACE* pFace,
        int* sing_u_low, ///< singular in u at low u range
        int* sing_u_high, ///< singular in u at high u range
        int* sing_v_low, ///< singular in v at low v range
        int* sing_v_high, ///< singular in v at high v range
        int* pCheck		///< boolean value true or false
    );

    // Return TRUE if the give parameter value is singular
    int caxFace_SingularU(caxFACE* pFace,
        double u,
        int* pCheck ///< boolean value true or false
    );
    int caxFace_SingularV(caxFACE* pFace,
        double v,
        int* pCheck ///< boolean value true or false
    );


    /// Return the number and array of coedges that bound the given two faces
    int caxFace_InBetween(caxFACE* pFace1, ///< CAX face input
        caxFACE* pFace2, ///< CAX face input
        caxVoidArray* pCoedges, ///< returned array of coedges 
        int* pStat  ///< if false, couldn\'t find a common coedge
    );



    /// Checks whether surface is closed in v parameter
    int caxFace_IsClosedInV(caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    /// Checks whether surface is closed in u parameter
    int caxFace_IsClosedInU(caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    /// Checks whether the normal of the face points inwards into the cell.
    int caxFace_IsNormalInwards(caxCELL* pCell, ///< CAX cell
        caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    ///Return the period of a periodic parametric surface, zero if
    /// the surface is not periodic in the u parameter or not parametric.
    int caxFace_IsParamPeriodicU(caxFACE* pFace,///< CAX face
        double* pUperiod, ///<  returned u period
        int* pCheck ///< boolean value true or false
    );


    ///Return the period of a periodic parametric surface, zero if
    /// the surface is not periodic in the v parameter or not parametric.
    int caxFace_IsParamPeriodicV(caxFACE* pFace, ///< CAX face
        double* pVperiod, ///<  returned v period
        int* pCheck ///< boolean value true or false
    );


    ///Checks if face is a shell face
    ///i.e. face is double sided and containment is both outside
    int caxFace_IsShell(caxFACE* pFace,
        int* pCheck ///< boolean value true or false
    );



    /// Returns TRUE if face is double sided and containment is both_inside
    int caxFace_IsSolidInside(const caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    /// Returns TRUE if face is not double sided
    int caxFace_IsSolidOutside(const caxFACE* pFace, ///< CAX face
        int* pCheck ///< boolean value true or false
    );


    /// Returns a vertex if the given loop is a single vertex loop
    int caxFace_LoopVertex(caxFACE* pFace,
        int loopIndex, ///<Loop index
        caxBackPointer* pBackpointer  ///< returned gml vertex
    );




    /// Checks if the two faces share the same underlying surface
    int caxFace_SameSurface(void** pFace1, ///< given CAX face
        void** pFace2, ///< given other CAX face
        int* pCheck ///< boolean value true or false
    );



    int caxFace_SelectFaceByFeatAngle(const caxFACE* pFace, ///< given CAX face
        double angle,	///< Input Angle
        int external, ///< bool
        int internal, ///< bool
        caxENTITY_LIST* pSelected,
        const caxENTITY_LIST* pDomain
    );

    int caxFace_AngleGreaterThan(const caxCOEDGE* coedge1,
        const caxCOEDGE* coedge2,
        double angle);

    /// Attaches a Refinement to the given body 
    int caxFace_SetRefinementTol(
        caxBODY* pBody,              // CAX body
        const caxBBox* pBbox,        // Bounding Box
        double tol,                   // Tolerance
        int level                     // Refinement level
    );


    /// New functions for the acm_Face class.
    int caxFace_SelectiveImprint(caxBODY* pBody,///< CAX body
        caxENTITY_LIST* pTool_faces,
        caxBODY* pBodyblank, ///< CAX body
        caxENTITY_LIST* pblank_faces
    );

    /// Splits the given periodic face (along U, V, or both)
    /// to ensure that it is well formed.
    int caxFace_SplitPeriodicFace(
        caxFACE* pFace  ///< CAX face
    );

    /// Splits the given face in the vicinity of the singularity. 
    int caxFace_SplitSingularFace(
        caxFACE* pFace,  ///< CAX face
        caxBBox* pBbox ///< Bounding Box
    );

    /// Finds if coedge is on the outer loop of face
    int caxFace_CoedgeOnExternalLoop_CONST(
        const caxCOEDGE* pThisCedge, ///<CAX Coedge
        int* pOnExtLoop
    );

    /// Checks the given Face has given loop type
    int caxFace_FaceHasLoopOfType_CONST(
        const caxFACE* pThisFace, ///<CAX face
        const caxLoopType* givenTyp,
        int* pAns
    );


    /// Checks the specified seam of the periodic surface lies on or within 
    /// the given face boundary.
    int caxFace_SeamInFace_CONST(
        const caxFACE* pThisFace, ///< CAX face
        int uSeamChk,
        int* ifSeam
    );


    /// Computes the best two pairs of points which may be used to partition
    /// the face into two faces which may then be meshed.
    int caxFace_FindBestSeamSplits_CONST(const caxFACE* pThisFace, const caxBBox* pXbox,
        caxVoidArray* pSpltPairArray1,
        caxVoidArray* pSpltPairArray2,
        int* pNumSpltPairs);

    /// Gets the next face using the given face
    int caxFace_Next_Face(const caxFACE* pFace, ///< input face
        caxFACE* pFace2   ///< next face
    );

    ///  Returns the facets of the given Entity
    int caxFace_GetFacets(caxENTITY* pEnt, ///< CAX Entity
        caxDisplayMesh** pCaxMesh, ///< Faceting data
        int isGmValid,
        caxPoint* facePoint
    );

    /// Records Faceting Attempt on a given Entity
    int caxFace_RecordFacetingAttempt(caxENTITY* pCaxEnt);

    /// Sets the Facets to Good Quality
    int caxFace_SetFacetingValid(caxENTITY* pCaxEnt, void* pM);

    /// Checks the face loop and returns starting coedge of the loop
    int caxFace_CheckLoop(caxFACE* pCaxInFace,
        int* pStat,
        caxCOEDGE* pCaxCedge);

    int caxFace_FlipNormals(caxENTITY_LIST* pfaces); ///< CAX Faces to flip

    int caxFace_AreNormalsAligned(
        caxENTITY_LIST* pfaces, ///< CAX Faces to check
        caxENTITY_LIST* pOutFaces, ///< CAX Faces to flip
        int allow_non_manifold_faces
    );

    /// find the closest point to a face
    int caxFace_ClosestPoint(
        caxFACE* face,
        const caxPoint* given_point,
        caxPoint* closest_point);

    /// find the adjacent faces
    int caxFace_GetAdjacentFaces(caxFACE* face,
        caxENTITY_LIST* adjFaces);

    /// copy the face create  a new body and return the new face
    int caxFace_CopyFace(caxFACE* in_face,
        caxFACE* copy_face);

    ///See if the two faces lie between a certain distance.
    ///uses facetting so approx.
    ///If min_dist specified is zero will return the minimum distance
    ///otherwise will return points as soon as they are below min _dis


    int caxFace_Clearance(caxFACE* face1,
        caxFACE* face2,
        double min_clearance,
        double facet_tolerance,
        caxPoint* face_point1,
        caxPoint* face_point2,
        double* min_dist);


    int caxFace_Clash(caxFACE* face1,
        caxFACE* face2,
        caxClashType* clash_type);

    /// Check if faces overalp
    int caxFace_Overlap(caxENTITY_LIST* faces1,
        caxIntArray* flip1,
        caxVoidArray* display_meshes1,
        caxTransform* source_transform,
        caxENTITY_LIST* faces2,
        caxIntArray* flip2,
        caxVoidArray* display_meshes2,
        caxTransform* target_transform,
        int* overlap);

    int caxFace_DistanceFromPoint(caxFACE* face1,
        const caxPoint* point1,
        double* min_dist);

    int caxFace_GetSavedPointOnSurface(caxPoint* point, caxFACE* face);

    // given a point and a direction and target faces, this method returns
    // the faces that are hit
    int caxFace_RayFiring(const caxPoint* ipSrcPt, //source point
        caxENTITY_LIST* ipFaces, // list of faces to hit
        omuVarrayInt& iInstanceIds, //instance ids of the faces
        caxTransform** ipFacesTransf, //transformations of the instances (one per face)
        const caxVector* ipRayDir, //the direction in which to fire the ray
        caxENTITY_LIST* opTargetFaces, //faces hit                            
        caxPointArray* opTargetPoints, //points at which the faces were hit
        omuVarrayInt& oInstanceIds); //instance ids of the faces hit

} // end extern C

#endif //  #ifdef caxFace_h
