/* -*- mode: c++ -*- */
#ifndef smgRectRBO_h
#define smgRectRBO_h

//
// Includes
//

// begin local includes

#include <smgRBO.h>
#include <g3dPoint.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//

class smgRectRBO : public smgRBO
{ 
public: 
    smgRectRBO();
    smgRectRBO(const g3dPoint[2]);
    smgRectRBO(const g3dPoint&, const g3dPoint&);
    ~smgRectRBO();

    void Sketch(gdrRenderer&) const;
    void Set(const g3dPoint[2]);
    void Set(const g3dPoint&, const g3dPoint&);

private:

    g3dPoint p0; // 8, 2
    g3dPoint p1; // 24, 6
    g3dPoint p2; // 40, 10
    g3dPoint p3; // 56, 14
};

#endif  // #ifdef smgRectRBO_h