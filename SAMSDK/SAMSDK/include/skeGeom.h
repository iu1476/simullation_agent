/* -*- mode: c++ -*- */
#ifndef skeGeom_h
#define skeGeom_h

//
// Includes
//


// Begin local includes

#include <gslPoint.h>
#include <gslVector.h>
#include <typTypeTag.h>
#include <cowMapUint2Uint.h>
#include <caxStruct.h>
#include <skeTypes.h>
#include <skeConstants.h>
#include <omuPrimEnum.h>
#include <clsUid.h>

class aioostream;
class skeSketch;
class skeSkVertex;
class geuEdgeDescriptor;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//

static const double LENTOL = 0.000001;
static const double ANGTOL = 0.00001;

// geom draw types
enum DrawType
{
    FOREGROUND,               // profile-building geom sketched by user
    BACKGROUND,               // projected reference geometry
    CONSTRUCTION,             // construction geometry
    DOOMED,                   // to-be-deleted geometry
    TEMP_CONSTRUCTION,        // temporary constructions for IP generation
    CENTERLINE_CONSTRUCTION,  // promoted construction line
    TWISTCENTER_SPOT,	  // promoted Spot for center of twist
    FOREGROUND_NEW            // same as above - no vertex re-used
};


#define skeWHITE    0
#define skeYELLOW   1
#define skeCYAN     2
#define skeMAGENTA  3
#define skeGREEN    4
#define skeBLUE     5
#define skeRED      7

typedef double Epoint[2];
typedef double Evector[2];

//
// Base class definition
//

class skeGeom
{
public:

    enum skeEnumBounded 
    {
        BoundedAtStartAndEnd,
        BoundedAtStart,
        BoundedAtEnd,
        UnBounded
    };

    friend class skeSketch;    // so only Sketch can assign id

// Constructors, Destructor

    skeGeom();
    skeGeom(const skeGeom&);
    virtual ~skeGeom();

    // Operators 

    skeGeom& operator=(const skeGeom&);
    bool operator==(const skeGeom&) const;
    bool operator!=(const skeGeom&) const;

    // Member functions

    uint GetID() const;

    virtual bool CompareGeoms(const skeGeom&) const = 0;

    // break geom into a polyline
    virtual int Discretize(                         // number of coords
        double*) const = 0;                          // ptr to coords

    int GetColor() const;                           // color index
    void SetColor(const int);
    virtual void ResetColor();

    void SetDrawType(DrawType);                       // draw type
    DrawType GetDrawType() const;

    void SetIPFlavor(skeIPFlavor ipf) { ipFlavor = ipf; }
    skeIPFlavor GetIPFlavor() const { return ipFlavor; }

    virtual int GetNmrVertices() const = 0;
    virtual int GetNmrCoords() const { return SKE_MAX_DISCRETIZE; }
    const skeSkVertex* ConstGetVertex(int i)    // 0..nmr vertices-1
        const {
        return GetVertex(i);
    }
    virtual skeSkVertex* GetVertex(int i)       // 0..nmr vertices-1
        const = 0;

    skeSkVertex* GetHandle1st() const;                 // 1st vertex
    skeSkVertex* GetHandle2nd() const;                 // 2nd vertex

    void SetHandle1st(skeSkVertex*);                   // set 1st vertex
    void SetHandle2nd(skeSkVertex*);                   // set 2nd vertex

    uint GetHandle1stID() const;                       // 1st vertex ID
    uint GetHandle2ndID() const;                       // 2nd vertex ID

    // return tangency direction at point
    virtual bool TangencyAtPoint(                  // success/failed
        const gslPoint&,                                // point
        gslVector&) const = 0;                          // tangent direction

    virtual gslPoint GetPointIn(double param)const = 0;

    virtual bool Move1stHandle(                    // success/failed
        const gslVector&) = 0;                          // relative move

    virtual bool Move2ndHandle(                    // success/failed
        const gslVector&) = 0;                          // relative move

    virtual bool MoveBothHandles(                  // success/failed
        const gslVector&) = 0;                          // relative move

    virtual bool UpdateHandles() = 0;              // success/failed

    virtual const gslPoint& Start() const = 0;          // start point
    virtual const gslPoint& End() const = 0;            // end point

    virtual void Print(aioostream&) const = 0;         // print details

    // for trim, extend & fillet
    virtual caxEDGE* ToAcisEdge(skeEnumBounded bounded =
        BoundedAtStartAndEnd) const;
    virtual bool FromAcisEdge(
        const caxEDGE*,
        skeSketch* sketch
    );

    // look for Tangent/Perpendicular point on curve
    virtual bool FindInterestingPointInZone(const gslPoint& cursorPt,
        const gslPoint& anchorPt,
        float zoneRad,
        gslPoint& ip_point,
        skeIPRules& ip_rule) const;

    // return a vertex that is unattached to other geoms
    skeSkVertex* UnhookVertex(skeSkVertex* vtx,
        skeSketch* sketch); // may be NULL implies NOP

// for p0 messaging
    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();


    const geuEdgeDescriptor* EdgeDescriptor(void) const { return _edge_descriptor; }
    void SetEdgeDescriptor(geuEdgeDescriptor* in) { _edge_descriptor = in; }
    // Variables.  MUST be declared const since they're public

protected:
    uint       _id;

private:
    int        _color;
    DrawType     _draw_type;

    skeSkVertex* _handle1st;
    skeSkVertex* _handle2nd;

    geuEdgeDescriptor* _edge_descriptor;

    // for database read/write to avoid writing pointers
    uint  _handle1stID;
    uint  _handle2ndID;

    // not databased
    skeIPFlavor ipFlavor;

public:

    // Messaging/Database interface
    skeGeom(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

typedef omuPrimEnum<DrawType, 1> skeDrawTypeConst;

#endif  // #ifdef Geom_h