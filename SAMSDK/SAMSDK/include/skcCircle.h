/* -*- mode: c++ -*- */
#ifndef skcCircle_h
#define skcCircle_h

//
// Includes
//


// Begin local includes
#include <skcGeom.h>
#include <skcVertex.h>
#include <skcArc.h>
#include <typTypeTag.h>


class skcSketch;
class bioOfilter;
class bioIfilter;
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

class skcCircle : public skcGeom
{
public:
    // so only Sketch can assign id
    friend class skcSketch;
    
    // Constructors, Destructor
    skcCircle(skcVertex& cen, skcVertex& start);
    skcCircle(const skcCircle&);
    ~skcCircle();

    // Operators 

    skcCircle& operator=(const skcCircle&);
    bool operator==(const skcCircle&) const;
    bool operator!=(const skcCircle&) const;

    // Member functions
    virtual skcGeom* Copy()const;

    // Inquiry functions
    double Radius() const;
    const skcVertex* GetCenterVertex() const;
    const skcVertex* GetStartVertex() const;
    double StartAngle()const;

    virtual bool IsWelldefined()const;
    virtual bool IsOverdefined()const;
    virtual double Length()const;
    virtual bool IsClosed()const { return true; }
    virtual bool IsPointWithin(const gslPoint& ptWithin)const;

    virtual bool IsCenterVertex(const skcVertex* vrt) const;
    virtual int GetNumVertices()const;
    virtual skcVertex* GetVertex(int i);
    virtual const skcVertex* ConstGetVertex(int i)const;
    virtual void SetVertex(int i, skcVertex*);

    virtual double GetSmallestApproxSize()const;
    virtual gslPoint GetPointOn()const;
    virtual bool TangentAtPoint(const gslPoint& atPoint,
        gslVector& tangent)const;

    virtual skcVertex* GetClosestVertex(const gslPoint& pnt);

    virtual void RecoverPointersFromIds(skcSketch& sketch);

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew);

    /// break geom into a polyline
    // number of coords
    // ptr to coords
    virtual int Discretize(double*, const skcSketch*) const;

    /// return approximate number of points in discretization
    virtual int GetNmrDiscretizationPoints()const;

    ///Cax interface
    caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const;
    bool FromAcisEdge(const caxEDGE*, skcSketch* sketch);

    bool IsZeroLength() const;

    // messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    //new database interface functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    //new constructor for database
    skcCircle(const clsReadVisitor& rv);

    // Variables.  MUST be declared const since they're public
protected:

private:

    int _centerVertexId; // 80, 20
    int _startVertexId;  // 84, 21
    skcVertex* _centerVertex; // 88, 11
    skcVertex* _startVertex; // 96, 12
private:
    clsUid m_ClsUid;
};

/// instantiators for class skcCircle
bioIfilter& operator>>(bioIfilter& ifilt, skcCircle*& ptr);
bioIfilter& operator>>(bioIfilter& ifilt, skcCircle& obj);
bioOfilter& operator<<(bioOfilter& ofilt, const skcCircle* ptr);
bioOfilter& operator<<(bioOfilter& ofilt, const skcCircle& obj);
pntPrettyPrint& operator<<(pntPrettyPrint& pp, const skcCircle* ptr);
pntPrettyPrint& operator<<(pntPrettyPrint& pp, const skcCircle& obj);

#endif  // #ifdef skcCircle_h