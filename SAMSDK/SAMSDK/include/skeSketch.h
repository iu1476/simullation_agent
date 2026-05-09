/* -*- mode: c++ -*- */
#ifndef skeSketch_h
#define skeSketch_h

//
// Includes
//


// Begin local includes
#include <gmlBaseSketch.h>
#include <idbUtils.h>
#include <skeTypes.h>

#include <skeGeom.h>
#include <gslBBox.h>
#include <skeSkVertex.h>
#include <skeDim.h>
#include <gslPersistentMatrix.h>
#include <typTypeTag.h>
#include <cowMapUint2Uint.h>
#include <cowListInt.h>
#include <omuxoObjVarray.h>
#include <clsUid.h>

class geuVtxDescriptor;
class geuEdgeDescriptor;


class gmlGeometricModel;
class gmlToolGeometry;
class gslStLine;

//
// Forwards
//
class gslMatrix;
class gslPoint;
class gslVector;
class g3dPoint;
class g3dVector;

class skeLine;
class skeArc;
class skeCircle;
class skeEllipse;
class skeBlend;
class skeSpline;
class skeNurbs;
class skeSpot;
class skeCat;

class VertexGI;
class CoedgeGI;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// profile containment types
#ifndef ProfileContainmentTypeDefined
#define ProfileContainmentTypeDefined
enum ProfileContainment
{
    PROFILE_INSIDE, PROFILE_OUTSIDE,
    PROFILE_INTERSECT, PROFILE_UNKNOWN
};
#endif

// Ranges for different ID spaces - start at zero
#define MIN_USER_ID          0
#define MIN_REFERENCE_ID   1e7
#define MIN_TEMPORARY_ID   2e7
#define MAX_USER_ID        1e7-1
#define MAX_REFERENCE_ID   2e7-1
#define MAX_TEMPORARY_ID   3e7-1

// sketch view types
#ifndef skeViewEnmDefined
#define skeViewEnmDefined
enum skeViewEnm
{
    ske_NORMAL_VIEW = 100,
    ske_AXISYM_VIEW
};
#endif

// sketch structs

struct Interesting_Skpoint
{
    gslPoint point;                // interesting point coords
    int id;                   // IP id
    skeIPRules rule;                 // rule type code
    gslPoint proj;                 // optional projection line pt
    const skeGeom* owner;                // the owner
    const skeGeom* reference;            // optional reference geom
};

struct Skgroup
{
    skeGeom* geom;                  // the geom (not const)
    bool handle1;               // is the first handle in the group?
    bool handle2;               // is the second handle in the group?
    bool handleC;               // is the center handle in the group?
    int nmrKnots;              // nmr knots in the grouped geom
    bool* knotNth;               // is the Nth knot in the group
};

struct Skprofile_segment
{
    const skeGeom* geom;                  // the geom
    bool reverse;               // is the geom reversed in the seq?
};

struct skeMapping
{
    void* from;
    void* to;
};

struct skeHeadTail
{
    int head;
    int tail;
};

//
// Class definitions
//

class skeSketch : public gmlBaseSketch
{
public:
    enum IdSpace 
    {
        UserCreatedIdSpace,    // for regular user-created entities
        ReferenceIdSpace,      // for projected entities
        TemporaryIdSpace       // for temporary entities
    };

    enum TransformType 
    {
        skeTRANSLATE,
        skeROTATE,
        skeMIRROR,
        skeSCALE
    };

    enum skeIPSetting 
    {
        skeIPOff,
        skeIPNormal,
        skeIPAllIntersections
    };

    // Friends

    friend class skeCat; // so it can supply Creation, Copy, Deletion methods
              // to clients

// Constructors, Destructor

    skeSketch(const gslMatrix* = NULL,         // rigid transform 
        const double = 300.0,             // sheet size
        const double = 10.0);             // grid size

