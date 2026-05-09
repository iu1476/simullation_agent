/*   -*- mode: c++ -*-   */
#ifndef kfdKAnalyticalFieldIntObj_h
#define kfdKAnalyticalFieldIntObj_h

// Includes

// Begin local includes

#include <kfdCAnalyticalField.h>
#include <kfdKFieldShortcut.h>
#include <kfdKFieldIntObj.h>

// Forward declarations
class omuArguments;
class bas_Mdb;

class kfdKAnalyticalFieldIntObj: public kfdKFieldIntObj
{
public:
    kfdKAnalyticalFieldIntObj();
    kfdKAnalyticalFieldIntObj(const kfdKAnalyticalFieldShortcut&);

    ~kfdKAnalyticalFieldIntObj();
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetCsys() const;
    omuPrimitive* GetDescription() const;
    omuPrimitive* GetCsysPartName() const;

    // Helper Functions
    virtual void ReadParameters(kfdCField &field, omuArguments &args, const bool inEditMode=false);

    const kfdKAnalyticalFieldShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    static const char* TypeName() { return kfdCAnalyticalField::constructorCmd(); }

protected:
    kfdKAnalyticalFieldShortcut shortcut;
};


#endif
