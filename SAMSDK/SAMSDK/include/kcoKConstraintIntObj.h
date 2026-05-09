/* -*- mode: c++ -*- */
#ifndef kcoKConstraintIntObj_h
#define kcoKConstraintIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kcoKConstraintIntObj.h
//
// Description:  Constraint interface object.
//

// Includes

// Begin Local Includes

#include <kcoKConstraintShortcut.h>
#include <omuMemberIntObj.h>
#include <rgnCRegionList.h>
#include <dtmCDatumRef.h>

// Forward declarations 

class kcoCConstraint;

// Class definition

class kcoKConstraintIntObj : public omuMemberIntObj
{
public:

    kcoKConstraintIntObj(const kcoKConstraintShortcut&);
    virtual ~kcoKConstraintIntObj();
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static const char* TypeName();

    // method functions
    omuPrimitive* Suppress();
    omuPrimitive* Resume();

    // member functions
    omuPrimitive* GetSuppress() const;

    // Query

    const kcoKConstraintShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

protected:

    void DeleteDanglingRegions(basMdb&, const rgnCRegionList&);

    // Data members

    kcoKConstraintShortcut shortcut;

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kcoKConstraintIntObj_h