    skeSketch(const skeSketch&);               // regular copy
    skeSketch(const skeSketch&, uint dummy); // special UNDO copy

// Don't call the destructor directly unless you are sure the sketch is
// not referenced by the catalog. The catalog is very confusing.
// I've never seen a design description of what it's responsibilities are,
// however I can tell you that it doesn't like it when you delete a
// referenced sketch by calling the destructor directly -P.T.
    ~skeSketch();

public:

    gmlToolGeometry* WireFromSketch1(int prof_index = 1,
        bool check_self_intersections = true,
        bool uniteIndvEdge = false);

    gmlGeometricModel* WireFromSketch(int prof_index = 1,
        bool check_self_intersections = true,
        bool uniteIndvEdge = false);

    gmlToolGeometry* ShellFromSketch(void);

    // added for messaging

// Operators 

    skeSketch& operator=(const skeSketch&);
    bool operator==(const skeSketch&) const;
    bool operator!=(const skeSketch&) const;

    // Member functions

    // Sheet & grid size

    void SetSheetGridSize(double,                    // sheet size
        double);                   // grid size


// Tranforms

    void SetRigidTransform(const gslMatrix&);           // sketch->world

// skeGeom creating functions

    int CreateLine(const gslPoint&,                   // start pt
        const gslPoint&,                   // end pt
        DrawType = FOREGROUND,
        skeIPFlavor = IP_FLAVOR_VANILLA);

    int CreateRectangle(const gslPoint&,              // start pt of box
        const gslPoint&,              // diagnol pt of box
        double,                        // alignment angle
        DrawType = FOREGROUND);

    int CreateArcSE(const gslPoint&,                  // start pt
        const gslPoint&,                  // end pt
        const gslVector&,                 // start direction
        DrawType = FOREGROUND);

    int CreateArc3Points(const gslPoint&,                  // start pt
        const gslPoint&,                  // end pt
        const gslPoint&,                  // point on arc
        DrawType = FOREGROUND);

    int CreateArcCSE(const gslPoint&,                 // center pt
        const gslPoint&,                 // start pt
        const gslPoint&,                 // end pt
        const gslVector&,                // start direction
        DrawType = FOREGROUND);

    int CreateCircle(const gslPoint&,                 // center pt
        const gslPoint&,                 // circumference pt
        DrawType = FOREGROUND);

    int CreateEllipse(const gslPoint&,                // center pt
        gslPoint&,                      // first axis pt
        gslPoint&,                      // second axis pt
        DrawType = FOREGROUND);

    int CreateEllipticalArc(const gslPoint&,                // center pt
        const gslPoint&,                // majorAxis pt
        const gslPoint&,                // minorAxis pt
        const gslPoint&,                // start point
        const gslPoint&,                // end point
        bool,                            // clockwise ?
        DrawType = FOREGROUND);

    int CreateEllipticalArc(const gslPoint&,                // center pt
        const gslVector&,               // major axis
        const double&,                   // radius ratio
        const gslPoint&,                // start point
        const gslPoint&,                // end point
        const gslVector&,               // start tangent
        DrawType = FOREGROUND);

    int CreateBlendArc(const int,                // first geom
        const int,                // second geom
        const gslPoint&,           // first near pt
        const gslPoint&,           // secont near pt
        double,                     // blend radius
        DrawType = FOREGROUND);

    int CreateSpline(int,                              // nmr points
        const gslPoint[],                   // points
        DrawType = FOREGROUND);

    int CreateSpot(const gslPoint&,                // pt
        DrawType = CONSTRUCTION);

    int CreateNurbs(caxEDGE edge,
        const gslPoint& start,
        const gslPoint& end,
        DrawType = FOREGROUND);

    // Constructions

    int Create2ptConstructionLine(const gslPoint&,    // start pt
        const gslPoint&);   // end pt

    int CreateHorConstructionLine(const gslPoint&,    // thru point
        const double);       // at angle

    int CreateVerConstructionLine(const gslPoint&,    // thru point
        const double);       // at angle 

