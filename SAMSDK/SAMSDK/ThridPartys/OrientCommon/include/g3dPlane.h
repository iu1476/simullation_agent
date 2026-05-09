/* -*- mode: c++ -*- */
#ifndef g3dPlane_h
#define g3dPlane_h

//
// SECTION: Includes
//

// begin local includes

#include <g3dPoint.h>
#include <g3dVector.h>

//
// SECTION: Forward declarations
//

class aioostream;
class g3dRay;

//
// SECTION: Class definition
//


class g3dPlane
{
public:

    // Default: p(0,0,0,1), n(0,0,1)  the xy plane
    g3dPlane()
        : p(0.f, 0.f, 0.f, 1.f),
          n(0.f, 0.f, 1.f) {}
    g3dPlane(const g3dPlane &copy)
        : p(copy.p),
          n(copy.n) {}
    g3dPlane(const g3dPoint &_p, const g3dVector &_n)
        : p(_p),
          n(_n) {}
    ~g3dPlane() {}

    g3dPlane &operator=(const g3dPlane&);
    int operator==(const g3dPlane&) const;
    int operator!=(const g3dPlane&) const;

    // Access
    g3dPoint& P();
    g3dVector& N();
    const g3dPoint& GetP() const;
    const g3dVector& GetN() const;

    // Set methods
    g3dPlane& Set(const g3dPoint&, const g3dVector&);

    // Utilities
    // WARNING: returns (0,0,0) if parallel. (no exception thrown)
    g3dPoint Project(const g3dRay&) const;

private:

    g3dPoint  p; // position
    g3dVector n; // normal

};

// SECTION: required inlines

inline g3dPoint& g3dPlane::P() { return p; }
inline g3dVector& g3dPlane::N() { return n; }
inline const g3dPoint& g3dPlane::GetP() const { return p; }
inline const g3dVector& g3dPlane::GetN() const { return n; }

#endif  // #ifdef g3dPlane_h
