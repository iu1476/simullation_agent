/* -*- mode: c++ -*- */
#ifndef kefKSpringToGround_h
#define kefKSpringToGround_h

///////////////////////////////////////////////////////////////////////////////
// Name: kefKSpringToGround.h
// Description:  PointMassInertia interface objects.

// Includes
// Forward declarations
// Begin Local Includes
#include <kefKSpringIntObj.h>

class kefKSpringToGroundIntObj : public kefKSpringIntObj
{
public:
    kefKSpringToGroundIntObj(const kefKSpringShortcut&, const ftrPrimaryObjShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char* TypeName();
	virtual omuPrimWrapper* ConstGetWrapper() const;

    // Methods
    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members
    omuPrimitive* GetRegion() const;
    omuPrimitive* GetDof1() const;

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};
#endif  // #ifdef kefKSpringToGround_h