    int CreateAngConstructionLine(const gslPoint&,    // thru point
        double);             // angle degrees

// gslPoint creating function

    void CreatePoint(const gslPoint&,                   // pt
        DrawType = FOREGROUND);


    void BeginLine(const gslPoint& start_pt,
        int owner_geom_id);

    // Dimension creating functions

    int CreateDimHor(const int,                  // 1st vertex id
        const int,                  // second vertex id
        const gslPoint&);            // text posn

    int CreateDimVer(const int,                  // 1st vertex id
        const int,                  // second vertex id
        const gslPoint&);            // text posn

    int CreateDimObl(const int,                  // 1st vertex id
        const int,                  // second vertex id
        const gslPoint&);            // text posn

    int CreateDimRad(const int,                  // arc/circle geom id
        const gslPoint&);            // text posn

    int CreateDimAng(const int,                  // line1 geom id
        const int,                  // line2 geom id
        const gslPoint&);            // text posn

// Delete function

    void Delete(const int);                       // geom or dim id
    void Delete(int,                              // nmr geom/dim ids
        const int*);                      // list of geom or dim ids

// Undo/Redo

    void Tidy(bool cleanRef = true,
        bool cleanTemp = true,
        bool cleanDoom = true,
        bool cleanIPs = true);                                    // scrap all deleted geoms

    void SetUndoMark();                             // mark a place where
                                    // the user might undo

    void DeleteUndoMark();                          // scrap undoSketch

    bool Undo();                                    // backup to the last
                                                    // undo mark

// Modify functions

    int TrimCurve(const int,                 // first geom
        const gslPoint&);         // first near pt

    int ExtendCurve(const int,               // first geom
        const int,               // second geom
        const gslPoint&,          // first near pt
        const gslPoint&);         // second near pt

    int BreakCurve(const int,                // first geom
        const int,                // second geom
        const gslPoint&,           // first near pt
        const gslPoint&);          // second near pt

    int Paste(const skeSketch*,               // Paste (retrieve) another
        bool newIds = true);             // sketch into this one,
                                                 // return nmr new geoms

    void DeleteReferences();                     // prepare a sketch for
                                 // SaveAs by deleting any
                                                 // references to external
                                                 // objects

    void DeleteUnusedReferences(                 // delete any unused ref geoms
        int nmr_to_pardon = 0);                // pardon first N ref geoms

    bool IsCopyable(int nmr_geom_ids,
        const int* geom_ids) const;

    bool CopyMove(int,                         // nmr geoms
        const int*,                  // list of geom ids
        const gslVector&);            // move the list by vector

    bool CopyRotate(int,                       // nmr geoms
        const int*,                // list of geom ids
        const gslPoint& center_of_rotation,
        double angle_in_degrees);

    bool CopyMirror(int,
        const int*,
        const int);

    bool CopyScale(int,
        const int*,
        double scale,
        const gslPoint& scaleCenter);

    void GroupClear();                           // clear the group

    void GroupAddVertex(const int);            // group geom by vertex

    bool GroupMove(const gslVector&,            // move the group by vector
        bool recalcIPs = true);

    bool GroupRotate(                            // rotate the group
        const gslPoint& center_of_rotation,
        double angle_in_degrees,
        bool recalcIPs = true);

    bool GroupMirror(const int,
        bool recalcIPs = true);

    bool GroupScale(double scale,
        const gslPoint& scaleCenter,
        bool recalcIPs = true);

    bool GroupMerge(
        double value,
        bool withAll = false,
        bool recalcIPs = true);

    bool GroupTransformation(const gslMatrix transformationMatrix,
        int,
        bool recalcIPs = true);

    bool GroupValidateDimension(                 // is dimension suitable
        const int,                             // selected dimn
        double&,                                 // old value
        double&,                                 // old minor axis value
        bool&,                                   // first vertex grouped?
        bool&);                                  // second vertex grouped?

