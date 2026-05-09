/* -*- mode: c++ -*- */
#ifndef kefKNonstructuralMassIntObj_h
#define kefKNonstructuralMassIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefKNonstructuralMassIntObj.h
//
// Description:  NonstructuralMass interface objects.
//

// Includes

// Forward declarations 

// Begin Local Includes

#include <kefKInertiaIntObj.h>

///////////////////////////////////////////////////////////////////////////////

class kefKNonstructuralMassIntObj: public kefKInertiaIntObj
{
  public:

    kefKNonstructuralMassIntObj(const kefKInertiaShortcut&, 
				 const ftrPrimaryObjShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();
	virtual omuPrimWrapper* ConstGetWrapper() const;
    // Methods

    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members

    omuPrimitive* GetRegion() const;
    omuPrimitive* GetUnits() const;
    omuPrimitive* GetMagnitude() const;
    omuPrimitive* GetDistribution() const;

  private:

    void SetNonstructuralMassMethodsMembers();

    static omuInterfaceObj::methodTable nonstructuralMassMethods[];
    static omuInterfaceObj::memberTable nonstructuralMassMembers[];
};
#endif  // #ifdef kefKNonstructuralMassIntObj_h

