/* -*- mode: c++ -*- */
#ifndef bmgLineShapeDrawFuncs_h
#define bmgLineShapeDrawFuncs_h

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

class bmgLineShapeDrawFuncs
{

public:
    bmgLineShapeDrawFuncs();
    ~bmgLineShapeDrawFuncs();

    void SetShapeData(bmgShape& shape);
};

#endif // #ifndef bmgLineShapeDrawFuncs_h