    bool GroupMoveToDimension(                   // move the group by dimn
        const int,                             // selected dimn
        double,                                  // new value
        double,                                  // new minor axis length
        bool recalcIPs = true);

    void Color(
        const int,                                // entity
        int);                                     // color
                                                    // 0 = white
                                                // 1 = yellow
                                                // 2 = cyan
                                                    // 3 = magenta
                                                    // 4 = green
                                                    // 5 = blue

    bool IsBlendGeom(const int geom_id) const;  // geom id

    bool SetBlendRadius(const int,              // geom id
        double);                  // new radius

// Profiles

    bool BuildWires(const int,		  // profile_occ
        void**,			  // wire_body 
        const bool,		  	  // invert_profile
        const bool);		  // check_self_int

    bool BuildShell(void*& shell_vp);

    bool MakeProfile(const int);                // geom id

    bool MakeSection(                             // closed section
        Failure* = NULL);                        // optional error indicator

    bool MakePath(                                // precisely 1
        Failure* = NULL);                        // optional error indicator

    bool MakeSweepPath(                           // precisely 1
        Failure* = NULL);                        // optional error indicator
        // as above + if closed, path must be tangent continuous

        // makes N profiles (not necessarily connected)
    int MakePaths(                              // 1 or more, returns nmr
        MakePathsOptions opt = CheckForIntersections);

    bool IsUniqueCenterLine(
        Failure* = NULL) const;               // optional error indicator

    bool MakeCenterLine(gslPoint&,            // 1st point on line
        gslPoint&,            // 2nd point on line
        bool&,                 // is prof on left of line
        Failure* = NULL,      // optional error indicator
        bool axiSym = false);

    bool TestValidCenterLine(const gslPoint&,      // 1st point on line
        const gslPoint&,      // 2nd point on line
        bool&,                 // is prof on left of line
        Failure* = NULL) const; // optional error indicator

    bool FindPointNotOnLine(const gslStLine&, gslPoint& handle) const;

    //Support For twist

    bool MakeTwistCenter(gslPoint&, Failure* = NULL);

    bool IsUniqueTwistCenter(Failure* = NULL) const;

    //Check to see if sketch confrims to analytic rigid surf definition
    bool IsValidAnalyticRigidSurfSketch(QString& failure_reason,
        bool check_for_revolved_surfs = false) const;
    int NmrProfiles() const;                       // number of profiles
    int NmrGeomsInProfile(const int) const;      // profile index

    bool ProfileIsClosed(const int) const;       // profile occurrence
    int ProfileEnclosureCount(const int) const; // profile occurrence
                // how deeply is this profile enclosed?

    const skeGeom* GetGeomInProfile(const int,       // profile occurrence,
        const int,       // geom occurrence
        bool*) const;  // reversed?

    bool GetProfileHandle(gslPoint&) const;

    bool ProfilesFailed() const;                  // did attempt fail?

    int GetOpenVertexInProfile(                 // vertex id of head ot tail
        const int,                              // profile ,
        int) const;                             // 0 or 1, head/tail

    const skeGeom* GetGeom(const int) const;     // geom id

    uint GetID() const;                            // permanent id
    void SetID(uint);                              // permanent id

// Enquiry

    void Details(const int) const;                 // geom id

    double ProfileArea(const int) const;         // profile_occ

// Access functions

    int NmrGeoms() const;
    int GetGeomID(int n) const                 // occurrence 1..Ngeoms
    {
        return _geoms[n - 1]->GetID();
    }
    int NmrVisibleGeoms() const;                 // excluding DOOMED

    int NmrDimensions() const;
    int GetDimensionID(int n) const            // occurrence 1..Ndims
    {
        return _dims[n - 1]->GetID();
    }
    const skeDim* GetDim(const int) const;      // dim id

