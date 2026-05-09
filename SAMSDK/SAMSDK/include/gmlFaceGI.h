/* -*- mode: c++ -*- */
#ifndef gmlFaceGI_h
#define gmlFaceGI_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// Begin local includes

#include <cowListInt.h>
#include <gmlGeometricComponent.h>
#include <gslBBox.h>
#include <typTypeTag.h>
#include <gmlCompType.h>
#include <clsUid.h>
#include <gmlListComponent.h>

class aioostream;
class gmlVertexGI;
class gmlCellGI;
class gmlCoedgeGI;
class gslPoint;
class gslVector;
class btrMesh;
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

class gmlFaceGI : public gmlGeometricComponent
{

    friend class as2AutoSubdivider2D;
    friend class gmlShellGeometry;

public:
    // Constructors, Destructor


    gmlFaceGI(gmlGeometricModel&,     // owner of this GC
        caxENTITY const         // CAX representation
    );


    virtual gmlGeometricComponent* Copy(gmlGeometricModel&, // Owner of the new gc
        void* const          // Acis rep of the new GC
    ) const;

    ~gmlFaceGI();

    static gmlGeometricComponent* ConstructComp(gmlGeometricModel&, void*);

    // Operators 

    //    gmlFaceGI& operator=(const gmlFaceGI&);
    bool operator==(const gmlFaceGI&) const;
    bool operator!=(const gmlFaceGI&) const;

    // Member functions
    // BEGIN CODE GRABBER BLOCK
    virtual gdyCompHitType GetGdyType() const { return gdy_GeomFaceHitEnm; }
    bool HasShellOwner() const;

    virtual bool  HasLoopType(caxLoopType) const;
    virtual int NumberOfLoops() const;

    virtual int NumberOfCoedgesInLoop(const int = 1) const;
    // return first gmlCoedgeGI in given loop
    virtual const gmlCoedgeGI* CoedgePtrInLoop(const int = 1) const;
    // return gmlVertexGI if given loop consists of a single vertex
    virtual const gmlVertexGI* VertexPtrInLoop(const int = 1) const;
    const gmlCellGI* PtrFrontCell() const;
    const gmlCellGI* PtrBackCell() const;
    // true if double sided, both outside
    bool TwoSided() const;
    const gmlCellGI* OppositeCellPtr(const gmlCellGI&) const;


    virtual const gmlCoedgeGI** GetCoedges(int&) const;
    virtual const gmlCoedgeGI** GetEdges(int&) const;
    virtual const gmlVertexGI** GetVertices(int&) const;
    const gmlFaceGI** GetAdjacentFaces(int& numFaces) const;
    virtual int NumCoedges() const;
    virtual int NumVertices() const;

    virtual const gmlFaceGI** FindInternalLoopFaces(int& numFaces, bool& hasLoop) const;

    //the callee should make sure that he is passing in an edge that indeed belongs to the face
    virtual bool EdgeAScratch(const gmlCoedgeGI* ipCoedge) const;

    // returns the surface type - planar, cylindrical etc.
    virtual caxSurfaceType Type() const;

    // Only makes sense if face is known to be spline
    // Provides swept, revolved, lofted, rolling ball
    // info which is useful for meshing.
    virtual caxSplineSurfType GetSplineSurfType() const;

    // Return the period of a periodic parametric surface, zero and False
    // if the surface is not periodic in either parameter or not
    // parametric.
    virtual bool ParamPeriodU(double& period) const;
    virtual bool ParamPeriodV(double& period) const;

    // A surface can be closed, but not necessarily periodic.
    // Return true if the underlying surface is closed
    virtual bool ClosedInU() const;
    virtual  bool ClosedInV() const;

    // Returns TRUE if a seam of the underlying surface
    // is on or within the face boundary.

    virtual bool HasUSeam() const;

    virtual bool HasVSeam() const;


    // Returns TRUE if the underlying surface has a singularity
    // which lies on or within the face boundary.
    virtual bool HasSingularity(bool* lo_u, bool* hi_u, bool* lo_v, bool* hi_v) const;
    virtual bool HasSingularity() const;
    virtual bool SingularU(double) const;
    virtual bool SingularV(double) const;

    // Does this component represent a body in physical sense (ie is this 
    // component of highest dimension in its model)
    bool IsBodyCandidate() const;

    virtual gslPoint GetArbitraryPointIn() const; // used to override base class
    virtual gslPoint GetArbitraryPointIn(bool printErrorMessage) const;
    bool GetSavedPointOnSurface(gslPoint& pnt) const;

