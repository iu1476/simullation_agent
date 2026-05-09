/* -*- mode: c++ -*- */
#ifndef kloKLoadIntObj_h
#define kloKLoadIntObj_h

// Includes
// Begin Local Includes
#include <omuMemberIntObj.h>
#include <kloCLoad.h>
#include <kloKLoadShortcut.h>

// Forward declarations

// Class definition
class kloKLoadStateIntObj : public omuInterfaceObj
{
public:
    kloKLoadStateIntObj(const kloKLoadShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // member functions
    omuPrimitive* GetAmplitude()      const;
    omuPrimitive* GetAmplitudeState() const;
    omuPrimitive* GetStatus()         const;  // Return propagation status

    static const char* TypeName(void)
    {
        return kloCLoadState::pythonTypeName();
    }

    const omuShortcut& BaseShortcut() const { return bsc; }

protected:
    QString ModelName() const; // HACK

    kloKLoadShortcut shortcut;
    omuShortcut bsc; // Used for Path - set in constructor
    QString stepName;

    static omuInterfaceObj::methodTable emptyStateMethods[];
    static omuInterfaceObj::memberTable emptyStateMembers[];

private:
    void SetLoadStateMethodsMembers();

    static omuInterfaceObj::methodTable loadStateMethods[];
    static omuInterfaceObj::memberTable loadStateMembers[];
};

class kloKLoadIntObj : public omuMemberIntObj
{
public:
    kloKLoadIntObj();
    kloKLoadIntObj(const kloKLoadShortcut&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Method functions
    omuPrimitive* Deactivate(omuArguments&);
    omuPrimitive* Move(omuArguments&);
    omuPrimitive* Reset(omuArguments&);
    omuPrimitive* Suppress();
    omuPrimitive* Resume();
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);
    omuPrimitive* UpgradeMdb(omuArguments&);

    // member functions
    omuPrimitive* GetRegion()   const;
    omuPrimitive* GetSuppress() const;
    omuPrimitive* GetField() const;

    // Helper functions
    const kloKLoadShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }
    void SetShortcut(const kloKLoadShortcut& sc)
    {
        shortcut = sc; SetMemShortcut(sc);
    }

    static const char* TypeName(void)
    {
        return kloCLoad::copyConstructorCmd();
    }

    // Hook Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments& args,
        kloCLoad& load, kloCLoadState& state, bool beingCreated);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments& args,
        kloCLoad& load, kloCLoadState& state, bool beingCreated, const QString& modName);
    virtual void ReadRegion(omuArguments& args, const QString& modelName,
        kloCLoad& load);
    virtual void ReadDatums(omuArguments& args, const QString& modelName,
        kloCLoad& load);

    virtual void CheckLoad(const kloCLoad&, QString&, const QString& modName);
    virtual void KernelAssertValid(basNewModelShortcut, const kloCLoad&);

    static bool ReadComplexComponent(omuArguments&, mdlPropDouble&,
        omiComplex&, const char*&, bool);



protected:
    QString ModelName() const;
    kloKLoadShortcut shortcut;

    static omuInterfaceObj::methodTable emptyMethods[];
    static omuInterfaceObj::memberTable emptyMembers[];

private:
    void SetLoadMethodsMembers();
    static omuInterfaceObj::methodTable loadMethods[];
    static omuInterfaceObj::memberTable loadMembers[];
};

#endif  // #ifdef kloKLoadIntObj_h