    int NmrVertices() const;
    int GetVertexID(int n) const               // occurrence 1..Nverts
    {
        return _vertices[n - 1]->GetID();
    }
    int NmrVisibleVertices() const;

    const skeSkVertex* GetVertex(
        const int,                              // occurrence 1..Nverts
        gslPoint&,                               // point
        int&) const;                            // vertex id

    bool FindVertex(const int,                 // vertex id
        gslPoint&) const;           // point

    bool LocateVertex(const gslPoint&,
        int&) const;             // vertex id

// as above but returns nearest vertex on specific geom
    int LocateVertexOnGeom(                       // returned vertex id
        int geom_id,
        const gslPoint& near_pt) const;

    // TODO make private
    skeSkVertex* GetVert(const int) const;    // vertex id

    const skeSkVertex* ConstGetVertex(const int id) const {
        return GetVert(id);
    }
    skeSkVertex* GetVertex(const int id) const {
        return GetVert(id);
    }

    int NmrInterestingPoints() const;
    bool GetInterestingPoint(const int,        // occurrence 0..nmrIntPts-1
        gslPoint&,         // point
        skeIPRules&,       // IP rule
        gslPoint&,         // optional proj pt
        int& id,          // IP id
        const skeGeom*& owner,
        const skeGeom*& reference) const;

    bool FindInterestingPoint(const int,       // IP id
        gslPoint&,        // point
        skeIPRules&,      // IP rule
        gslPoint&) const; // optional proj pt

    bool PointTangent(int owner_geom_id,
        const gslPoint&,              // find the tang. at point
        gslVector&) const;            // dirn

    bool TangentAtProfileStart(gslPoint& start_pos, gslVector& tangent) const;

    bool CenterPoint(const int,                 // geom id
        gslPoint&) const;           // center point

// Record information of projected entities, a.k.a. background entities,
// a.k.a. reference entities

    void AssociateVertexToBackground(const int,          // vertex id
        geuVtxDescriptor*);  // GM vertex

    void AssociateVertexToBackground(const int,          // vertex id
        geuEdgeDescriptor*); // GM coedge

    void AssociateVertexToBackground(const int,          // vertex id
        uint,               // datum pt id
        uint);              // datum pt page_num

    void AssociateVertexToBackground(const int,          // vertex id
        uint,               // datum ax id
        uint,               // datum ax page_num
        skeAxisEndType end_type);// which of 2 ends

    void AssociateCoedgeToBackground(const int,          // geom id
        geuEdgeDescriptor*); // GM coedge

    void DisassociateVertexFromBackground(const int vertex_id);

    void DisassociateCoedgeFromBackground(const int geom_id);


    // Indicative point (X, Y, Nth) 'findAt' alternative to IDs

    const skeSkVertex*
        FindVertexAtIndicativePoint(const gslPoint& findAt,
            int Nth) const;

    const skeGeom*
        FindGeomAtIndicativePoint(const gslPoint& findAt,
            int Nth) const;

    bool ConvertIdToIndicativePoint(
        const int,                             // geom or vertex id
        gslPoint& findAt,
        int& Nth) const;


    // Display function

    void GenerateGeoms(int&,              // nmr polylines
        const skeGeom**&,   // array of geom ptrs
        int*&,             // array of geom ids
        int*&,             // array of geom colors
        DrawType*&,          // array of geom types
        int*&,             // offset array
        double*&) const;     // coord array

    void GenerateDimensions(int&,              // nmr dims
        int*&,             // array of dim ids
        int*&,             // array of dim colors
        g3dPoint*&,         // text point
        double*&,            // text angle
        char**&,             // string array
        int*&,             // offset array
        double*&) const;     // coord array


    const gslMatrix* RigidTransform() const;      // sketch to world coords
    const gslMatrix* InverseTransform() const;    // world to sketch coords

    gslPoint Origin() const { // return origin in world coordinates
        return gslPoint(_rigid_transform.NewOrigin());
    }

