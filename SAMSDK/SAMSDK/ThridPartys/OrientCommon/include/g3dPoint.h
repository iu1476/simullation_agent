/* -*- mode: c++ -*- */
#ifndef g3dPoint_h
#define g3dPoint_h

//
// SECTION: Includes
//

// begin local includes
#include <cowCOW.h>
#include <cowList.h>
#include <g3dVector.h>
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

class g3dPoint
{
    friend aioostream& operator<<(aioostream&, const g3dPoint&);
public:

    // Default x=0.0, y=0.0, z=0.0, w=1.0.
    g3dPoint()
        : x(0.f), y(0.f), z(0.f), w(1.f) {}
    g3dPoint(float _x, float _y, float _z, float _w = 1.f)
        : x(_x), y(_y), z(_z), w(_w) {}
    g3dPoint(double _x, double _y, double _z, double _w = 1.0)
        : x(_x), y(_y), z(_z), w(_w) {}
    ~g3dPoint() {}

    // The equality tests are exact matches of the coordinates. No tolerance
    // test is made.
    bool operator==(const g3dPoint&) const;
    bool operator!=(const g3dPoint& obj) const { return !operator==(obj); }

    // Access methods
    float& X();     float GetX() const;
    float& Y();     float GetY() const;
    float& Z();     float GetZ() const;
    float& W();     float GetW() const;

    // Various utilities to set the coord of the point in one call.
    // Array elements correspond as follows 0->x, 1->y, 2->z, 3->w.
    // The "SetV3" methods set w = 1.0. 
    g3dPoint& Set(float x, float y, float z, float w = 1.f);
    g3dPoint& Set(double x, double y, double z, double w = 1.0);
    g3dPoint& SetV3(const float*);
    g3dPoint& SetV3(const double*);
    g3dPoint& SetV4(const float*);
    g3dPoint& SetV4(const double*);

    // This method performs a divide by w if w != 0.0. Otherwise the object
    // is not changed.
    g3dPoint& HNormalize();

    // Operations  (NOTE: Operations with vectors impose HNormalize)
    g3dPoint operator+(const g3dVector& v) const;
    void operator+=(const g3dVector& v);
    g3dPoint operator-(const g3dVector& v) const;
    void operator-=(const g3dVector& v);
    g3dPoint operator-();

    // needed for dynamic casting and repository
    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    g3dPoint(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    float x;
    float y;
    float z;
    float w;
};

COWLIST_DECL(g3dPoint, g3dListPoint);

COWCOW_DECL(g3dPoint);

/////////////////////////////
// SECTION: Required inlines

inline float& g3dPoint::X() { return x; }
inline float& g3dPoint::Y() { return y; }
inline float& g3dPoint::Z() { return z; }
inline float& g3dPoint::W() { return w; }

inline float g3dPoint::GetX() const { return x; }
inline float g3dPoint::GetY() const { return y; }
inline float g3dPoint::GetZ() const { return z; }
inline float g3dPoint::GetW() const { return w; }

inline g3dPoint&
g3dPoint::Set(
    float xin,
    float yin,
    float zin,
    float win
)
{
    x = xin;
    y = yin;
    z = zin;
    w = win;
    return *this;
}

inline g3dPoint&
g3dPoint::Set(
    double xin,
    double yin,
    double zin,
    double win
)
{
    x = (float)xin;
    y = (float)yin;
    z = (float)zin;
    w = (float)win;
    return *this;
}

inline g3dPoint&
g3dPoint::SetV3(
    const float* v
)
{
    x = v[0];
    y = v[1];
    z = v[2];
    w = 1.0;
    return *this;
}

inline g3dPoint&
g3dPoint::SetV3(
    const double* v
)
{
    x = (float)v[0];
    y = (float)v[1];
    z = (float)v[2];
    w = 1.f;
    return *this;
}

inline g3dPoint&
g3dPoint::SetV4(
    const float* v
)
{
    x = v[0];
    y = v[1];
    z = v[2];
    w = v[3];
    return *this;
}

inline g3dPoint&
g3dPoint::SetV4(
    const double* v
)
{
    x = (float)v[0];
    y = (float)v[1];
    z = (float)v[2];
    w = (float)v[3];
    return *this;
}

inline g3dPoint&
g3dPoint::HNormalize()
{
    if (w != 0.f && w != 1.f)
    {
        float rInvW = 1.f / w;
        x *= rInvW;
        y *= rInvW;
        z *= rInvW;
        w = 1.f;
    }
    return *this;
}


inline void
g3dPoint::operator+=(const g3dVector& v)
{
    HNormalize(); x += v.GetX(); y += v.GetY(); z += v.GetZ();
}

inline g3dPoint
g3dPoint::operator+(const g3dVector& v) const
{
    g3dPoint out(*this); out += v; return out;
}

inline void
g3dPoint::operator-=(const g3dVector& v)
{
    HNormalize(); x -= v.GetX(); y -= v.GetY(); z -= v.GetZ();
}

inline g3dPoint
g3dPoint::operator-(const g3dVector& v) const
{
    g3dPoint out(*this); out -= v; return out;
}

inline g3dPoint
g3dPoint::operator-()
{
    return g3dPoint(-x, -y, -z, w);
}


#endif  // #ifdef g3d_Point_h
