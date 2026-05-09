/* -*- Mode: c++ -*- */
#ifndef kbcKBCIntObj_h
#define kbcKBCIntObj_h

// Begin Local Includes
#include <omuMemberIntObj.h>
#include <kbcKBCShortcut.h>
#include <kbcCBC.h>
#include <omiComplex.h>



// Forward declarations
class dtmCDatumRef;

// Class definition
class kbcKBCStateIntObj: public omuInterfaceObj
{
public:
    kbcKBCStateIntObj(const kbcKBCShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // member functions
    omuPrimitive* GetAmplitude()      const;
    omuPrimitive* GetAmplitudeState() const;
    omuPrimitive* GetStatus()         const;

    static const char *TypeName(void)
        { return kbcCBCState::pythonTypeName(); }

    // Helper functions
    const kbcKBCShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return bsc; }

protected:
    QString ModelName() const;
    kbcKBCShortcut shortcut; // 584, 73
    omuShortcut bsc; // 608, 76 Used for Path - set in constructor
    QString stepName; // 632, 79; 640, 80

private:
    void SetBCStateMethodsMembers();

    static omuInterfaceObj::methodTable bcStateMethods[];
    static omuInterfaceObj::memberTable bcStateMembers[];
};

class kbcKBCIntObj: public omuMemberIntObj
{
public:
    kbcKBCIntObj();
    kbcKBCIntObj(const kbcKBCShortcut&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Method functions
    omuPrimitive* Deactivate(omuArguments&);
    omuPrimitive* Move(omuArguments&);
    omuPrimitive* Reset(omuArguments&);
    omuPrimitive* Suppress();
    omuPrimitive* Resume();
    omuPrimitive* UpgradeMdb(omuArguments&);

    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);

    // member functions
    omuPrimitive* GetCategory() const;
    omuPrimitive* GetRegion()   const;
    omuPrimitive* GetDatumCsys() const;
    omuPrimitive* GetSuppress() const;
    omuPrimitive *GetDistribution() const;
    omuPrimitive *GetField() const;

    static const char *TypeName(void) { return kbcCBC::copyConstructorCmd(); }

    // Helper functions
    static void ReadDatumCsys( omuArguments&, basMdb&, const QString&,
                    dtmCDatumRef&, bool beingCreated);

	static bool ReadComplexComponent(
        omuArguments&, 
        mdlPropDouble&,
        omiComplex&, 
        const char*,
        bool readComplex,
        bool inCreatedStep
    );

    const kbcKBCShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    void SetShortcut (const kbcKBCShortcut& sc)
            { shortcut = sc; SetMemShortcut(sc); }

    // Hook Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                           kbcCBC &bc, kbcCBCState &state, bool beingCreated,
						   bool useComplex);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                           kbcCBC &bc, kbcCBCState &state,bool beingCreated,
                           const QString modelName);
    ///
    virtual void ReadRegion(omuArguments& args,const QString& modelName,
                            kbcCBC& bc);

protected:
    QString ModelName() const;
    void DeleteDanglingRegions(basMdb&, const rgnCRegionList&);

    kbcKBCShortcut shortcut;

private:
    void SetBCMethodsMembers();

    static omuInterfaceObj::methodTable bcMethods[];
    static omuInterfaceObj::memberTable bcMembers[];
};

#endif  // #ifdef kbcK_BCIntObj_h