    // local grid shift/align
    void SetSketch2GridTransform(const gslMatrix&);   // sketch->grid transf
    gslMatrix GetGrid2SketchTransform() const        // grid to sketch coords
    {
        return _sketch2grid_transform.InverseRigidTransform();
    }
    gslMatrix GetSketch2GridTransform() const        // sketch to grid coords
    {
        return _sketch2grid_transform;
    }
    bool GetGridShiftOn() const
    {
        return !_sketch2grid_transform.IsIdentity();
    }

    bool IsMarkedAsCopy() const;                 // sketch is copy?
    const skeSketch& OriginalSketch() const;           // original

// Generate Dimensions and intersection IPs

    void RecalculateIPsDims();              // recalculate everything: IPs & Dims, etc
    void RecalculateIPs();                  // only recalculate the IPs

// Grid / sheet size / bounding box

    void SetGridSize(double);               // grid size
    double GetGridSize() const;             // return grid size
    void SetSheetSize(double);              // sheet size
    double GetSheetSize() const;            // return sheet size

    void SetSheetAuto(bool);                // auto sheet size calculation
    bool GetSheetAuto() const;              // Auto - on or off

    void SetGridAuto(bool);                 // auto grid spacing calculation
    bool GetGridAuto() const;               // Auto - on or off

    void SetGridFrequency(int);           // 1 out of every N
    int GetGridFrequency() const;         // return N

    void SetGridDisplayOn(bool);            // ON or OFF
    bool GetGridDisplayOn() const;          // ?

// Construction display on/off

    void SetConstructionsDisplayOn(bool);   // ON or OFF
    bool GetConstructionsDisplayOn() const;  // ?

// Dimension attributes

    void SetDimensionTextHeight(double);    // text height
    double GetDimensionTextHeight() const;
    void SetDimensionPrecision(int);      // nmr digits after .
    int GetDimensionPrecision() const;
    void SetDisplayDimensions(bool);
    bool GetDisplayDimensions() const;

    void SetIPCalculations(skeIPSetting setting);
    skeIPSetting GetIPCalculations() const { return _IPsetting; }
    void SetIPCalculationsOn(bool);         // ON or OFF
    bool GetIPCalculationsOn() const;       // ON or OFF

    void SetOldStyleIDsOn(bool);            // ON or OFF
    bool GetOldStyleIDsOn() const { return _old_style_RefIDs_on; }

    // for messaging/database
    // DANGER:  I have made DynTypeId *nonvirtual* because no one inherits from
    //          skeSketch. If this changes, then make DynTypeId virtual.
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    // use the messaging code to return a DeepCOpy of this Sketch
    /* todo
    gmlBaseSketch* DeepCopy() const
    {
        return (gmlBaseSketch*)DDB_DeepCopyPtr(this, DynTypeId());
    }
    */
    gmlBaseSketch* DeepCopy(int newid);

    // Variables.  MUST be declared const since they're public

        // protected: It would be nice to make this a protected method
        // s.t. only sktF_Utils can use it but I don't know how to make
        // a list of utility functions a friend class
    void NewArcStartDirection(const int,          // geom id
        const gslVector&);       // start direction

    skeViewEnm GetViewType() const { return (skeViewEnm)_viewType; }
    void SetViewType(skeViewEnm vt) { _viewType = vt; }

    // Timestamp allows a quick comparison of two versions of a sketch for
    // a difference

    double GetTimeStamp() const;
    bool IsIdenticalTo(const skeSketch& other) const;

    enum ConstrainByDim {
        ConstrainByDimHor,
        ConstrainByDimVer
    };

    // Searches Vertical (or Horizontal) dimension and returns a BACKGROUND
    // vertex ID that may be used to constrain the sketch
    // Returns 0 if no suitable vertex exists
    int SearchForConstrainingDimension(ConstrainByDim dimType,
        bool ignoreExisting = true) const;

