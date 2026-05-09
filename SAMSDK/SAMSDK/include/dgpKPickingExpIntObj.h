/* -*- mode: c++ -*- */
#ifndef dgpKPickingExpIntObj_h
#define dgpKPickingExpIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Forward Declarations
//
class omu_Primitive;

//
// SECTION: Class definition
//

class dgpKPickingExpIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor
    dgpKPickingExpIntObj();

    // Used for dynamic typing.
    static const char* TypeName();

    // members
    omuPrimitive* GetPickingExpression() const;
    omuPrimitive* GetPickingType() const;
    omuPrimitive* GetPicksFromOASelectionsFlag() const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const
    {
        return new dgpKPickingExpIntObj(*this);
    }

    virtual QString FullRepr() const;

};

#endif  // #ifdef dgpKPickingExpIntObj_h