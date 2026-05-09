#ifndef kamKBaselineCorrectionIntObj_h
#define kamKBaselineCorrectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kamKBaselineCorrectionIntObj
//

// Begin local includes
#include <kamCBaselineCorrection.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kamCBaselineCorrection, kamKBaselineCorrectionShortcut);


class kamKBaselineCorrectionIntObj : public omuInterfaceObj
{
public:
    kamKBaselineCorrectionIntObj(const kamKBaselineCorrectionShortcut& shortcut);
    virtual ~kamKBaselineCorrectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetIntervals() const;

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kamCBaselineCorrection* ConstructObject(omuArguments& args);

protected:
    kamKBaselineCorrectionShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kamKBaselineCorrectionIntObj_h