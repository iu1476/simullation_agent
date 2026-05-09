/* -*- mode: c++ -*- */
#ifndef skcLine_h
#define skcLine_h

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

class skcLine : public skcGeom
{
public:
    friend class skcSketch;    // so only Sketch can assign id

// Constructors, Destructor

    skcLine(skcVertex& vt1, skcVertex& vt2);
    skcLine(const skcLine&);

    ~skcLine();
    virtual skcGeom* Copy()const;

    virtual bool IsWelldefined()const;
    virtual bool IsOverdefined()const;
    virtual int Compare(const skcGeom& geom)const;
    virtual bool IsStraight()const { return true; }

    virtual int GetNumVertices()const;
    virtual skcVertex* GetVertex(int i);
    virtual const skcVertex* ConstGetVertex(int i)const;
    virtual void SetVertex(int i, skcVertex*);

    void ReplaceVertex(const skcVertex* oldVtx, skcVertex* newVtx);

    bool IsCenterLine()const { return _is_center_line; }
    void SetCenterLine(bool tf) { _is_center_line = tf; }

    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew);

    // Operators 

    skcLine& operator=(const skcLine&);
    bool operator==(const skcLine&) const;
    bool operator!=(const skcLine&) const;

    // Member functions

    // Inquiry functions
    const skcVertex* GetVertex1() const;
    const skcVertex* GetVertex2() const;
    virtual const gslVector& Direction() const;

    //Use with great care! only when gnode is not there
    void RecomputeDirection();

    virtual double Length() const;

    /// break geom into a polyline
    // number of coords
    // ptr to coords
    virtual int Discretize(double*, const skcSketch*)const;

    virtual double GetSmallestApproxSize()const;
    virtual bool IsPointWithin(const gslPoint& ptWithin)const;

    virtual gslPoint GetPointOn()const;
    virtual bool TangentAtPoint(const gslPoint& atPoint, gslVector& tangent)const;

    virtual skcVertex* GetClosestVertex(const gslPoint& pnt);

    virtual int GetNmrDiscretizationPoints()const;

    virtual caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const;
    virtual bool FromAcisEdge(const caxEDGE*, skcSketch* sketch);

    bool IsZeroLength() const;

    virtual void Transform(const gslMatrix& transMat);

    // Messaging/database interface
    skcLine(bioIfilter&);
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcLine(const clsReadVisitor& rv);//new constructor for database
                                            //interface

private:
    int _vertexId1; // 80, 20
    int _vertexId2; // 84, 21

    skcVertex* _vertex1; // 88, 11 cache for performance reasons
    skcVertex* _vertex2; // 96, 12 cache for performance reasons
    gslPersistentVector _direction; // 104, 13
    bool _is_center_line; // 152
private:
    clsUid m_ClsUid;

};

#endif  // #ifdef skcLine_h