    // Searches vertices for coincidence and returns a vertex ID that has both
    // BACKGROUND and FOREGROUND owners and may be used to constrain the sketch
    // Returns 0 if no suitable vertex exists
    int SearchForConstrainingCoincidence(bool ignoreExisting = true) const;


    // Indicates those vertices to be used as placement constraints
    void ResetConstraintReferences(int,                // 1st vertex id
        int);               // second vertex id

    void AddGeom(skeGeom*);                         // ptr to geom

    void DeleteGeom(const int);                    // geom id
    void DeleteDim(const int);                     // dim id

    Skgroup* GroupGeom(skeGeom*);                 // add geom to group

    bool CopyAndGroup(int,                         // nmr geoms
        const int*);                 // list of geom ids

    void AddBlend(skeBlend*);                          // ptr to blend arc
    void RemoveBlend(skeBlend*);                       // ptr to blend arc

    void AddDim(skeDim*);                              // ptr to dimension
    void RemoveDim(skeDim*);                           // ptr to dimension

// Profile

    ProfileContainment CompareProfiles(const int,  // first (target) profile
        const int); // second profile index

    bool BuildAllProfiles(const skeGeom* = 0);      // find all profiles

    bool BuildProfile(const int,               // geom id
        bool stopAtBranch = false,
        bool goBackwards = false);

    void ScrapProfiles();                            // scrap old profiles

    // returns chainIds
    cowListInt BuildChainOfGeoms(int seedId) const;

    // Generate intersection IPs
    void IntersectGeomWithAll(const skeGeom*,
        int startIndex = 0);
    void IntersectLineWithAll(const skeLine&,
        int startIndex = 0);
    void IntersectCircleWithAll(const skeCircle&,
        int startIndex = 0);
    void IntersectArcWithAll(const skeArc&,
        int startIndex = 0);
    void IntersectSplineWithAll(const skeSpline&,
        int startIndex = 0);
    void IntersectSpotWithAll(const skeSpot&,
        int startIndex = 0);
    void IntersectNurbsWithAll(const skeNurbs&,
        int startIndex = 0);
    void IntersectEllipseWithAll(const skeEllipse&,
        int startIndex = 0);

    const skeSkVertex* GetSkVertex(const int) const;  // occurrence

    void AddInterestingPoint(const gslPoint&,          // IP point
        skeIPRules,               // why of interest?
        const skeGeom* = 0,       // owner geom
        const gslPoint* = 0,      // optional proj point
        const skeGeom* = 0);      // optional reference geom
    void RemoveInterestingPoint(const int);       // IP id
    void ClearAllIPs();

    skeSkVertex* ReUseVertex(const gslPoint&,     // reuse (or create if
        EnumHandleType);           // none) a vertex at point

    skeSkVertex* NewVertex(const gslPoint&,       // create a new vertex
        EnumHandleType);            // at point

    void RemoveVertex(const int);                 // vertex id

    double Distance(const gslPoint&,
        const gslPoint&) const;

    bool FindNextGeom(const skeGeom*,           // the from geom
        gslPoint&,                // the current end point
        const skeGeom*&,          // the to geom
        bool&) const;              // is 'to' reversed?

    gslBBox GetBaseBBox() const;
    void SetBaseBBox(const gslBBox&);
    bool CompareGeoms(const skeGeom& geom);

    bool _duplicateFailed;

private:

    // Internal functions

    void MarkAsCopy();                              // and color all geoms blue

    // called by constructors to allocate the variable arrays
    void Init(const gslMatrix* = NULL);              // rigid transform

    void* MapLookup(void*);
    void MapAdd(void*, void*);

    uint GetChildId();                      // id generator

    void DetermineIdSpace(DrawType);          // sets appropriate id space

    void RecoverPtrsFromIDs();   // convert IDs to ptrs after a database read

