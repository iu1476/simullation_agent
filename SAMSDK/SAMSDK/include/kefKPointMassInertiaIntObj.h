/* -*- mode: c++ -*- */
#ifndef kefKPointMassInertiaIntObj_h
#define kefKPointMassInertiaIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefKPointMassInertiaIntObj.h
//
// Description:  PointMassInertia interface objects.
//

// Includes

// Forward declarations 

// Begin Local Includes

#include <kefKInertiaIntObj.h>

///////////////////////////////////////////////////////////////////////////////

class kefKPointMassInertiaIntObj: public kefKInertiaIntObj
{
  public:

    kefKPointMassInertiaIntObj(const kefKInertiaShortcut&, 
                                const ftrPrimaryObjShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();
	virtual omuPrimWrapper* ConstGetWrapper() const;
    // Methods

    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members

    omuPrimitive* GetRegion() const;
    omuPrimitive* GetMass() const;
    omuPrimitive* GetI11() const;
    omuPrimitive* GetI22() const;
    omuPrimitive* GetI33() const;
    omuPrimitive* GetI12() const;
    omuPrimitive* GetI13() const;
    omuPrimitive* GetI23() const;
    omuPrimitive* GetCsys() const;    
    omuPrimitive* GetAlpha() const;
    omuPrimitive* GetComposite() const;

    // Helper functions
    static void ReadDatumCsys(omuArguments &,
                              basMdb &,
                              const QString &,
                              dtmCDatumRef &);

  private:

    void SetPointMassInertiaMethodsMembers();

    static omuInterfaceObj::methodTable pointMassMethods[];
    static omuInterfaceObj::memberTable pointMassMembers[];
};
#endif  // #ifdef kefKPointMassInertiaIntObj_h

