/* -*- mode: c++ -*- */
#ifndef bmgQuadShapeDrawFuncs_h
#define bmgQuadShapeDrawFuncs_h

//
// Begin local includes
//


//
// SECTION: Forward declarations
//
class bmgShape;


//
// SECTION: Class definition
//

class bmgQuadShapeDrawFuncs
{

public:
    bmgQuadShapeDrawFuncs();
    ~bmgQuadShapeDrawFuncs();

    void SetShapeData(bmgShape& shape);
};


#endif // #ifndef bmgQuadShapeDrawFuncs_h