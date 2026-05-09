/* -*- mode: c++ -*- */
#ifndef gmlCoedgeGI_h
#define gmlCoedgeGI_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <gmlGeometricComponent.h>
#include <gslPoint.h>
#include <gmlCompType.h>
#include <typTypeTag.h>
#include <cowListFloat.h>
#include <clsUid.h>
#include <gslUtils.h>

class aioostream;
class bmeMesh;
class gmlVertexGI;
class gmlFaceGI;
class gmlCellGI;
class gslVector;
class gslSegment;
class gslBBox;
class gslInterval;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
struct caxDisplayMesh;


//
// Constants
//

//
// Class definition
//

class gmlCoedgeGI : public gmlGeometricComponent
{

    friend class gmlShellGeometry;

public:
    // Constructors, Destructor


          // constructor for a gmlCoedgeGI with an ACIS representation
    gmlCoedgeGI(gmlGeometricModel&,     // owner of this GC
        caxENTITY const         // ACIS representation
    );

    virtual gmlGeometricComponent* Copy(gmlGeometricModel&, // Owner of the new gc
        void* const          // Acis rep of the new GC
    ) const;


    ~gmlCoedgeGI();

    static gmlGeometricComponent* ConstructComp(gmlGeometricModel&, void*);

    // Operators 

    //    gmlCoedgeGI& operator=(const gmlCoedgeGI&);
    bool operator==(const gmlCoedgeGI&) const;
    bool operator!=(const gmlCoedgeGI&) const;

    // Member functions
    // BEGIN CODE GRABBER BLOCK
    virtual bool WeldsSolidShell() const;
    virtual gdyCompHitType GetGdyType() const { return gdy_GeomEdgeHitEnm; }
    virtual uint GetGdyGCId() const;

    virtual const gmlCoedgeGI* PtrNextAroundLoop() const;
    virtual const gmlCoedgeGI* PtrPreviousAroundLoop() const;
    virtual const gmlCoedgeGI* PtrNextAroundEdge() const;
    virtual const gmlCoedgeGI* PtrNextAroundEdge(const gmlCellGI&) const;
    virtual const gmlVertexGI& StartVertex() const;
    virtual const gmlVertexGI& EndVertex() const;


    /// Find a partner coedge that has the opposite start/end vertices
    const gmlCoedgeGI* GetOppositePartner()const;
    const gmlCoedgeGI** GetAdjacentCoedges(int& numEdges) const;
    /// finds if the input point is closer to the start point of the
    /// underlying trimmed curve, false if it is closer to the end point
    /// returns a warning string if the point is very close to mid-point
    QString HasForwardSense(const gslPoint& pnt, bool& forward)const;

    bool IsWire() const;

    bool IsFree() const;

    /// Returns true if all adjacent faces are shell faces(double sided both outside) and there is at least one such face
    bool IsShell() const;
    /// returns true if at least one of the bounding faces is not a shell face , i.e its a solid or an internal face
    bool IsSolid() const;

    /// if allow nonManifold is false :returns true if there ar exactly two bounding faces, the bounding faces are not
    ///shell faces , i.e they  are solid or an inetrnal face
    /// if allow non manifold is true : returns true if all the boudning faces are eithersolid or inetrnal faces
    bool IsPureSolid(bool allowNonManifold = false) const;

    /// returns true if there are exactly two bounding faces and they are shells.
    bool IsPureShell() const;

    const gmlFaceGI& GetFace() const;
    const gmlFaceGI* GetFacePtr() const;

    virtual bool SingleCoedge() const;

    virtual bool ExternalLoop() const;
    // External loop is only well defined for faces with planar
    // surfaces. Application to other surface types subject to
    // restrictions see code.

    // returns whether or not the given coedge shares a vertex with
    // this coedge -- the corr. gmlVertexGI is returned
    virtual bool CommonEdge(const gmlCoedgeGI&) const;

    // returns whether or not the given coedge shares a vertex with
    // this coedge -- the corr. gmlVertexGI is returned
    virtual bool CommonVertex(const gmlCoedgeGI&, const gmlVertexGI*&) const;

    // returns whether or not the given coedge shares the same curve
    // with this coedge
    virtual bool CommonCurve(const gmlCoedgeGI&) const;

    // returns whether or not the given coedge shares the same loop
    // with this coedge
    virtual bool CommonLoop(const gmlCoedgeGI&) const;

