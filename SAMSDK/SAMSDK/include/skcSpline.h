/* -*- mode: c++ -*- */
#ifndef skcSpline_h
#define skcSpline_h

// Includes
//

// Begin local includes

#include <omitypes.h>
#include <skcGeom.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <gslMatrix.h>
#include <typTypeTag.h>
#include <clsxpListInt.h>
#include <omuVarrayPtr.h>

#include <caxStruct.h>
#include <clsxp1DArrayListDouble.h>

class skcSketch;


//
// Constants
//

//
// Class definition for an interpolated spline
//

class skcSpline : public skcGeom
{
public:
    friend class skcSketch;    // so only Sketch can assign id

    // Constructors, Destructor

    skcSpline(skcVertex** vtx, int num_points);
    skcSpline();
    skcSpline(const skcSpline&);
    virtual ~skcSpline();
    virtual skcGeom* Copy()const;

    virtual bool IsWelldefined()const;
    virtual bool IsOverdefined()const;
    virtual bool IsPointWithin(const gslPoint& ptWithin)const;
    virtual int Compare(const skcGeom& geom)const;

    virtual int GetNumVertices()const;
    virtual skcVertex* GetVertex(int i);
    virtual const skcVertex* ConstGetVertex(int i)const;
    virtual void SetVertex(int i, skcVertex*);

    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew);

    // Operators 

    skcSpline& operator=(const skcSpline&);
    bool operator==(const skcSpline&) const;
    bool operator!=(const skcSpline&) const;

    // Member functions


    virtual bool UpdateSpline();
    virtual double Length() const;

    /// break geom into a polyline
    // number of coords
    // ptr to coords
    virtual int Discretize(double*, const skcSketch*)const;

    virtual double GetSmallestApproxSize()const;
    virtual gslPoint GetPointOn()const;
    virtual bool TangentAtPoint(const gslPoint& atPoint, gslVector& tangent)const;

    virtual skcVertex* GetClosestVertex(const gslPoint& pnt);

    virtual int GetNmrDiscretizationPoints()const;

    virtual caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const;
    virtual void SetAcisEdge(caxEDGE* in_edge);

    virtual bool  FromAcisEdge(const caxEDGE*, skcSketch* sketch);

    bool IsZeroLength() const;

    virtual void Transform(const gslMatrix& transMat);
    virtual void RecreateDcmData(skcSketch& sketch);


    virtual double GetNearParameter(const gslPoint& in) const;
    bool IsPeriodic() const;
    void CreateDiscreteRep();
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    bool CreateInterpolatedSplineFromAcis();
    bool CreateSplineFromControlPoints();

    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcSpline(const clsReadVisitor& rv);//new constructor for database
    //interface

protected:
    // void CreateDiscreteRep();
    clsxpListInt _vertexIds; // 80
    omuVarrayPtr _vertices; // 120
    caxEDGE _edge; // 152, 19
    mutable caxPointArray _caxpoints; // 160
    gslArrayPoint _control_points; // 176
    clsxp1DArrayListDouble _knots; // 224
    clsxp1DArrayListDouble _weights; // 272
    int _degree; // 320, 80
    bool _is_periodic; // 324
private:
    clsUid m_ClsUid;
};

#endif  // #ifdef skcSpline_h