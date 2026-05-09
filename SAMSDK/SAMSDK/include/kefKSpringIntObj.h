/* -*- mode: c++ -*- */
#ifndef kefKSpringIntObj_h
#define kefKSpringIntObj_h

///////////////////////////////////////////////////////////////////////////////
// Name: kefKSpringIntObj.h
// Description:  Constraint interface object.
//

// Includes

// Begin Local Includes
#include <kefKSpringShortcut.h>
#include <ftrPrimaryObjShortcut.h>
#include <omuMemberIntObj.h>
#include <rgnCRegionList.h>

// Forward declarations
class dtmCDatumRef;

// Class definition
class kefKSpringIntObj : public omuMemberIntObj
{
public:
    kefKSpringIntObj(const kefKSpringShortcut&, const ftrPrimaryObjShortcut&);
    virtual ~kefKSpringIntObj();
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // method functions
    omuPrimitive* Suppress();
    omuPrimitive* Resume();

    // member functions
    omuPrimitive* GetSpringStiffness() const;
    omuPrimitive* GetApplySpringBehavior() const;
    omuPrimitive* GetDashpotCoefficient() const;
    omuPrimitive* GetApplyDashpotBehavior() const;
    omuPrimitive* GetSupress() const;
    omuPrimitive* GetOrientation() const;
    omuPrimitive* GetSuppress() const;

    // Helper functions
    static void ReadDatumCsys(omuArguments&, basMdb&, const QString&, dtmCDatumRef&);
    static void ReadParameters(omuArguments&, kefCSpring&, const QString&);


    // Query
    const kefKSpringShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

    static const char* TypeName(void) { return kefCSpring::copyCmd(); }

protected:
    void DeleteDanglingRegions(basMdb&, const rgnCRegionList&);
    rgnCRegionList DanglingRegions(const rgnCRegionList& regions, const kefCSpringContainer& container) const;

    // Data members
    kefKSpringShortcut shortcut;
    ftrPrimaryObjShortcut poShortcut;

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kefKSpringIntObj_h