/* -*- mode: c++ -*- */
#ifndef kefKTwoPointSpring_h
#define kefKTwoPointSpring_h

///////////////////////////////////////////////////////////////////////////////
// Name: kefKTwoPointSpring.h
// Description:  PointMassInertia interface objects.

// Includes
// Forward declarations
// Begin Local Includes
#include <kefKSpringIntObj.h>
#include <rgnCRegionPair.h>

class kefKTwoPointSpringIntObj : public kefKSpringIntObj
{
public:
    kefKTwoPointSpringIntObj(const kefKSpringShortcut&, const ftrPrimaryObjShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char* TypeName();
	virtual omuPrimWrapper* ConstGetWrapper() const;

    // Methods
    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members
    omuPrimitive* GetRegionPairs() const;
    omuPrimitive* GetAxis() const;
    omuPrimitive* GetDof1() const;
    omuPrimitive* GetDof2() const;

    static void FilterRegionPairs(rgnCRegionPairArray& regionPairs, const ftrPrimaryObject& po, const QString& modelName);

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};
#endif  // #ifdef kefKTwoPointSpring_h