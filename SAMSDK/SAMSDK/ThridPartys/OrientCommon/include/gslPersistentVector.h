// -*- Mode: C++ -*-
#ifndef gslPersistentVector_h
#define gslPersistentVector_h
// Begin local includes
#include <gslVector.h>
#include <clsUid.h>
#include <gslTypeTable.h>
#include <typTypeTag.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class gslPersistentVector : public gslVector
{
public:

    // unit vector aligned with Z-axis
    gslPersistentVector()
    {}

    // vector from 1st point to 2nd one
    gslPersistentVector(const gslPoint& a, const gslPoint& b)
        : gslVector(a, b) {}

    // vector from 3 reals
    gslPersistentVector(const double x, const double y, const double z)
        : gslVector(x, y, z) {}

    // unit normal to plane through 3 points, (0,0,0) if degenerate
    gslPersistentVector(const gslPoint& a, const gslPoint& b, const gslPoint& c)
        : gslVector(a, b, c) {}

    explicit gslPersistentVector(const gslVector& v)
        : gslVector(v) {}

    void operator = (const gslVector& v) {
        *static_cast<gslVector*>(this) = v;
    }

public: // Database interface

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId() { return TYP_TIX_gslVector; }

    gslPersistentVector(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:

    clsUid m_ClsUid;
};

#endif
