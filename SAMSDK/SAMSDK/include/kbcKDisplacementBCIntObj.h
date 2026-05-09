/* -*- mode: c++ -*- */
#ifndef kbcKDisplacementBCIntObj_h
#define kbcKDisplacementBCIntObj_h

// Begin Local Includes
#include <kbcKBCIntObj.h>
#include <kbcCDisplacementBC.h>

class kbcKDisplacementBCStateIntObj : public kbcKBCStateIntObj
{
public:
    kbcKDisplacementBCStateIntObj(
        const kbcKBCShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;

    // Members
    omuPrimitive* GetU1() const;
    omuPrimitive* GetU2() const;
    omuPrimitive* GetU3() const;
    omuPrimitive* GetUR1() const;
    omuPrimitive* GetUR2() const;
    omuPrimitive* GetUR3() const;
    omuPrimitive* GetU1State() const;
    omuPrimitive* GetU2State() const;
    omuPrimitive* GetU3State() const;
    omuPrimitive* GetUR1State() const;
    omuPrimitive* GetUR2State() const;
    omuPrimitive* GetUR3State() const;
    omuPrimitive* GetBuckleCase() const;

    static const char* TypeName(void)
    {
        return kbcCDisplacementBCState::pythonTypeName();
    }

private:
    void SetStateMethodsMembers();
    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

class kbcKDisplacementBCIntObj : public kbcKBCIntObj
{
public:
    kbcKDisplacementBCIntObj(const kbcKBCShortcut&);
    virtual omuPrimitive* Copy() const;

    // Methods
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);

    // Members
    omuPrimitive* GetFixed() const;

    // add field in
    static const char* TypeName(void)
    {
        return kbcCDisplacementBC::constructorCmd();
    }

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kbcKDisplacementBCIntObj_h