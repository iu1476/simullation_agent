/* -*- mode: c++ -*- */
#ifndef skcArc_h
#define skcArc_h

// Includes
//

// Begin local includes
#include <skcGeom.h>
#include <gslPoint.h>
#include <gslVector.h>

#include <clsUid.h>
#include <omuPrimEnum.h>

// End local includes

class bioOfilter;
class bioIfilter;
class pntPrettyPrint;
class skcSketch;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

enum skcArcType
{
    skc_CENTERSTARTEND = 0,     ///< center , start, end defined       
    skc_THREEPOINTSARC         ///< three points defined on the arc(start,mid, end)
};

typedef omuPrimEnum<skcArcType, 1> skcArcTypeConst;


class skcArc : public skcGeom
{
public:
    // so only Sketch can assign id
    friend class skcSketch;
    
    // Constructors, Destructor
    skcArc(skcVertex& start, skcVertex& end, skcVertex& vt3,
        skcArcType arctype,
        bool isAntiClockwise = true);

    skcArc(const skcArc&);
    ~skcArc();
    virtual skcGeom* Copy()const;
    virtual double Length()const;
    virtual double GetSmallestApproxSize()const;
    virtual bool IsPointWithin(const gslPoint& ptWithin)const;
    virtual gslPoint GetPointOn()const;
    virtual bool TangentAtPoint(const gslPoint& atPoint,
        gslVector& tangent)const;

    virtual skcVertex* GetClosestVertex(const gslPoint& pnt);

    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew);

    virtual int Compare(const skcGeom& geom)const;

    // Operators 

    skcArc& operator=(const skcArc&);
    bool operator==(const skcArc&) const;
    bool operator!=(const skcArc&) const;

    // Member functions
    void GetPointOnArcBtwStartAndEnd(gslPoint& ptOnArc, double& leaderAng, bool useMidPt = false)const;
    // Inquiry functions
    const skcVertex* GetVertex1() const;//start vertex
    const skcVertex* GetVertex2() const; //end vertex
    const skcVertex* GetVertex3() const; //center vertex
    skcArcType GetArcType() const;
    bool IsClockWise()const;
    gslPoint Center() const;
    double Radius() const;
    double GetSubtendedAngle() const; // angle in radians

    // sets the clockwise/anticlockwise flag so that
    // the angle subtended by arc is less than 180 degrees
    void MakeMinor();

    virtual bool IsWelldefined()const;
    virtual bool IsOverdefined()const;

    virtual bool IsCenterVertex(const skcVertex* vrt) const;
    virtual int GetNumVertices()const;
    virtual skcVertex* GetVertex(int i);
    virtual const skcVertex* ConstGetVertex(int i)const;
    virtual void SetVertex(int i, skcVertex*);

    /// break geom into a polyline
    // number of coords
    // ptr to coords
    virtual int Discretize(double*, const skcSketch*) const;
    virtual int GetNmrDiscretizationPoints()const;

    virtual caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const;
    virtual bool FromAcisEdge(const caxEDGE*, skcSketch* sketch);

    bool IsZeroLength() const;

    // called in addition to Transform when doing a Mirror operation
    virtual void UpdateForMirror();

    static gslPoint GetCenterUsingTwoPointsAndTangent(const gslPoint& sp,
        const gslPoint& ep,
        const gslVector& u,
        bool& isAntiClockwise);
    static gslPoint GetEndPointUsingCenterAndStart(const gslPoint& cp,
        const gslPoint& sp,
        const gslPoint& tmpendPt);


    // double Length() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();



    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcArc(const clsReadVisitor& rv); //new constructor for database
                                            //interface

private:
    int _vertexId1; // 80, 20
    int _vertexId2; // 84, 21
    int _vertexId3; // 88, 22
    bool _isAntiClockwise; // 92 true is anti clockwise from 1 to 2 , false clockwise

    skcVertex* _vertex1; // 96, 12 cache for performance reasons
    skcVertex* _vertex2; // 104, 13 cache for performance reasons
    skcVertex* _vertex3; // 112, 14 cache for performance reasons
    skcArcType _arctype; // 120, 30

private:
    clsUid    m_ClsUid;
};

#endif