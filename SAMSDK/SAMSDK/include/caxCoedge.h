/* -*- mode: c++ -*- */
#ifndef caxCoedge_h
#define caxCoedge_h

// Begin local includes
#include <caxDisplayMesh.h>
#include <caxStruct.h>
#include <caxEnum.h>

// End local includes

extern "C" 
{

    /// count coedges
    int caxCoedge_CountLoopCoedges(caxCOEDGE* pCoedge, ///cax coedge
        int* pNum ///<number returned
    );

    /**
    * Return the parameter value of the point on the coedge at the given algebraic arc length
    *from the given parameter. The arc lenth sign may be
    *negative for the reverse direction of the coedge
    */
    int caxCoedge_EvalArcLengthParam(caxCOEDGE* pCoedge, ///< cax coedge
        double inpParam, ///< Given parameter
        double arclen, ///Arc length
        double* pOutParam /// Evaluated parameter
    );

    /// Evaluate the bounded length of the coedge
    int caxCoedge_EvalBoundedLength(caxCOEDGE* pCoedge,///< cax coedge
        double startParam,///<Start parameter
        double endParam,///< End parameter
        double* pEvaluatedLen ///< Evaluated length
    );

    /// Evaluate curvature
    int caxCoedge_EvalCurvature(caxCOEDGE* pCoedge,///< cax coedge
        caxVector* pCurvature, ///Evaluated curvature
        double input_param///< Curvature at param
    );

    /// Evaluate point at given parameter
    int caxCoedge_EvalPoint(caxCOEDGE* pCoedge, ///<caxCoedge
        double parVal,///<input parameter
        caxPoint* pEvaledPnt,///<Returned point
        double* retParam ///<returned parameter
    );

    /// calculate a point along the coedge at the specified distance and offset
    int caxCoedge_EvalPointAtDistance(caxCOEDGE* pCoedge,///< cax coedge
        caxPoint* pOutPnt, ///< returned point
        double alongDistance, ///< distance from start vertex
        double normalOffset,  ///< offset along the normal
        int isPercent ///< whether alongDistance represents a percentage

    );

    /// Gets a point on the PCURVE at a given PCURVE parameter value
    int caxCoedge_EvalPcurvePositionUV(caxCOEDGE* pCoedge, ///< cax coedge
        caxPoint* pLocPoint, ///< returned point location
        double param ///< Parameter to evaluate location
    );

    /// Gets a point at the  parameter value
    int caxCoedge_EvalPosition(caxCOEDGE* pCoedge, ///< cax coedge
        caxPoint* pLocPoint, ///< returned point location
        double param ///< Parameter to evaluate location
    );
    /// Evaluate tangent at given parameter value
    int caxCoedge_EvalTangent(caxCOEDGE* pCoedge, ///< cax coedge 
        caxVector* pTangent, ///< Tangent vector evaluated
        double param ///< Parameter at which tangent is found
    );

    /// Gets next/previous coedge on same loop
    int caxCoedge_GetAdjacent(caxCOEDGE* pThisCoedge, ///< current cax coedge
        int flag, ///flag to ask the next(1) or previous(0) adjacent coedge
        caxCOEDGE* pAdjacent ///< Adjecent coedge returned 
    );


    /// Approximate angle between the faces
    int caxCoedge_GetApproxAngleBetweenFaces(caxCOEDGE* pCoedge1,///< First coedge
        caxCOEDGE* pCoedge2,///< Second coedge
        double* pMaxAngle ///< Calculated angle
    );

    /// Return the vertex common to two input coedges
    int caxCoedge_GetCommonVertex(caxCOEDGE* pCoedge1,///< First coedge
        caxCOEDGE* pCoedge2,///< Second coedge
        caxVERTEX* pVertex ///< Common point calculated
    );

    /// Get end point 
    int caxCoedge_GetEndPoint(caxCOEDGE* pCoedge, ///< cax coedge
        caxPoint* pEndPoint ///< Calculated end point
    );

    /// Return pointer to face
    int caxCoedge_GetFace(caxCOEDGE* pCoedge,///< cax coedge
        caxFACE* pEnt ///<returned entity 
    );

    /// Get the partner coedge of the given coedge, that also bounds the given cell
    int caxCoedge_GetNextOnCell(caxCOEDGE* pThisCoedge,///< current cax coedge
        caxCELL* pGivenCell, ///< cax cell
        caxCOEDGE* pNext ///< returned cax coedge
    );


    /// Next coedge around coedges edge
    int caxCoedge_GetNextOnEdge(caxCOEDGE* pThisCoedge,///< current cax coedge
        caxCOEDGE* pNext ///< Adjecent coedge returned 
    );


    /// Get the parametric range
    int caxCoedge_GetParamRange(caxCOEDGE* pCoedge,///< cax coedge
        double* pStartParam,///< Start parameter
        double* pEndParam ///< End parameter
    );

    /// Get the parametric range of pcurve
    int caxCoedge_GetPcurveParamRange(caxCOEDGE* pCoedge,///< cax coedge
        double* pStartParam,///< Start parameter
        double* pEndParam ///< End parameter
    );

    /// Checks if coedge has same direction as underlying edge
    int caxCoedge_GetSense(caxCOEDGE* pCoedge, ///< cax coedge
        int* pSense /// returned sense 
    );

    /// Get start point
    int caxCoedge_GetStartPoint(caxCOEDGE* pCoedge, ///<cax coedge 
        caxPoint* pStartPnt ///< calculated start point
    );



    /// Gets the end vertex
    int caxCoedge_GetEndVertex(caxCOEDGE* pCoedge,///< cax coedge
        caxVERTEX* pEndV ///< End vertex point
    );

    /// Gets the start or end vertex
    int caxCoedge_GetStartVertex(caxCOEDGE* pCoedge,///< cax coedge
        caxVERTEX* pStartV ///< Start vertex point
    );


    /// Returns whether the underlying curve is a PCURVE or not
    int caxCoedge_HasPcurve(caxCOEDGE* pCoedge, ///< cax coedge
        int* pStat ///< value returned 
    );

    /// checks if curve is closed
    int caxCoedge_IsCurveClosed(caxCOEDGE* pCoedge, ///< cax coedge
        int* pStat ///< value returned 
    );

    /// checks if parameter space of the coedge increases from start to end vertex 
    int caxCoedge_IsIncreasing(caxCOEDGE* pCoedge,///< cax coedge
        int* pStat ///< value returned 
    );

    /// Find an Internal Loop
    int caxCoedge_InternalLoopType(caxCOEDGE* pCoedge,///< cax coedge
        int* pStat ///< value returned 
    );

    /// checks if coedge is a seam of a periodic surface
    int caxCoedge_IsSeam(caxCOEDGE* pCoedge, ///< cax coedge
        int* pStat ///< value returned 
    );

    /// checks if coedge 
    int caxCoedge_IsShell(caxCOEDGE* pCoedge,///< cax coedge
        int* pStat ///< value returned 
    );

    /// checks if coedge has only two faces and they both are shells
    int caxCoedge_IsPureShell(caxCOEDGE* pCoedge,///< cax coedge
        int* pStat ///< value returned 
    );

    /// checks the two coedges share same curve or have same curve geometry
    int caxCoedge_SameCurve(caxCOEDGE* pCoedge1,///< First coedge
        caxCOEDGE* pCoedge2, ///< Second coedge
        int* pStat ///< value returned 
    );

    /// checks the two coedges share same edge
    int caxCoedge_SameEdge(caxCOEDGE* pCoedge1,///< First coedge
        caxCOEDGE* pCoedge2, ///< Second coedge
        int* pStat ///< value returned 
    );

    /// checks the two coedges share same loop
    int caxCoedge_SameLoop(caxCOEDGE* pCoedge1,///< First coedge
        caxCOEDGE* pCoedge2, ///< Second coedge
        int* pStat ///< value returned 
    );

    /// Get edge of given coedge
    int caxCoedge_GetEdge(const caxCOEDGE* pCoedge, //Coedge
        caxEDGE* pEdge //edge
    );

    /// Gets start and end vertices of a given coedge
    int caxCoedge_Get_Vertices(caxCOEDGE* pCoedge, ///< Coedge
        caxVERTEX* pVert1, ///< start vertex
        caxVERTEX* pVert2 ///< end vertex
    );

    /// Gets the partner coedge of the given coedge 
    int caxCoedge_GetPartner(const caxCOEDGE* pCoedge, ///< Input coedge
        caxCOEDGE* pced  ///< Partner coedge
    );

    /// Calculate the intersection points with circle
    int caxCoedge_EvalCircleIntersect_CONST(const caxCOEDGE* pCoedge,///< cax COEDGE
        const caxVector* pNormVec,///< plane normal
        const caxPoint* pCircCent,///< circle center
        const caxVector* pMajAxis,///< major axis
        caxVoidArray* pCaxPntList///< List of points
    );

    /// Calculate the intersection points with sphere
    int caxCoedge_EvalSphereIntersect_CONST(const caxCOEDGE* pCoedge,///< cax COEDGE
        const caxPoint* pSphCent,///< sphere center
        double sphRad,///< radius of sphere
        caxVoidArray* pCaxPntList///< List of points
    );


    /// Evaluate parameter at the given point
    int caxCoedge_EvalParam(caxCOEDGE* pCoedge, ///< Coedge
        caxPoint* pPoint,///< Point
        double* pParam);///<return param


/// Facet the given coedge
    int caxCoedge_GetFacets(caxCOEDGE* pCaxCedge, ///< Coedge
        double tol, ///< tolerance 
        caxPointArray* pArray /// facet points
    );

    /// Gets the faceted representation of the coedge
    int caxCoedge_GetWireFacets(caxCOEDGE* pCaxCoedge, /// Coedge   
        caxDisplayMesh** pCaxMesh, /// output cax displaymesh 
        double facet_display_factor_tol ///facet display factor
    );

    /// Gets the faceted representation of the coedge
    int caxCoedge_GetFacetsAndParams(caxCOEDGE* pCaxCedge, ///< Coedge
        double stParam, ///< start param
        double endParam,///< end param
        double tol,///< tolerance
        caxPointArray* pPoints, ///< points along coedge
        caxDoubleArray* pFltArr ///< parameters of points along coedge
    );


    /// Returns true if at least both adjacent faces are solid face
    int caxCoedge_IsPureSolid(
        caxCOEDGE* pEdge, ///<cax coedge
        int allowNonManifold, ///< if false, only a 2-manifold edge can be pure solid
        int* pStat ///< return value
    );


    ///Returns rootpt for circular edges
    int caxCoedge_RotationalData(const caxCOEDGE* pCedge,
        caxPoint* rootPt,
        int* is_rotational);


    ///Returns an array of points
    int caxCoedge_GetPoints(caxCOEDGE* ipCoedge,
        int iNumPoints, double iSpacing,
        double iOffset, bool iFromStartPt,
        int& oActualNumPts, double& oDistFromVtx,
        caxPointArray* opPoints);


} // extern C

#endif //caxCoedge_h...
