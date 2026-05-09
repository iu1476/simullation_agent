/* -*- mode: c++ -*- */
#ifndef kseKBeamOrientationIntObj_h
#define kseKBeamOrientationIntObj_h

// Includes
// Begin Local Includes
#include <ftrPrimaryObjShortcut.h>
#include <kseKPartAttributeListShortcut.h>
#include <omuInterfaceObj.h>
#include <ptoCBeamOrientation.h>

// Forward declarations
class rgnKSetIntObj;

class kseKBeamOrientationIntObj: public omuInterfaceObj
{
public:
    kseKBeamOrientationIntObj(const kseKPartAttributeShortcut &,
                          const ftrPrimaryObjShortcut &);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    omuPrimitive* SetValues(omuArguments& args);

    omuPrimitive* GetRegion() const;
    omuPrimitive* GetMethod() const;
    omuPrimitive* GetNormal() const;

    static const char* TypeName();

protected:
    kseKPartAttributeShortcut m_shortcut;
    ftrPrimaryObjShortcut m_primaryObjectShortcut;

};

#endif  // #ifdef kseKBeamOrientationIntObj_h