    virtual bool IsVirtualTopology() const { return false; }
    virtual bool IsVirtualTopologyByCombine() const { return false; }
    virtual void VirtualTopoFtrListOwner(bool& on_parent, bool& on_child) const { on_parent = on_child = false; }
    virtual caxContainment PointContainment(const gslPoint&) const;
    virtual caxContainment ContainsUVPoint(const gslPoint& given_p, double u, double v) const;
    virtual void GetMassProp(gslPoint& centroid, double& area, double accuracy = 1e-6) const;

    virtual bool GetFaceFaceDistance(const gmlFaceGI* target_face, gslPoint& pnt1, gslPoint& pnt2, double& face_dist)const;

    virtual bool Clash(const gmlFaceGI* target_face, caxClashType& clash)const;

    //dummy method does nothing here returns thecurrent face
    virtual void AppendChildren(gmlListComponent& children) const;

    // returns whether or not this face and the given one are bounded
    // by a common edge -- the corr. gmlCoedgeGI on this face is returned
    virtual bool CommonEdge(const gmlFaceGI&,
        const gmlCoedgeGI*&) const;

    // returns whether or not this face and the given one are bounded
    // by a common edge -- the corr. array of gmlCoedgeGI's on *this* face 
    // is returned
    virtual bool CommonEdges(const gmlFaceGI&,
        int&,
        const gmlCoedgeGI***) const;

    // returns whether or not the given coedge shares an edge
    // bounding this face -- the corr. gmlCoedgeGI on this face is returned
    virtual bool CommonEdge(const gmlCoedgeGI&,
        const gmlCoedgeGI*&) const;

    // returns whether or not the given face shares the same surface
    // with this face
    virtual bool CommonSurface(const gmlFaceGI&) const;

    // return the coords of the centroid and normal at that point
    virtual void GetCentroid(gslPoint&,
        gslVector&,
        double = 1e-6) const;  // requested relative accuracy

    bool IsSolidOutside() const;
    bool IsSolidInside() const;
    bool IsShell() const;

    bool HasBackCell() const;
    bool HasBothCells() const;
    bool HasNoCells() const;

    // return the area of the face
    virtual double GetArea(double accuracy = 1e-6) const;
    virtual double GetFacetsArea() const;
    bool AreaGreaterThan(double small_area) const;

    // return a 3D point corr. to given parameters
    // NOTE that the 3D point is in the coord. system of the
    // ACIS model, not in the coord. system of the GM
    virtual void EvaluatePositionAtUV(gslPoint&,
        const double,             // u
        const double) const;      // v

    virtual void ProjectOntoSurf(const gslPoint&,  // gslPoint cloNormalse to surf
        gslPoint& // gslPoint on surf nearest the given point
    ) const;


    virtual void ProjectOntoExtrapulatedSurf(const gslPoint&,  // gslPoint close to surf
        gslPoint&  // gslPoint on surf nearest the given point
    ) const;

    // same as projectOntoSurf but will return false if the projected point is outside
    // the face
    virtual bool ProjectOntoFace(const gslPoint&,  // gslPoint close to surf
        gslPoint& // gslPoint on surf nearest the given point
    ) const;

    virtual void EvalPrincipalCurvature(const gslPoint&,   // Given point
        double&, // First curvature
        double& // Second curvature					
    ) const;

    virtual void EvalPrincipalCurvature(const gslPoint&,   // Given point
        double&, // First curvature
        double&, // Second curvature
        gslVector&, // principla direction 1
        gslVector&  // principla direction 2
    ) const;

    // Average Gaussian curvature for multiple points on face
    virtual double EvalGaussCurvature(double&,            // mean curvature along principal direction 1
        double&) const;	 // mean curvature along principal direction 2)     

// return the tangent at the given parameters
    virtual void EvaluateDerivs(gslVector***,  // 1st derivs
        gslVector***,  // 2nd derivs
        bool,   // Eval 2nd derivs
        const double, // u
        const double) const; // v


    virtual void EvaluateNormalAtUV(gslVector&,
        const double,             // u
        const double) const;      // v

    virtual int EvaluateNormalChkAtUV(gslVector&,
        const double,         // u
        const double) const;  // v

// Evaluate normal at given point
    virtual int EvaluateNormal(gslVector& normal,
        const gslPoint& point) const;

    // return the parameters corr. to given 3D point
    // NOTE that the 3D point must be in the coord. system of the 
    // ACIS model, not in the coord. system of the GM
    virtual void EvaluateParameters(gslPoint&,
        const gslPoint&) const;

