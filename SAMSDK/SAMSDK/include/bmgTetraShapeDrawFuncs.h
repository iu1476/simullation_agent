/* -*- mode: c++ -*- */
#ifndef bmgTetraShapeDrawFuncs_h
#define bmgTetraShapeDrawFuncs_h

//
// Begin local includes//


//
// SECTION: Forward declarations
//
class bmgShape;


//
// SECTION: Class definition
//

class bmgTetraShapeDrawFuncs 
{

public:
    bmgTetraShapeDrawFuncs();
    ~bmgTetraShapeDrawFuncs();

    void SetShapeData( bmgShape &shape );
};


#endif // #ifndef bmgTetraShapeDrawFuncs_h
