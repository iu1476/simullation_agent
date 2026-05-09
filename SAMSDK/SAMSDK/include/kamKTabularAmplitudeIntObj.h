#ifndef kamKTabularAmplitudeIntObj_h
#define kamKTabularAmplitudeIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kamKTabularAmplitudeIntObj
//

// Begin local includes
#include <kamKAmplitudeIntObj.h>
#include <kamCTabular.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kamKTabularAmplitudeIntObj : public kamKAmplitudeIntObj
{
public:
    kamKTabularAmplitudeIntObj(const kamKAmplitudeShortcut& shortcut);
    virtual ~kamKTabularAmplitudeIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* BaselineCorrection(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetSmooth() const;
    omuPrimitive* GetData() const;
    omuPrimitive* GetBaselineCorrection() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    static kamCTabular* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:

private:
    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kamKTabularAmplitudeIntObj_h