    // return the low and hi ends of the parameter space
    // enclosed by the current bounding box of this gmlFaceGI
    virtual void ParameterRangeUV(double&, double&,          // low and hi u
        double&, double&) const;   // low and hi v


// return the low and hi ends of the parameter space
// of the underlying surface 
    virtual void SurfParamRange(double&, double&,          // low and hi u
        double&, double&) const;   // low and hi v


// returns whether or not this PC is aligned w/ its underlying
// geometry
    virtual bool Aligned() const;

    void Print(aioostream&) const;


    // returns data defining the conical surface of the given face
    virtual void GetConeSurfaceData(gslPoint&,        // center of ellipse defining
                           // the cone
        gslVector&,       // normal to plane of ellipse
        gslVector&,       // major axis of ellipse
        double&,       // ratio of minor to major axis
                   // lengths of ellipse
        double&,       // sine of half angle of cone
        double&) const; // cosine of half angle of cone


// returns data defining the spherical surface of the given face
    virtual void GetSphereSurfaceData(gslPoint&,         // center of sphere
        double&) const; // radius of sphere

// returns data defining the planar surface of the given face
    virtual void GetPlaneSurfaceData(gslPoint&,         // root_point
        gslVector&) const; // Normal to plane

    virtual void GetTorusSurfaceData(gslPoint&,  // Centre of torus
        gslVector&, // Normal to plane of torus
        double&, // Major radius
        double&) const; // Minor radius

    virtual bool GetRotationalSurfaceData(gslPoint& rootPt,
        gslVector& axis,
        bool& is_spherical) const;


    virtual caxDisplayMesh* DisplayMesh() const;
    // Get Faceted Representation of the Face
    virtual caxDisplayMesh* GetFacets(bool refacet,
        gslPoint* face_pnt);
    void RewireDisplayMesh();

    // Compute isolines
    virtual void GetIsolines(int numIsolines, // number of isolines in each direction
        cowListInt& numPoints, // num points per isoline
        gslArrayPoint& isolinePoints) const; // point coords

// Get faceted representation of the face, for triangular meshing only.
    virtual btrMesh* Facets(int,           // indicate which faceting attempt
        double = -1.0    // optional; max facet len for curved surfaces
    ) const;

    virtual int GetBestSeamSplits(gslPoint***,   // First pair of splitting points
        gslPoint***) const;  // Second pair of splitting points

    virtual void CopyBBox(const gmlGeometricComponent* from);
    gslBBox GetBBox() const;
    virtual caxBBox GetCaxBox()const;
    int CompMask() const { return cax_FACE_MASK; }
    virtual gmlCompType CompType() const { return gml_FACE_TYPE; }


    virtual bool GetDirectionalDistanceFromEdges(const gmlFaceGI& other_face,
        const gslVector& dir,
        const gslMatrix& transform,
        const bool both_sides[2],
        double& dist) const;

    virtual bool GetDirectionalDistance(const gmlFaceGI& other_face,
        const gslVector& dir,
        const gslMatrix& transform,
        const bool both_sides[2],
        double& dist,
        gslPoint res[2]) const;

    ///Get the distance from a point to a face
    virtual bool GetDistanceFromPoint(
        const gslPoint& pnt,
        const gslMatrix& face_xform,
        double& dist);

    bool Invalid() const { return _invalid; }
    void SetInvalid(bool tf) { _invalid = tf; }

    void* GetBmeMesh()const;
    void* GetFacetStrips()const;

    void* GetFullBmeMesh() const; // the user has to delete this
    bool FaceHasDisplayMesh() const;

    bool ComputeBBox();
    // END CODE GRABBER BLOCK
protected:

    gslBBox _bbox; // 112, 14

    void CreateTriStrips();
    // void* to avoid dependency
    void* _facetStrips; // 208, 26
    void* _bmeMesh; // 216, 27
    void* _bmeFaceList; // 224, 28

private:

    // the bbox is used to determine the parameter range for infinite
    // surfaces -- the bbox can be set to the current boundary of the 
    // corr. face, with the SetBBox method

    bool _invalid; // 232

    caxFACE GetFace()const;

    void WriteInputFileFromFacets(const caxDisplayMesh* mesh,
        const QString& fileName)const;

    const gmlCoedgeGI** AnyExternalCoedgeInFace(int& numCoedges) const;
    const gmlCoedgeGI* GetFirstInternalCoedgeInFace(bool& hasCoedge) const;

    void DeleteTriStripData();

public:

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    gmlFaceGI* DeepCopy() const
    {
        return (gmlFaceGI*)(this->gmlGeometricComponent::DeepCopy());
    }

public:
    // Messaging/Database interface
    gmlFaceGI(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef gmlFaceGI_h