    virtual double EdgeLength() const;
    virtual double EdgeLength(const double, const double) const;
    virtual void Startpoint(gslPoint&) const;
    virtual void Endpoint(gslPoint&) const;

    virtual double LengthParam(const double, const double) const;

    virtual caxEdgeType GetEdgeType(const gmlCellGI&,
        double = 1.0e-6, // convex tolerance
        double = 1.0e-6  // concave tolerance
    ) const;

    virtual caxEDGE GetCaxEdge() const;

    virtual double MatAngleParam(const gmlCellGI&, double) const;

    // return true if the edge represent revolving around the given axis
    virtual bool IsEdgeRevolved(gslVector& rev_axis,
        gslPoint& axis_pnt) const;


    // return true if the edge is straight or almost straight. The tol used
    // is relative to the length of the edge (i.e., not absolute number)
    virtual bool IsEdgeQuasiStraight(const double tol = 1.0E-5) const;

    virtual caxCurveType Type() const;

    // three methods to query elliptical arcs
    virtual bool ArcCenter(gslPoint&) const;
    virtual bool RadiusRatio(double&) const;
    virtual bool ArcNormal(gslVector&) const;
    virtual bool MajorAxis(gslVector&) const;

    // Does this component represent a body in physical sense (ie is this 
    // component of highest dimension in its model)
    bool IsBodyCandidate() const;
    bool InternalLoopType() const;

    virtual bool IsVirtualTopology() const { return false; }
    virtual bool IsVirtualTopologyByCombine() const { return false; }
    virtual void VirtualTopoFtrListOwner(bool& on_parent, bool& on_child) const { on_parent = on_child = false; }


    virtual gslPoint GetArbitraryPointIn() const;
    virtual caxContainment PointContainment(const gslPoint&) const;
    // accuracy is not implemented in this virtual function
    virtual void GetMassProp(gslPoint& centroid, double& length, double accuracy = 1e-6) const;

    // return a 3D point corr. to given parameter
    virtual void EvaluatePosition(gslPoint&,
        const double) const;      // parameter

// returns a 3D point corr to a given normalized parameter t,
// t must be in the range 0 <= t <= 1.0.
// This query is used by datums etc...
    virtual void EvaluatePositionNormParam(gslPoint&, // Returned point
        double&,  // returned coedge param,
        const double normalised_param) const;      // parameter

// Evaluate the normalised parameter [0, 1] for the given point.
    virtual bool EvaluateNormParam(const gslPoint& pnt,
        double& norm_curve_param) const;


    // return a 3D mid point 
    virtual void EvaluateMidPoint(gslPoint&) const;


    // Do a perp projection of given point onto curve
    virtual bool FootParam(const gslPoint&,  // Point to be projected
        const gslPoint&,  // Point on curve close to foot point
        gslPoint&,        // the result of the projection
        double&,
        bool use_help_point = true) const;  // The foot param

// return the tangent at the given parameter
    virtual void EvaluateTangent(gslVector&, const double) const;

    // return the tangent of the curve at the given parameter
    // This is persistent tangent.  Use this if persistence is needed
    virtual void EvaluateCurveTangent(gslVector&, const double) const;

    // return the curvature at the given parameter
    virtual void EvaluateCurvature(gslVector&, const double) const;

    // return the parameter corr. to given 3D point
    virtual double EvaluateParameter(const gslPoint&) const;

    // if the point is at start or end vertex, return respective parameter
    virtual bool IsPointAtStartOrEndVertex(const gslPoint&, gslPoint&, double&) const;

    virtual double GetStartParameter() const;
    virtual double GetEndParameter() const;

    //  virtual double GetCurveStartParameter() const;
 //     virtual double GetCurveEndParameter() const;
 //     virtual void GetCurveStartAndEndParams(double& oStartP, double& oEndP) const;

     // return the low and hi ends of the parameter range
    virtual void ParameterRange(gslPoint&) const;

    // returns whether or not the parameter space of this gmlCoedgeGI
    // increases from start vertex to end vertex
    virtual bool IncreasingParameter() const;

    // Pcurve based queries.
    virtual bool HasPcurve() const;
    virtual void PcurveParamRange(gslInterval&) const;
    virtual void EvalPcurvePositionUV(gslPoint&, double pcurve_param) const;

