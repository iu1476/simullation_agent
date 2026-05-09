/* -*- mode: c++ -*- */
#ifndef g3dVector_h
#define g3dVector_h

//
// SECTION: Includes
//

// begin local includes

#include <cowCOW.h>
#include <clsxo1DArrayList.h>
#include <typTypeTag.h>
#include <clsIntCOW.h>

//
// SECTION: Forward declarations
//
class aioostream;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// SECTION: Class definition
//

class g3dVector
{
    // standard vector operations are defined here.
    friend float g3dDot(const g3dVector&, const g3dVector&);
    friend float g3dTripleProduct(const g3dVector&, const g3dVector&,
        const g3dVector&);
    friend g3dVector g3dCross(const g3dVector&, const g3dVector&);
    friend g3dVector operator+(const g3dVector&, const g3dVector&);
    friend g3dVector operator-(const g3dVector&, const g3dVector&);
    friend g3dVector operator*(const g3dVector&, float);
    friend g3dVector operator*(float, const g3dVector&);
    friend g3dVector operator/(const g3dVector&, float);

public:

    // By default the vector is initialized to the Zero vector
    g3dVector()
        : x(0.f), y(0.f), z(0.f) {}
    g3dVector(float _x, float _y, float _z)
        : x(_x), y(_y), z(_z) {}
    g3dVector(double _x, double _y, double _z)
        : x(_x), y(_y), z(_z) {}
    g3dVector(const g3dVector& copy)
        : x(copy.x), y(copy.y), z(copy.z) {}
    ~g3dVector() {}

    // Equality tests are exact matches of the coordinates. No tolerance test
    // is made.
    g3dVector& operator=(const g3dVector&);
    bool operator==(const g3dVector&) const;
    bool operator!=(const g3dVector& obj) const { return !operator==(obj); }

    // vector operations
    g3dVector& operator+=(const g3dVector&);
    g3dVector& operator-=(const g3dVector&);
    g3dVector& operator*=(float);
    // WARNING: The following does NOT check the arg against 0.0
    g3dVector& operator/=(float);
    g3dVector  operator-();

    // Access
    float& X();     float GetX() const;
    float& Y();     float GetY() const;
    float& Z();     float GetZ() const;

    // Setting the components in a single call.
    // Array elements correspond as follows 0->x, 1->y, 2->z.
    g3dVector& Set(float x, float y, float z);
    g3dVector& Set(double x, double y, double z);
    g3dVector& SetV3(const float*);
    g3dVector& SetV3(const double*);

    g3dVector& SetZero();
    // These next three set the vector to the i,j,k unit vectors
    g3dVector& SetI();
    g3dVector& SetJ();
    g3dVector& SetK();

    // The length is the euclidian length. Normalize turns the vector into
    // a unit vector if the length in not 0.0. Otherwise the object is not
    // changed.
    float Length() const;
    g3dVector& Normalize();

    float AngleWith(const g3dVector& vect, bool both_normmalized) const;
    float AngleWith(const g3dVector& vect, bool both_normmalized,
        const g3dVector& dir) const;

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    g3dVector(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    void DBWrite(const clsWriteVisitor& wv) const;

private:

    float x;
    float y;
    float z;
};

CLSxo1DARRAYLIST_DECL(g3dVector, g3dListVector);

COWCOW_DECL(g3dVector);

////////////////////////////
// SECTION: required inlines


inline g3dVector&
g3dVector::operator=(
    const g3dVector& object
    )
{
    if (&object == this) {
        return *this;
    }

    x = object.x;
    y = object.y;
    z = object.z;
    return *this;
}

inline g3dVector&
g3dVector::operator+=(
    const g3dVector& object
    )
{
    x += object.x;
    y += object.y;
    z += object.z;
    return *this;
}

inline g3dVector&
g3dVector::operator-=(
    const g3dVector& object
    )
{
    x -= object.x;
    y -= object.y;
    z -= object.z;
    return *this;
}

inline g3dVector&
g3dVector::operator*=(
    float f
    )
{
    x *= f;
    y *= f;
    z *= f;
    return *this;
}

inline g3dVector&
g3dVector::operator/=(
    float f
    )
{
    // DNOTE: WARNING: does not check (f==0.0)
    float fInv = 1.f / f;
    x *= fInv;
    y *= fInv;
    z *= fInv;
    return *this;
}

inline g3dVector
g3dVector::operator-()
{
    return g3dVector(-x, -y, -z);
}


inline float& g3dVector::X() { return x; }
inline float& g3dVector::Y() { return y; }
inline float& g3dVector::Z() { return z; }

inline float g3dVector::GetX() const { return x; }
inline float g3dVector::GetY() const { return y; }
inline float g3dVector::GetZ() const { return z; }

inline g3dVector&
g3dVector::Set(
    float xin,
    float yin,
    float zin
)
{
    x = xin;
    y = yin;
    z = zin;
    return *this;
}

inline g3dVector&
g3dVector::Set(
    double xin,
    double yin,
    double zin
)
{
    x = (float)xin;
    y = (float)yin;
    z = (float)zin;
    return *this;
}

inline g3dVector&
g3dVector::SetV3(
    const float* v
)
{
    x = v[0];
    y = v[1];
    z = v[2];
    return *this;
}

inline g3dVector&
g3dVector::SetV3(
    const double* v
)
{
    x = (float)v[0];
    y = (float)v[1];
    z = (float)v[2];
    return *this;
}

inline g3dVector& g3dVector::SetZero() { x = 0.0; y = 0.0; z = 0.0; return *this; }
inline g3dVector& g3dVector::SetI() { x = 1.0; y = 0.0; z = 0.0; return *this; }
inline g3dVector& g3dVector::SetJ() { x = 0.0; y = 1.0; z = 0.0; return *this; }
inline g3dVector& g3dVector::SetK() { x = 0.0; y = 0.0; z = 1.0; return *this; }


inline float
g3dDot(
    const g3dVector& a,
    const g3dVector& b
)
{
    return (a.x * b.x + a.y * b.y + a.z * b.z);
}

#endif  // #ifdef g3d_Vector_h