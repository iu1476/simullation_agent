/* -*- mode: c++ -*- */
#ifndef gslStLine_h
#define gslStLine_h

//
// Includes
//


// Begin local includes


#include <gslPersistentVector.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <clsxp1DArrayListUint.h>
#include <cowCOW.h>
#include <cowMapUint2Uint.h>
#include <omuxoObjVarray.h>
#include <omuPrimEnum.h>
#include <clsIntCOW.h>
#include <clsUid.h>

class ftrFeatureList;
class gslStLine;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//
// Method types
enum gslLineMethod 
{
    gsl_FROM_PNT_VECTOR,
    gsl_FROM_EDGE,
    gsl_FROM_REVFACE,
    gsl_FROM_DATUM_AXIS,
    gsl_FROM_ELEM_EDGE,
    gsl_FROM_PNT_PNT,
    gsl_STLINE_INVALID,
    gsl_FROM_DATUM_CSYS // after invalid because of 
                        // database compatibility
};

//
// Define a COW that can be used to hold gslStLines. Since this is a base
// class it must be a cow_Virtual.
//

COWCOW2_DECL(gslStLine, cowVirtual);  // class name is gslStLineCOW

//
// Class definition
//

class gslStLine
{
public:
    // Constructors, Destructor

        // gslFROM_POINT_VECTOR method
    gslStLine(const gslPoint&, const gslVector&);

    gslStLine(const gslPoint&, const gslPoint&);

    gslStLine();			// Default added as dummy ( for Datums )

    virtual ~gslStLine();

    // Copy 
    virtual gslStLine* Copy() const;

    // Member functions

    virtual bool      Regenerate(const ftrFeatureList*);
    virtual int     OwnerFeatID() const;
    virtual void      SetOwnerFeatID(const int);
    virtual uint    GetParentInstId() const { return 0; };

    // returns a gdy_HitRecord*
    virtual void* CreateHitRecord(const ftrFeatureList* fl)const { return 0; }

    const gslVector& Direction() const;
    const gslPoint& PointOn() const;
    gslLineMethod    Method() const;

    bool PointAtDistance(double iDistance, gslPoint& oPoint) const;
    void FlipDirection();

    uint NmrParents() const { return parent_ids.Length(); }
    uint GetNthParentId(int i) const { return parent_ids.ConstGet(i); }

    double GetDistance(const gslStLine& line) const;
    double GetSignedDistance(const gslPlane& plane) const;
    double GetDistance(const gslPlane& plane) const;

    bool IsParallel(const gslStLine& line) const;
    bool IsParallel(const gslPlane& plane) const;
    bool IsSkewed(const gslStLine& line) const;

    bool IsOn(const gslStLine& line) const;
    bool IsOn(const gslPlane& plane) const;

    // Intersect with plane
    bool Intersect(const gslPlane& plane, //plane
        gslPoint& res) const; // result

// Returns FALSE if "this" and "line" are parallel
// Otherwise, "res" is a point on "this" closest to "line"
// ALWAYS returns "dist" the as minimum distance between "this" and "line"
    bool Intersect(const gslStLine& line, //line
        gslPoint& res, // result
        double& dist) const;

    /// Datums require reverse direction at some times.
    virtual gslVector DirectionForDatum() const;

    ///Direction from point
    virtual gslVector DirFromPtForStraightEdge(
        const ftrFeatureList* fl,
        const gslPoint& pnt) const {
        return _dir;
    }

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();
    bool                    IsA(typTypeTag) const;

    gslStLine* DeepCopy() const {
        return (gslStLine*)DDBDeepCopyPtr(this, DynTypeId());
    }

    // Variables.  MUST be declared const since they're public

    // Temporarily all members have been made protected. But they should
    // be actually private with methods to access. -Pramod 10/25/95
protected:

    gslPoint             _point; // 0, 0
    gslPersistentVector  _dir; // 48, 6
    gslLineMethod        _method; // 96, 24
    bool                  _flip; // 100

    bool                  _ok; // 101
    clsxp1DArrayListUint parent_ids; // 104 To store parent ids
    int	          owner_feat_id; // 152, 38

private:
    // "this" and "line" must be non-parallel
    // "res" is a point on "this" closest to "line". 
    // Returns distance from "res" to "line" which is 0e0 for 
    // true intersection and non-zero for skewed lines
    double IntersectNonParallel(
        const gslStLine& line, //line
        gslPoint& res) const; // result



public:

    // Messaging/Database interface
    static void CowDtor(clsIntCOW*);
    gslStLine(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

OMUxoOBJVARRAY_DECL(gslStLine, gslLineArray);
typedef omuPrimEnum<gslLineMethod, 1> gslLineMethodConst;




// Instantiators for Line Array

#endif  // #ifdef gslStLine_h