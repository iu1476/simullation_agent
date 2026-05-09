/* -*- mode: c++ -*- */
#ifndef kcoKDAATieIntObj_h
#define kcoKDAATieIntObj_h

//
// Name: kcoKDAATieIntObj.h
//
// Description:  Tied contact interface objects.
//

// Includes

// Forward declarations

// Begin Local Includes

#include <kcoKConstraintIntObj.h>
#include <kcoCDAATie.h>


class kcoKDAATieIntObj: public kcoKConstraintIntObj
{
  public:

    kcoKDAATieIntObj(const kcoKConstraintShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods

    omuPrimitive* SwapSurfaces(omuArguments&);
    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members

    omuPrimitive* GetSlave() const;
    omuPrimitive* GetMaster() const;


  private:

    void SetTieMethodsMembers();

    static omuInterfaceObj::methodTable tiedMethods[];
    static omuInterfaceObj::memberTable tiedMembers[];
};

#endif  // #ifdef kcoKDAATieIntObj_h
