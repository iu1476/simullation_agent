/* -*- mode: c++ -*- */
#ifndef skcConstructionLine_h
#define skcConstructionLine_h

// Includes
//

// Begin local includes

#include <skcGeom.h>
#include <gslPoint.h>
#include <gslPersistentVector.h>
#include <gslMatrix.h>
#include <typTypeTag.h>


class bioOfilter;
class bioIfilter;
class pntPrettyPrint;
class skcSketch;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

//
// Constants
//

//
// Class definition
//

class skcConstructionLine : public skcGeom
{
public:
    // so only Sketch can assign id
    friend class skcSketch;
    
    // Constructors, Destructor
    skcConstructionLine();
    skcConstructionLine(const gslPoint& pt1, const gslPoint& pt2);
    skcConstructionLine(const skcConstructionLine&);

    ~skcConstructionLine();
    virtual skcGeom* Copy()const;

    virtual bool IsWelldefined()const;
    virtual bool IsOverdefined()const;
    virtual double Length()const { return -1; }
    virtual bool IsStraight()const { return true; }
    virtual bool IsPointWithin(const gslPoint& ptWithin)const;
    virtual int GetNumVertices()const;
    virtual skcVertex* GetVertex(int i);
    virtual const skcVertex* ConstGetVertex(int i)const;
    virtual void SetVertex(int i, skcVertex*);

    const gslPoint& GetPoint1()const { return _point1; }
    const gslPoint& GetPoint2()const { return _point2; }

    void SetData(const gslPoint& pnt1, const gslPoint& pnt2);

    bool IsCenterLine()const { return _is_center_line; }
    void SetCenterLine(bool tf) { _is_center_line = tf; }


    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew) { };

    // Operators 

    skcConstructionLine& operator=(const skcConstructionLine&);
    bool operator==(const skcConstructionLine&) const;
    bool operator!=(const skcConstructionLine&) const;

    // Member functions

    // Inquiry functions
    virtual const gslVector& Direction() const;

    virtual int GetNmrDiscretizationPoints()const;

    /// break geom into a polyline
    // number of coords
    // ptr to coords
    virtual int Discretize(double*, const skcSketch* sk)const;

    virtual gslPoint GetPointOn()const;
    virtual bool TangentAtPoint(const gslPoint& atPoint, gslVector& tangent)const;
    virtual skcVertex* GetClosestVertex(const gslPoint& pnt) { return 0; }


    virtual caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const;
    virtual bool FromAcisEdge(const caxEDGE*, skcSketch* sketch);

    bool IsZeroLength() const { return false; }


    void Transform(const gslMatrix& transMat);
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcConstructionLine(const clsReadVisitor& rv);

private:
    gslPoint _point1; // 80
    gslPoint _point2; // 120
    gslPersistentVector _direction; // 160
    clsUid m_ClsUid; // 200
    bool _is_center_line; // 208
};

#endif  // #ifdef skcConstructionLine_h