    // grow variable arrays - make sure there is at least
    // room for 'size' more elements
    void GrowGeoms(int size = 1);
    void GrowVertices(int size = 1);
    void GrowDims(int size = 1);
    void GrowIPs(int size = 1);
    void GrowProfiles(int size = 1);
    void GrowMap(int size = 1);

    void UpdateTimeStamp();

    void SearchForGroupedStartEndVerts(int gi,                  // group index
        bool& is_start_grouped,
        bool& is_end_grouped)const;
    skeGeom* ConvertSplineToNurbs(skeGeom* geom);


    // Internal data

    uint _last_user_id;                     // dole out ids for user-created
    uint _last_temporary_id;                // dole out ids for temporaries
    uint _last_reference_id;                // dole out ids for references
    IdSpace _id_space;                        // dole out diff ids depending
                                      // on type

    uint _id;                               // an identifier for this sketch

    double _grid_size;                        // sketch attributes
    double _sheet_size;
    bool   _sheet_auto;
    bool   _grid_auto;
    bool   _grid_display_on;
    int  _grid_frequency;
    bool   _constructions_display_on;
    double _dimension_text_height;
    int  _dimension_digits;
    bool   _display_dimensions;

    skeIPSetting _IPsetting;                 // IP calcs may be adjusted for speed
    bool   _old_style_RefIDs_on;              // flag may be turned on/off

    int   szGeoms;                          // high water marks
    int   szDims;
    int   szVertices;
    int   szIPs;
    int   szProfiles;
    int   szMap;

    int _nmr_geoms;                         // number of Geoms
    skeGeom** _geoms;                       // list of ptrs to Geoms

    int _nmr_vertices;                      // number of vertices
    skeSkVertex** _vertices;                // all vertices in the sketch

    int _nmr_dims;                          // number of Dims
    skeDim** _dims;                         // list of ptrs to Dims

    int _nmr_interesting_points;             // number of I. points
    Interesting_Skpoint** _interesting_points; // all I. points in the sketch

    gslBBox _bbox;                           // Base bounding box for a feature

    int _nmr_profile_geoms;                 // nmr in profile
    Skprofile_segment* _profile_geoms;       // all geoms which make up a 
                                  // a connected profile
    bool _profile_is_closed;                  // is it closed?

    int _nmr_grouped_geoms;                 // number of geoms in group
    Skgroup* _grouped_geoms;                 // selected group

    bool _sketch_is_copy;                     // is this sketch a copy?
    const skeSketch& _original_sketch;       // if so, the original

    skeMapping* map;                         // szMap = max (geoms + verts + dimensions)
    int map_size;

    // multiple profiles

    bool  _profiles_failed;                  // did a make profile attempt fail

    int _nmr_profiles;                      // nmr of profiles

    int* _nmr_geoms_in_profile;            // nmr in indexed profile
    Skprofile_segment** _geoms_in_profile;
    // all geoms which make up a 
// a connected indexed profile
    int* _is_closed_profile;                // is indexed profile closed? (int == bool)
    int* _enclosed_profile;                 // how many other profiles
                              //        enclose this one

                                              // markers for profiles which fail
    skeHeadTail* _open_vertices_in_profile;  // head & tail;

// transform

    gslPersistentMatrix _rigid_transform;              // xform matrix from sketch
                                              // coords to world coords
    gslPersistentMatrix _inverse_transform;            // inverse matrix from world
    gslMatrix _grid2sketch_transform;        // grid -> sketch
    gslPersistentMatrix _sketch2grid_transform;        // sketch -> grid

// the copy held for Undos - do not save to databse
    skeSketch* undoSketch;                   // the undo sketch

    int _viewType;                            // Normal or Axisym view

    double _timestamp;                        // timestamp


public:

    // Messaging/Database interface
    skeSketch(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_GeomClsUid;
    clsUid m_VertexClsUid;
    clsUid m_DimClsUId;
};

/* todo
OMU_xoOBJVARRAY_DECL(skeSketch, skeSketchArray);
*/

#endif  // #ifdef Sketch_h