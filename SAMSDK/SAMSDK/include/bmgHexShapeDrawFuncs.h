/* -*- mode: c++ -*- */
#ifndef bmgHexShapeDrawFuncs_h
#define bmgHexShapeDrawFuncs_h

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

class bmgHexShapeDrawFuncs
{

public:
    bmgHexShapeDrawFuncs();
    ~bmgHexShapeDrawFuncs();

    void SetShapeData(bmgShape& shape);
};

#endif // #ifndef bmgHexShapeDrawFuncs_h