    // Returns TRUE if the Coedge is closed and the 
    // underlying curve is periodic
    virtual bool IsPeriodic() const;
    virtual bool IsCurvePeriodic() const;

    // Check if the underlying curve is closed
    virtual bool IsCurveClosed() const;

    // Is the coedge a seam in a periodic face
    virtual bool IsSeam() const;

    // return intersection points with a given circle
    // and the number of such points
    virtual int CircleIntersect(
        const gslVector&,                               // plane normal
        const gslPoint&,                                // circle center
        const gslVector&,                                // major axis
        gslPoint***) const;                             // intersection points

        // Return the intersection points with a given sphere
        // and the number of such points
    virtual int SphereIntersect(
        const gslPoint&,   // Centre of sphere
        double,         // Radius of sphere
        gslPoint***) const;

    virtual bool IsAlongStrLine(const gslVector& unit_dir, // MUST be unit vector
        const gslPoint& pt_on_line) const;


    void Print(aioostream&) const;

    // compute a faceted representation of a given curve
    virtual void GetIntervalFacets(double,        // starting parameter on curve
        double,        // ending parameter on curve
        double,        // tolerance
        gslArrayPoint&,        // points along curve
        cowListFloat&)const; // parameters of points along curve

    virtual void GetFacets(double,           // tolerance
        gslArrayPoint&)const; // points along curve


    virtual caxDisplayMesh* DisplayMesh() const;
    virtual caxDisplayMesh* GetFacets(bool refacet, int granularity = gsl_Coarse);

    // the user has to delete the bmeMesh that will be returned
    bmeMesh* GetFullBmeMesh(bool iBeamElements = true, //beam = true, truss = false
        gslFacetingAccuracy iFacetAccuracy = gsl_FacetingAccuracyUnknown) const;

    void RewireDisplayMesh();

    // find the number of segments a curve contain. It is untended to be used
    // with splines for other types of curves it returns 1.
    virtual int NumSegments() const;

    virtual caxPersId GetStartPersId() const { return (_start_pers_id); }
    virtual caxPersId GetEndPersId() const { return (_end_pers_id); }

    void SetStartPersId(caxPersId id) {
        _start_pers_id = id;
    }

    void SetEndPersId(caxPersId id) {
        _end_pers_id = id;
    }

    void CopyPersIds(const gmlGeometricComponent* from);

    virtual caxBBox GetCaxBox()const;
    int CompMask() const { return cax_COEDGE_MASK; }
    virtual gmlCompType CompType() const { return gml_COEDGE_TYPE; }

    virtual bool GetDirectionalDistance(const gmlCoedgeGI& other_edge,
        const gslVector& dir,
        const gslMatrix& transform,
        const bool both_sides[2],
        double& dist,
        gslPoint res[2]) const;

    virtual bool GetRotationalData(gslPoint& rootPt) const;

    // Distance from edge
    virtual void GetMinimumDistance(const gmlCoedgeGI& other_edge,
        const gslMatrix& xform,
        gslSegment& result) const;

    // distance from point
    virtual void GetMinimumDistance(const gslPoint& point,
        const gslMatrix& xform,
        gslSegment& result) const;

    // Get an approximation of the angle between the two faces along
    // this coedge (The other face is given by the partner coedge)
    virtual bool ApproxAngleBetweenFaces(const gmlCoedgeGI* ce,
        double& max_angle) const;

    /// If edge is tolerant returns the tolernace on the edge
    bool IsTolerant(double& tolerance)const;

    /// Cached Point On
    static void SetPointOnCaching(bool tf);
    static bool GetPointOnCaching();
    gslPoint GetCachedPointOn();

    caxEDGE GetEdge()const;
    // END CODE GRABBER BLOCK   
private:

    caxPersId _start_pers_id;  // persistent id of start vtx
    caxPersId _end_pers_id;  // persistent id of end vtx

    static bool cache_point_on;  // use carefully , only when you are sure model hasnt changed
    bool _point_cached;
    gslPoint _cached_point_on;
    int _granularity;

public:

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    gmlCoedgeGI* DeepCopy() const
    {
        return 0;
        /* todo
        return (gmlCoedgeGI*)(this->gmlGeometricComponent::DeepCopy());
        */
    }




public:

    // Messaging/Database interface
    gmlCoedgeGI(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef gmlCoedgeGI_h