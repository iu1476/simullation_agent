#ifndef g3dSphere_h
#define g3dSphere_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// SECTION: Includes
//

// begin local includes

#include <qglobal.h>
#include <g3dPoint.h>
#include <g3dVector.h>

class g3dSphere
{
public:

    // Default: center(0,0,0,1), radius(1) - unit sphere.
    g3dSphere();
    g3dSphere(const g3dPoint& center, float radius);
    g3dSphere(const g3dVector&, float);
    g3dSphere(const g3dSphere&);
    ~g3dSphere();

    // Equality operators match floating point values exactly. No tolerance
    // is used.
    g3dSphere& operator=(const g3dSphere&);
    int operator==(const g3dSphere&) const;
    int operator!=(const g3dSphere&) const;

    // Validity test: use a negative radius value to denote "invalid".
    // (apte, 25-Nov-95)
    bool IsValid() const { return radius >= 0.0; }
    bool IsInvalid() const { return radius < 0.0; }
    void MakeInvalid() { radius = -1.0; }

    // Access
    g3dPoint& Center();
    float& Radius();
    const g3dPoint& GetCenter() const;
    float GetRadius() const;
    float X() const;
    float Y() const;
    float Z() const;
    float R() const;

    // Set Methods
    g3dSphere& Set(const g3dPoint& center, float radius);

    // Query intersection with another sphere. (apte, 30-Nov-95)
    bool Intersects(const g3dSphere&) const;

    // Query containment of a point. (apte, 17-Nov-95)
    // Use g3d_Vector instead of g3d_Point, because we need
    // 3-space coordinates.
    bool Contains(const g3dVector&) const;

    // Query containment of another sphere. (apte, 17-Nov-95)
    bool Contains(const g3dSphere&) const;

    // Addition of spheres: + operator. (apte, 17-Nov-95)
    // Makes a sphere just big enough to contain the two given spheres.
    friend g3dSphere operator+(const g3dSphere&, const g3dSphere&);

protected:

    g3dPoint  center;
    float     radius;
};


//
// SECTION: Required inlines
//

inline g3dPoint& g3dSphere::Center() { return center; }
inline float& g3dSphere::Radius() { return radius; }
inline const g3dPoint& g3dSphere::GetCenter() const { return center; }
inline float g3dSphere::GetRadius() const { return radius; }
inline float g3dSphere::X() const { return center.GetX(); }
inline float g3dSphere::Y() const { return center.GetY(); }
inline float g3dSphere::Z() const { return center.GetZ(); }
inline float g3dSphere::R() const { return radius; }


#endif  // #ifdef g3d_Sphere_h
