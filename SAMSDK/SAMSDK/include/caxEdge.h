/* -*- mode: c++ -*- */
#ifndef caxEdge_h
#define caxEdge_h

// Begin local includes
#include <caxStruct.h>
#include <caxEnum.h>

// End local includes

extern "C" {

    /// If the underlying curve is a spline then returns the number of segments
    int caxEdge_CountSegment(caxEDGE* pEdge,///<cax edge
        int* pSegcount ///<total number of segments returned					
    );

    /// Creates a cubic spline passing through given array of points and returns pointer
    int caxEdge_CreateSpline(caxPoint** ptArray, ///< point array
        int count,
        int invert,///< invserion flag
        caxEDGE* pEdge   	///< cax edge 
    );

    int caxEdge_CreateSplineFromControlPoints(int degree, ///< degree of the curve
        int rational, ///< rational or not
        int closed,
        int periodic,
        int num_cntrl_pts,
        caxPoint** cntrl_points,
        double* weights, ///< weights has meaning only if rational
        double cntrl_pt_tol, ///< tol below which cntrl_pts are considered same
        int num_knots,
        double* knots,
        double knot_tol, ///< tol below which knots are considered the same
        int dimension, ///< whether the curve is 2 or 3 dimensional
        caxEDGE* pEdge);

    int caxEdge_ConvertToSpline(caxEDGE* edge);

    int caxEdge_IsSpline(caxEDGE* edge, int* status);

    int caxEdge_CreateEllipse(caxPoint center,
        caxVector major,
        double radiusRatio,
        double startAngle,
        double endAngle,
        caxVector unitNormal,
        caxEDGE* caxEdge);

    /// Evaluate Foot Parameter
    int caxEdge_EvalFootParam(caxEDGE* pEdge,///<cax edge
        const caxPoint* pToProjPnt,  ///< point to be projected
        const caxPoint* pCloseFootPnt,///< optional point close to foot point
        caxPoint* pToPointOnEdge, ///< projected point on edge
        double* pFootParam,  ///< foot param
        int useHelpPnt // Option to use or ignore the supplied close point
    );

    /// Evaluate Normalized Parameter
    int caxEdge_EvalNormalizedParam(
        const caxEDGE* pEdge,  	///< cax edge 
        double param,///<parameter to normalize
        double* pNormParam,///<parameter normalized
        int* pStat ///< return value
    );

    /// Evaluate the parameter value of the given point
    int caxEdge_EvalParam(caxEDGE* pEdge,  	///< cax edge 
        caxPoint* pPoint, ///<cax point
        double* pParam ///Evaluated parameter
    );
    /// Given a point and its guessed pararmeter ,returns the actual point on 
    /// the curve along with the corrected parameter
    int caxEdge_FindParameter(
        const caxEDGE* pEdge, ///< cax edge
        double guessValue, ///< guess parameter value
        const caxPoint* pCaxPnt, ///< cax point
        double* pExactParam ///< returned parameter value
    );

    /// Test whether the given point lies within the given coedge
    int caxEdge_EvalPointIn(caxEDGE* pEdge,  	///< cax edge 
        caxPoint* pPoint, ///<cax point
        caxContainment* pPosition ///<caxContainment is enum  
    );

    /// Creates a fillet arc thru 2 curves
    int caxEdge_FilletCurves(caxEDGE* edge1,
        caxPoint* point1,
        caxEDGE* edge2,
        caxPoint* point2,
        double radius,
        caxEDGE* arc);

    /// Trim/Extend edge1 to meet edge2
    int caxEdge_TrimCurves(caxEDGE* edge1,
        caxPoint* point1,
        caxEDGE* edge2,
        caxPoint* point2,
        int withinBounds);

    ///Trims an edge to lie within the given points
    int caxEdge_TrimEdge(caxEDGE* edge1,
        caxPoint* point1,
        caxPoint* point2,
        caxPoint* helper_point);

    int caxEdge_SplitCurves(caxEDGE* edge,
        caxPoint* point,
        caxEDGE* edge2,
        caxENTITY_LIST& returned);

    /// Intersect 2 curves, returns nmr intersections points
    int caxEdge_IntersectCurves(caxEDGE* edge1,
        caxEDGE* edge2,
        int withinBounds,
        caxPoint*& ptArray);

    /// Evaluates a position on the underlying curve given a curve parameter value
    int caxEdge_EvalPosition(const caxEDGE* pEdge, double param,
        caxPoint* pLocPoint);

    /// Evaluates and returns the actual point  on the curve
    /// and the curve parameter given a normalized parameter value 
    int caxEdge_EvalPoint(const caxEDGE* pEdge,
        double normParam, // normalized parameter
        caxPoint* pCaxPnt, // returned point
        double* pCurveParam); // returned curve parameter

/// Returns the center of the underlying curve( if elliptical)
    int caxEdge_GetArcCenter(caxEDGE* pEdge,  	///< cax edge 
        caxPoint* pPoint ///<cax point
    );

    /// Get the Coedge of a given edge
    int caxEdge_GetCoedge(caxEDGE* pEdge, ///< cax edge 
        caxCOEDGE* pCoedge ///<cax coedge
    );

    /// Get the coedges of a given edge
    int caxEdge_GetCoedges(caxEDGE* pEdge, ///< cax edge 
        caxENTITY_LIST* pCoedges ///<cax coedges
    );

    /// Get the underlying curve type
    int caxEdge_GetCurveType(caxEDGE* pEdge,///<cax edge
        caxCurveType* pCrvTyp ///caxCurveType is enum
    );

    /// Get the parameter range of the underlying curve
    int caxEdge_GetCurveParamRange(
        caxEDGE* pEdge,///<cax edge
        double* pStartParam,///<calculated start parameter
        double* pEndParam///<calculated end parameter
    );

    /// Get the ending parameter of the edge
    int caxEdge_GetEndParam(const caxEDGE* pEdge,      ///< cax edge
        double* pEndParam ///< End param of the edge
    );

    int caxEdge_GetCurveStartAndEndParams(const caxEDGE* pEdge, ///< cax edge
        double* pStartParam, ///< Start param of the edge
        double* pEndParam ///< End param of the edge
    );


    /// Get length
    int caxEdge_GetLength(const caxEDGE* pEdge,///<cax edge
        double* pLength /// Length returned 
    );

    /// Get the major axis of elliptical arc
    int caxEdge_GetMajorAxis(caxEDGE* pEdge, ///<cax edge
        caxVector* pAxis///<cax vector
    );
    /// Get Mid Point
    int caxEdge_GetMidPoint(
        caxEDGE* pEdge,///<cax edge
        caxPoint* pPoint ///<cax point
    );


    ///Get start point
    int caxEdge_GetStartPoint(const caxEDGE* pEdge,
        caxPoint* start_point);

    /// Get end point
    int caxEdge_GetEndPoint(const caxEDGE* pEdge,
        caxPoint* end_point);

    /// Returns Normal to the given coedge
    int caxEdge_GetNormal(
        caxEDGE* pEdge, ///cax edge
        caxVector* pNorm ///normal
    );


    /// Returns the radius ratio of the underlying curve( if elliptical)
    int caxEdge_GetRadiusRatio(caxEDGE* pEdge, ///< cax edge
        double* radRatio ///calculated ratio
    );

    int caxEdge_GetEllipseData(caxEDGE* pEdge,
        double* radRatio,
        caxPoint* center,
        caxVector* majAxis,
        caxVector* normal,
        double* start_angle,
        double* end_angle);

    /// Get the starting parameter of the edge
    int caxEdge_GetStartParam(const caxEDGE* pEdge, ///< cax edge
        double* pStartParam ///< Start param of the edge
    );

    /// Get the tangent at the given parameter
    int caxEdge_GetUnitTangent(const caxEDGE* pEdge,///< cax edge
        double tparam,	///< parameter value on the edge 
        caxVector* pTgt	///< 3D vector of tangent
    );

    /// Get points on a curve
    int caxEdge_GetDiscretizedEdge(const caxEDGE* pEdge,
        caxPointArray* pts,
        int num_required_points);

    int caxEdge_GetEdgeFacets(const caxEDGE* pEdge,
        double tol,
        caxPointArray* pts);


    /// Returns TRUE if the edge sense is reversed
    int caxEdge_IsSenseReversed(const caxEDGE* pEdge,///< cax edge
        int* pStat ///< return value 
    );

    /// Returns TRUE if coedge is a wire( i.e not in a loop)
    int caxEdge_IsWire(
        caxEDGE* pEdge,///<cax edge
        int* pStat ///< return valure
    );

    /// Returns TRUE if the edge of coedge is a free edge (also true for wire)
    int caxEdge_IsFree(
        caxEDGE* pEdge,///<cax edge
        int* pStat ///< return valure
    );

    /// Returns true if at least one adjacent face is a solid face
    int caxEdge_IsSolid(
        caxEDGE* pEdge, ///<cax edge
        int* pStat ///< return value
    );

    /// Check if the edge represents a revolved edge about an exis   
    int caxEdge_IsRevolved(
        caxEDGE* pEdge,///<cax edge
        caxVector* pAxis, ///<cax vector
        caxPoint* pPoint, ///<cax point
        int* pStat ///< return value
    );

    /// Check if the Coedge is closed and the curve is periodic.
    int caxEdge_IsPeriodic(
        const caxEDGE* pEdge,///<cax edge
        int* pStat ///< return value
    );

    /// Check if the Coedge is closed and the curve is periodic.
    int caxEdge_IsCurvePeriodic(
        caxEDGE* pEdge,///<cax edge
        int* pStat ///< return value
    );

    /// Check if the underlying curve is rational.
    int caxEdge_IsRational(const caxEDGE* pEdge,///<cax edge
        int* pStat ///< return value
    );



    /// Split edges at given parameter
    int caxEdge_SplitAtParam(caxENTITY_LIST* pCodgeList,///<List of coedges
        double normalizedParam ///< normalized parameter
    );

    ///Split edge at given point
    int caxEdge_SplitAtPoint(caxEDGE* pEdge, ///< given edge
        caxPoint* pSplitPnt  ///point to split at
    );

    ///
    int caxEdge_SelectEdgeByFeatAngle(const caxEDGE* seed_edge, ///< cax edge
        double min_angle, ///< angle
        caxENTITY_LIST* selected, ///< selected list
        const caxENTITY_LIST* domain ///< domain list
    );

    /// Gets the list of edges from the given list of coedges
    int caxEdge_GetEdgesFromCoedges(const caxENTITY_LIST* pCoedgeList,///< Input Coedge List
        caxENTITY_LIST* pEdgeList ///< Output Edge List
    );

    /// Deletes the given edge
    int caxEdge_Delete(caxEDGE* pSeed_edge);

    /// Make a copy of the edge, output edge is independent
    int caxEdge_Copy(const caxEDGE* pEdgein,
        int invert, ///< false in most cases
        caxEDGE* pEdgeout);

    int caxEdge_PointContained(const caxEDGE& caxEdge,
        const caxPoint& nearPoint,
        caxPoint& pointOn);


    int caxEdge_Transform(caxEDGE& edge,
        const caxTransform& xform);

    int caxEdge_EdgeEdgeDistance(const caxEDGE* edge1,
        const caxEDGE* edge2,
        caxPoint* pnt1, ///< closest point oon edge1
        caxPoint* pnt2, ///< closest point on edge2
        double* dist);


    /// Projects an edge to a given plane
    int caxEdge_ProjectToPlane(const caxEDGE& pEdge,
        const caxPoint& pnt,
        const caxVector& direction,
        const caxTransform& acisToWorldXform,
        const caxTransform& worldToSketchXform,
        caxEDGE& projectedEdge);

    /// Outputs the tolerance value of the given tolerant edge
    int caxEntity_Tedge_Tolerance(caxENTITY* pEntity, double* pTol);

    /// Checks if the given entity is a tolerant edge 
    int caxEntity_Is_Tedge(caxENTITY* pEntity ///< CAX entity
    );

    /// Separates and sorts a possibly branched list of edges into a group of non-branched wire bodies.
    int caxEdge_SortAndMakeWires(
        caxENTITY_LIST* edge_list,
        int* num_wires,
        caxENTITY_LIST*
        wire_bodies,
        bool copy_edges,
        bool check_self_xion
    );

    ///If the given edge has an intcurve gets the control points of that curve
    int caxEdge_GetControlPoints(const caxEDGE* edge,
        caxPointArray* cntrl_points,
        caxDoubleArray* weights,
        int* num_points);

    ///If the given edge has an intcurve gets the knots
    int caxEdge_GetKnots(const caxEDGE* edge, caxDoubleArray* caxknots, int* num_kots);

    /// Get the degree of the spline curve
    int caxEdge_GetDegree(const caxEDGE* edge, int* degree);

    int caxEdge_SetControlPoints(caxEDGE* edge,
        const caxPointArray* new_cntrl_points);

    /// If the given edge has an intcurve trim that intcurve to the edge param range
    int caxEdge_SubsetSplineCurveToEdgeParamRange(const caxEDGE* in_edge, caxEDGE* new_edge);

    /// If the given edges have intcurves, trim those intcurves to the respective edge param range
    int caxEdge_SubsetSplineCurves(const caxENTITY_LIST& in_edges, caxEDGE* new_edge,
        bool isVtp);


    int caxEdge_MarkIntegerAttribute(caxEDGE* edge, const char* attrib_name, int value);

    int caxEdge_GetIntegerAttributeValue(caxEDGE* edge, const char* attrib_name, int* value);

    int caxEdge_SetSketchEntityID(caxEDGE* edge, int sketchEntID, int vertex1ID, int vertex2ID);

    int caxEdge_FindCurveSelfIntersections(caxEDGE* iEdge,
        caxPoint*& oPtArray);

} // extern C

#endif //caxEdge_h