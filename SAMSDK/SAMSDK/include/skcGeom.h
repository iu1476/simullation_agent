/* -*- mode: c++ -*- */
#ifndef skcGeom_h
#define skcGeom_h

//
// Includes
//

// Begin local includes

#include <skcEntity.h>
#include <gslPoint.h>
#include <gslVector.h>
#include <gslStLine.h>
#include <typTypeTag.h>

#include <caxStruct.h>
#include <omiIntTableInt.h>
#include <clsIntCOW.h>

// End local includes

class bioOfilter;
class bioIfilter;
class pntPrettyPrint;
class skcSketch;
class skcVertex;
class skcConstructionLine;
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

enum skcEnumBounded
{
    BoundedAtStartAndEnd,
    BoundedAtStart,
    BoundedAtEnd,
    UnBounded
};


#define skcWHITE    0
#define skcYELLOW   1
#define skcCYAN     2
#define skcMAGENTA  3
#define skcGREEN    4
#define skcBLUE     5
#define skcRED      7

class skcGeom : public skcEntity
{
public:

    friend class skcSketch;    // so only Sketch can assign id

    // Constructors, Destructor
    skcGeom();
    skcGeom(const skcGeom&);
    virtual ~skcGeom();

    virtual skcGeom* Copy() const = 0;

    // Operators 

    skcGeom& operator=(const skcGeom&);
    bool operator==(const skcGeom&) const;
    bool operator!=(const skcGeom&) const;

    virtual bool IsWelldefined()const { return false; }
    virtual bool IsOverdefined()const { return false; }
    virtual int Compare(const skcGeom& geom)const;
    bool IsReferenceGeom() const;
    void SetReferenceGeom(gslStLine*);
    gslStLine* GetReferenceGeom();

    virtual bool IsStraight()const { return false; }
    virtual bool IsClosed()const { return false; }

    // vertex info
    virtual bool IsCenterVertex(const skcVertex* vrt) const { return false; }
    virtual int GetNumVertices()const = 0;
    virtual skcVertex* GetVertex(int i) = 0;
    virtual double Length()const = 0;
    virtual const skcVertex* ConstGetVertex(int i)const = 0;
    virtual void SetVertex(int i, skcVertex*) = 0;
    void ReplaceVertex(skcVertex* oldVtx, skcVertex* newVtx);
    bool HasVertex(int vertexId)const;
    /// gets direction if entities with direction (line, construction line, ellipse)
    virtual const gslVector& Direction()const;

    /// returns true if the status is changed from free to fixed
    bool Fix(void* dsp);
    /// returns true if the status is changed from fixed to free
    bool Unfix(void* dsp);

    virtual double GetSmallestApproxSize()const;
    virtual bool IsPointWithin(const gslPoint& ptWithin)const = 0;
    virtual gslPoint GetPointOn()const = 0;
    virtual bool TangentAtPoint(const gslPoint& atPoint,
        gslVector& tangent)const = 0;
    virtual void Regenerate();
    virtual bool IsOutOfDate()const;
    /// Recover pointers from ids, if any
    virtual void RecoverPointersFromIds(skcSketch& sketch) = 0;

    /// Update vertex ids given a map of old ids to new ids
    virtual void UpdateVertexIds(const omiIntTableInt& oldToNew) = 0;

    /// return approximate number of points in discretization
    virtual int GetNmrDiscretizationPoints()const = 0;

    /// break geom into a polyline
    // number of coords
    // ptr to coords
    virtual int Discretize(double*, const skcSketch*) const = 0;

    ///Cax interface
    virtual caxEDGE* ToAcisEdge(bool isFromOldSke, skcEnumBounded bounded = BoundedAtStartAndEnd) const = 0;
    virtual bool  FromAcisEdge(const caxEDGE*, skcSketch* sketch) = 0;

    ///Is zero length
    virtual bool IsZeroLength() const = 0;

    // called in addition to Transform when doing a Mirror operation
    virtual void UpdateForMirror() {};

    /// geometric info
    bool GetParamFromPoint(const gslPoint& approxPnt,
        bool normalized,
        double& param,
        gslPoint& exactPoint)const;

    bool GetPointFromParam(double param,
        bool normalized,
        gslPoint& point)const;

    /// Find the intersection of two geoms that lies closest to nearPt
    bool FindClosestIntersection(const skcGeom* other,
        bool withinBounds, // search within geom bounds
        const gslPoint& nearPt,
        gslPoint& closestIntersection)const;

    bool FindIntersections(const skcGeom* other,
        bool withinBounds, // search within geom bounds
        gslArrayPoint& intersectionPoints)const;

    bool FindClosestDistance(const skcGeom* other,
        gslPoint& nearPt1,
        gslPoint& nearPt2,
        double& distance)const;

    bool FindInterestingLines(const gslPoint& pnt,
        skcConstructionLine& tangent,
        skcConstructionLine& perpendicular)const;

    bool ContainsPoint(const gslPoint& pnt)const;

    virtual skcVertex* GetClosestVertex(const gslPoint& pnt) = 0;

    // for database streaming

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();


    //new database functions
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    skcGeom(const clsReadVisitor& rv);//new constructor for database
    static void CowDtor(clsIntCOW* cow);

protected:
    gslStLineCOW  _refEdge;

private:
    clsUid m_ClsUid;
};

#endif  // #ifdef Geom_h