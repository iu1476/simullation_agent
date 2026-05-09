/* -*- mode: c++ -*- */
#ifndef skcEllipse_h
#define skcEllipse_h

//
// Includes
//


// Begin local includes

#include <omiTypes.h>
#include <skcGeom.h>
#include <skcVertex.h>
#include <skcArc.h>
//#include <skcConstructionLine.h>
#include <gslPersistentVector.h>
#include <typTypeTag.h>


class skcSketch;

class pntPrettyPrint;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;


//
// Constants
//

//
// Class definition
//

class skcEllipse : public skcGeom
{
public:
    friend class skcSketch;    // so only Sketch can assign id

    // Constructors, Destructor
    skcEllipse(
        skcVertex& cen,
        skcVertex& start, // major axis pt
        skcVertex& end,   // same location as start
        const gslPoint& minoraxisPt
    );

    /// constructor for elliptical arc.majorAxis should be of correct length
    /// as it represents major radius
    skcEllipse(
        skcVertex& cen,
        skcVertex& start,
        skcVertex& end,
        gslVector majorAxis,
        double radiusRatio,
        bool isclockwise
    );

    skcEllipse(const skcEllipse&);


    ~skcEllipse();

    // Operators 

    skcEllipse& operator=(const skcEllipse&);
    bool operator==(const skcEllipse&) const;
    bool operator!=(const skcEllipse&) const;

    // Member functions
    virtual skcGeom* Copy()const;
    virtual double Length() const;
    virtual double GetSmallestApproxSize()const;
    virtual bool IsPointWithin(const gslPoint& ptWithin)const;
    virtual gslPoint GetPointOn()const;
    virtual bool TangentAtPoint(const gslPoint& atPoint,
        gslVector& tang)const;
    virtual skcVertex* GetClosestVertex(const gslPoint& pnt);
    virtual int Compare(const skcGeom& geom)const;
    virtual void Regenerate();
    virtual bool IsOutOfDate()const;

    virtual void Transform(const gslMatrix& transMat);

    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew);

    // Inquiry functions
        //skcConstructionLine* MajorAxisLine(){return &_majorAxisLine;}
    double RadiusRatio(bool bconsiderLength = true) const;
    double MajorRadius()const;
    double MinorRadius()const;
    gslVector MajorAxis(bool bconsiderLength = true)const;
    gslVector MinorAxis(bool bconsiderLength = true)const;
    void SetMajorAxis(const gslVector& majorAxis);
    void SetRadiusRatio(double ratio);
    void SetClockwise(bool isClockWise);
    void SetMajorAxis(double majorRad);
    void SetMinorAxis(double minorRad);
    // break circle into a polyline
    int Discretize(                             // number of coords
        double* coords, const skcSketch* sk) const;                           // ptr to coords

    /// return approximate number of points in discretization
    virtual int GetNmrDiscretizationPoints()const;

    const skcVertex* GetCenterVertex() const;
    const skcVertex* GetStartVertex() const;
    const skcVertex* GetEndVertex() const;

    double StartAngle()const;
    double EndAngle()const;
    gslVector UnitNormal()const;
    void GetHelpPoint(double hpt[2]);

    virtual bool IsWelldefined()const;
    virtual bool IsOverdefined()const;
    bool IsClockWise()const { return _clockwise; }
    virtual bool IsClosed()const;

    virtual bool IsCenterVertex(const skcVertex* vrt) const;
    virtual int GetNumVertices()const;
    virtual skcVertex* GetVertex(int i);
    virtual const skcVertex* ConstGetVertex(int i)const;
    virtual void SetVertex(int i, skcVertex*);

    bool CalculateCaxEdge();
    bool PointContained(const gslPoint& pnt, gslPoint& pointOn) const;
    gslVector EndDirection()const;
    gslVector StartDirection()const;

    virtual const gslVector& Direction()const { return _majorAxis; }

    ///Cax interface
    caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const;
    bool FromAcisEdge(const caxEDGE*, skcSketch* sketch);

    bool IsZeroLength() const;

    // called in addition to Transform when doing a Mirror operation
    virtual void UpdateForMirror();

    // messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcEllipse(const clsReadVisitor& rv);//new constructor for database
    //interface

// Variables.  MUST be declared const since they're public

protected:

private:

    int _centerVertexId;
    int _startVertexId;
    int _endVertexId;
    skcVertex* _centerVertex;
    skcVertex* _startVertex;
    skcVertex* _endVertex;
    gslPersistentVector _majorAxis;
    gslPersistentVector _minorAxis;
    bool _clockwise;
    caxEDGE _caxEdge;
    double _startangle;
    double _endangle;
    //skcConstructionLine _majorAxisLine; ///used in the constraint for keeping start vertex at its intial location.
private:
    clsUid m_ClsUid;
};

#endif  // #ifdef Circle_h