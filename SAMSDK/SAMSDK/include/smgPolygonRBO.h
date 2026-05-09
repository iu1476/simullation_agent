/* -*- mode: c++ -*- */
#ifndef smgPolygonRBO_h
#define smgPolygonRBO_h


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



class smgPolygonRBO : public smgRBO
{
public:
    smgPolygonRBO();
    smgPolygonRBO(const g3dListPoint& polygon);
    ~smgPolygonRBO();

    void Sketch(gdrRenderer&) const;
    void Set(const g3dListPoint& polygon);

private:

    g3dListPoint polygon; // 8

};

#endif  // #ifdef smgPolygonRBO_h