/* -*- mode: c++ -*- */
#ifndef kinKMechanicalIPIntObj_h
#define kinKMechanicalIPIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKMechanicalIPIntObj.h
//
// Description:  Mechanical interaction property interface objects.
//

// Includes

// Begin Local Includes

#include <kinKInteractionPropertyIntObj.h>

// Forward declarations 

// Mechanical IP Base Class definition

class kinKMechanicalIPIntObj: public kinKInteractionPropertyIntObj
{
  public:

    kinKMechanicalIPIntObj(const kinKInteractionPropertyShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Members

    omuPrimitive* GetType() const;

  private:

    static omuInterfaceObj::methodTable mechMethods[1];
    static omuInterfaceObj::memberTable mechMembers[2];
};

#endif  // #ifdef kinKMechanicalIPIntObj_h
