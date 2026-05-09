/* -*- mode: c++ -*- */
#ifndef g3dRay_h
#define g3dRay_h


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

//
// SECTION: Class definition
//

class g3dRay
{
public:

    // Default: p(0,0,0,1), direction(0,0,1)
    g3dRay()
        :   p(0.f, 0.f, 0.f, 1.f),
            dir(0.f, 0.f, 1.f) 
    {

    }

    g3dRay(const g3dRay& copy)
        :   p(copy.p),
            dir(copy.dir) 
    {

    }

    g3dRay(const g3dPoint& _p, const g3dVector& _v)
        :   p(_p),
            dir(_v) 
    {

    }

    ~g3dRay() {}

    g3dRay& operator=(const g3dRay&);
    int operator==(const g3dRay&) const;
    int operator!=(const g3dRay&) const;

    // Access
    g3dPoint& Point();
    g3dVector& Dir();
    const g3dPoint& GetPoint() const;
    const g3dVector& GetDir() const;

    // Set Methods
    g3dRay& Set(const g3dPoint&, const g3dVector&);

private:

    g3dPoint p; // 0
    g3dVector dir; // 16
};


//
// SECTION: Required inlines
//

inline g3dPoint& g3dRay::Point() { return p; }
inline g3dVector& g3dRay::Dir() { return dir; }
inline const g3dPoint& g3dRay::GetPoint() const { return p; }
inline const g3dVector& g3dRay::GetDir() const { return dir; }

#endif  // #ifdef g3dRay_h