/* -*- mode: c++ -*- */

#ifndef gslBBox_h
#define gslBBox_h

//
// Includes
//


// Begin local includes

#include <typTypeTag.h>
#include <gslTypeTable.h>
#include <gslPoint.h>
#include <g3dSphere.h>
#include <clsUid.h>

class gslMatrix;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Constants
//

//
// Class definition
//
class gslBBox
{
public:
    // Constructors, Destructor

        // We'd like to make this inline, but it is invoked by array-of-object,
        // without an initializer list.
    gslBBox();

    gslBBox(const gslPoint& l, const gslPoint& h)
    {
        _low = l; _high = h;
    }

    // needed for messaging

// Operators 

    bool operator==(const gslBBox&) const;
    bool operator!=(const gslBBox&) const;

    // Member functions
    gslPoint& Low() { return _low; }
    gslPoint& High() { return _high; }

    const gslPoint& Low() const { return _low; }
    const gslPoint& High() const { return _high; }

    void SetLow(const gslPoint& l) { _low = l; }
    void SetHigh(const gslPoint& h) { _high = h; }
    void SetLowHigh(const gslPoint& l, const gslPoint& h)
    {
        _low = l; _high = h;
    }

    double XLen() const;
    double YLen() const;
    double ZLen() const;

    double Size() const;
    gslPoint Center() const;
    gslVector Diag() const;
    g3dSphere GetExtent()const;

    void Add(const gslBBox& add);
    void Add(const gslPoint& add);
    bool ContainsPoint(const gslPoint& pnt) const;
    bool ContainsBox(const gslBBox& iBox) const;
    bool SphereContainsBox(const g3dSphere& iSphere) const;
    bool Intersect(const gslBBox& other) const;
    void Transform(const gslMatrix&);
    bool IsEmpty() const;
    void Vacate();

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId() { return TYP_TIX_gslBBox; }

    // Variables.  MUST be declared const since they're public

protected:

    gslPoint _low;
    gslPoint _high;

public:

    // Messaging/Database interface
    gslBBox(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef gslBBox_h
