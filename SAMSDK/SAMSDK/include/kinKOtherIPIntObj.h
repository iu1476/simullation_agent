/* -*- mode: c++ -*- */
#ifndef kinKOtherIPIntObj_h
#define kinKOtherIPIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kinKOtherIPIntObj.h
//
// Description:  Other interaction property interface objects.
//

// Includes

// Begin Local Includes

#include <kinKInteractionPropertyIntObj.h>

// Forward declarations 

// Other IP Base Class definition

class kinKOtherIPIntObj: public kinKInteractionPropertyIntObj
{
public:

    kinKOtherIPIntObj(const kinKInteractionPropertyShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Members

    omuPrimitive* GetType() const;

private:

    static omuInterfaceObj::methodTable mechMethods[1];
    static omuInterfaceObj::memberTable mechMembers[2];
};

#endif
