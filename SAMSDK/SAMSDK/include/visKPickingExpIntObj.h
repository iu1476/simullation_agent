/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKPickingExpIntObj
// 
// Description:
//    Defines an Interface Object to support current picking expression.
//


#ifndef visKPickingExpIntObj_h
#define visKPickingExpIntObj_h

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

//
// SECTION: Class definition
//

class visKPickingExpIntObj : public omuInterfaceObj
{
public:
    // Constructors, Destructor
    visKPickingExpIntObj();

    // Used for dynamic typing.
    static const char* TypeName();

    // members
    omuPrimitive* GetPickingType() const;
    omuPrimitive* GetPickingExpression() const;
    omuPrimitive* GetPathPickingExpression() const;
    omuPrimitive* GetEdgePickingExpression() const;
    omuPrimitive* GetPicksFromOASelectionsFlag() const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const
    {
        return new visKPickingExpIntObj(*this);
    }

    virtual QString FullRepr() const;

};

#endif  // #ifdef visKPickingExpIntObj_h