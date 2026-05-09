/* -*- mode: c++ -*- */
#ifndef kseKCompositePlyIntObj_h
#define kseKCompositePlyIntObj_h

// Includes

// Begin Local Includes
#include <basShortcut.h>
#include <ftrPrimaryObjShortcut.h>
#include <kseKPartAttributeListShortcut.h>
#include <omuInterfaceObj.h>
#include <ptoCCompositePly.h>

// Forward declarations
class ftrCmdClient;
class basNewModel;

// Impl
class kseKCompositePlyIntObj : public omuInterfaceObj
{
public:
    kseKCompositePlyIntObj(const kseKCompositePlyShortcut&);
    virtual omuPrimitive* Copy() const;
    static const char* TypeName() { return ptoCCompositePly::constructorCmd(); }
    void ReadParameters(
        omuArguments&,
        ptoCCompositePly&,
        ftrPrimaryObjShortcut&,
        const bool& inEditMode = false
    );

    // Methods
    omuPrimitive* Suppress(omuArguments&);
    omuPrimitive* Resume(omuArguments&);

    // Member functions
    omuPrimitive* GetRegion() const;
    omuPrimitive* GetMaterial() const;
    omuPrimitive* GetPlyName() const;
    omuPrimitive* GetOrientationField() const;
    omuPrimitive* GetThicknessField() const;
    omuPrimitive* GetOrientationValue() const;
    omuPrimitive* GetThickness() const;
    omuPrimitive* GetNumIntPoints() const;
    omuPrimitive* GetSuppress() const;
    omuPrimitive* GetThicknessType() const;
    omuPrimitive* GetOrientation() const;
    omuPrimitive* GetOrientationType() const;
    omuPrimitive* GetAxis() const;
    omuPrimitive* GetAngle() const;
    omuPrimitive* GetAddlRotType() const;
    omuPrimitive* GetAddlRotField() const;

    // Query
    //cowString FullRepr() const;
    const kseKCompositePlyShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }
    virtual omuPrimWrapper* ConstGetWrapper() const;

protected:
    // Auxiliary methods
    kseKCompositePlyShortcut shortcut;
};


#endif  // #ifdef kseKCompositePlyIntObj_h