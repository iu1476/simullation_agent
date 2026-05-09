/* -*- mode: c++ -*- */
#ifndef kefKInertiaIntObj_h
#define kefKInertiaIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kefKInertiaIntObj.h
//
// Description:  Constraint interface object.
//

// Includes

// Begin Local Includes

#include <kefKInertiaShortcut.h>
#include <ftrPrimaryObjShortcut.h>
#include <omuMemberIntObj.h>
#include <rgnCRegionList.h>
#include <dtmCDatumRef.h>

// Forward declarations 

class dtmCDatumRef;

// Class definition

class kefKInertiaIntObj: public omuMemberIntObj
{
public:

    kefKInertiaIntObj(const kefKInertiaShortcut&, 
                                  const ftrPrimaryObjShortcut&);
    virtual ~kefKInertiaIntObj();
    virtual omuPrimitive  *Copy () const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // method functions
    omuPrimitive* Suppress();
    omuPrimitive* Resume();

    // member functions
    omuPrimitive* GetSuppress() const;

    // Query

    const kefKInertiaShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }

    static const char *TypeName(void)
        { return kefCInertia::copyCmd(); }

protected:

    void DeleteDanglingRegions(basMdb&, const rgnCRegionList&);
    rgnCRegionList DanglingRegions(const rgnCRegionList& regions,
                                    const kefCInertiaContainer& container) const;

   // Data members

    kefKInertiaShortcut shortcut;
    ftrPrimaryObjShortcut poShortcut;

    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[2];
};

#endif  // #ifdef kefKInertiaIntObj_h
