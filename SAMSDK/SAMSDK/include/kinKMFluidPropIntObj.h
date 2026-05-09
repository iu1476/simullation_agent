/* -*- mode: c++ -*- */
#ifndef kinKMFluidPropIntObj_h
#define kinKMFluidPropIntObj_h

// Includes

// Begin Local Includes

#include <kinKOtherIPIntObj.h>

// Forward declarations

class kinCAcousticImpedanceProp;

// Contact property interface object class definition

class kinKMFluidPropIntObj: public kinKOtherIPIntObj
{
public:

    kinKMFluidPropIntObj(const kinKInteractionPropertyShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods

    omuPrimitive* SetParameters(omuArguments&);

    // Members

    omuPrimitive* GetCoordinateSystem() const;
    omuPrimitive* GetHeight() const;
    omuPrimitive* GetDensity() const;
	omuPrimitive* GetFreeSurface() const;

private:

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[10];
};

#endif
