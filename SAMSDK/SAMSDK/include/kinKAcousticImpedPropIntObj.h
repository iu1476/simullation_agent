/* -*- mode: c++ -*- */
#ifndef kinKAcousticImpedancePropIntObj_h
#define kinKAcousticImpedancePropIntObj_h

// Includes

// Begin Local Includes

#include <kinKOtherIPIntObj.h>

// Forward declarations

class kinCAcousticImpedanceProp;

// Contact property interface object class definition

class kinKAcousticImpedancePropIntObj: public kinKOtherIPIntObj
{
public:

    kinKAcousticImpedancePropIntObj(const kinKInteractionPropertyShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods

    omuPrimitive* SetParameters(omuArguments&);

    // Members

    omuPrimitive* GetTableType() const;
    omuPrimitive* GetFrequencyDependency() const;
    omuPrimitive* GetTable() const;

private:

    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif
