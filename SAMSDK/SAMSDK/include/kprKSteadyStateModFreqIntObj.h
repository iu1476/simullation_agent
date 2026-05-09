#ifndef kprKSteadyStateModFreqIntObjh
#define kprKSteadyStateModFreqIntObjh

// Begin local includes
#include <kprCSteadyStateModalFrequency.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

basSHORTCUT_DECL(kprCSteadyStateModalFrequency, kprKSteadyStateModalFrequencyShortcut);
basSEQUENCE_SHORTCUT_DECL(kprCSteadyStateModalFrequencyList, kprCSteadyStateModalFrequency, kprKSteadyStateModalFrequencyInSteadyStateModalFrequencyListShortcut);

// Class definition

class kprKSteadyStateModalFrequencyIntObj : public omuInterfaceObj
{
public:

    kprKSteadyStateModalFrequencyIntObj(
        const kprKSteadyStateModalFrequencyShortcut&);
    ~kprKSteadyStateModalFrequencyIntObj();
    virtual omuPrimitive* Copy() const;

    //  Query

    omuPrimitive* GetUpper() const;
    omuPrimitive* GetLower() const;
    omuPrimitive* GetNPoints() const;
    omuPrimitive* GetBias() const;

    static const char* TypeName();

    const omuShortcut& BaseShortcut() const
    {
        return shortcut;
    }

private:

    // Data members

    kprKSteadyStateModalFrequencyShortcut shortcut;

    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[5];
};

#endif