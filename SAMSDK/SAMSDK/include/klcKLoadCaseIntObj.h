/* -*- mode: c++ -*- */
#ifndef klcKLoadCaseIntObj_h
#define klcKLoadCaseIntObj_h

// Includes

// Begin local includes 

#include <klcCLoadCase.h>
#include <omuMemberIntObj.h>
#include <klcKLoadCaseShortcut.h>

// Class definition

class klcKLoadCaseIntObj : public omuMemberIntObj
{
public:

    klcKLoadCaseIntObj(const klcKLoadCaseShortcut&);
    ~klcKLoadCaseIntObj();
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;


    //  Members
    omuPrimitive* GetBoundaryConditions() const;
    omuPrimitive* GetFields() const;
    omuPrimitive* GetLoads() const;
    omuPrimitive* GetIncludeActiveBaseStateBC() const;
    omuPrimitive* GetSuppress() const;

    // Method functions
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* Suppress();
    omuPrimitive* Resume();

    const klcKLoadCaseShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }

    static const char* TypeName();

    void AssertValidInStep(const klcCLoadCase&, const QString&, basNewModelShortcut) const;
    void UpdateTimeStamp(basMdb&);

protected:

    // Data members

    klcKLoadCaseShortcut shortcut;

    static omuInterfaceObj::methodTable methods[4];
    static omuInterfaceObj::memberTable members[5];
};

#endif