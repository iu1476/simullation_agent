#ifndef kamKSmoothStepAmplitudeIntObj_h
#define kamKSmoothStepAmplitudeIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kamKSmoothStepAmplitudeIntObj
//

// Begin local includes
#include <kamKAmplitudeIntObj.h>
#include <kamCSmoothStep.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kamKSmoothStepAmplitudeIntObj : public kamKAmplitudeIntObj
{
public:
    kamKSmoothStepAmplitudeIntObj( const kamKAmplitudeShortcut& shortcut );
    virtual ~kamKSmoothStepAmplitudeIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetData() const;

    static const char* TypeName();
    static kamCSmoothStep* ConstructObject( omuArguments& args, QString& name, bool usename = false );

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kamKSmoothStepAmplitudeIntObj_h
