/* -*- mode: c++ -*- */
#ifndef kpfKFieldIntObj_h
#define kpfKFieldIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kpfKFieldIntObj.h
//
// Description:  Pre-defined field interface object.
//

// Includes

// Begin Local Includes

#include <omuMemberIntObj.h>
#include <kpfKFieldShortcut.h>
#include <kpfCField.h>

// Forward declarations

// Class definition
class kpfKFieldStateIntObj: public omuInterfaceObj
{
public:
    kpfKFieldStateIntObj(const kpfKFieldShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;

    virtual omuPrimWrapper* ConstGetWrapper() const;

    // No Method functions

    // member functions
    omuPrimitive* GetAmplitude()      const;
    omuPrimitive* GetAmplitudeState() const;
    omuPrimitive* GetStatus()         const;  // Return propagation status

    static const char *TypeName(void)
        { return kpfCFieldState::pythonTypeName(); }
    const omuShortcut& BaseShortcut() const { return bsc; }

protected:
    QString ModelName() const; // HACK

    kpfKFieldShortcut shortcut;
    omuShortcut bsc; // Used for Path - set in constructor
    QString stepName;

private:
    void SetFieldStateMethodsMembers();

    static omuInterfaceObj::methodTable fieldStateMethods[];
    static omuInterfaceObj::memberTable fieldStateMembers[];
};

class kpfKFieldIntObj: public omuMemberIntObj
{
public:
    kpfKFieldIntObj();
    kpfKFieldIntObj(const kpfKFieldShortcut&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // Method functions
    virtual omuPrimitive* Move(omuArguments&);
    omuPrimitive* Suppress();
    omuPrimitive* Resume();
    omuPrimitive* SetParameters(omuArguments&);
    virtual omuPrimitive* ModifyParameters(omuArguments&);
    omuPrimitive* UpgradeMdb(omuArguments&);
    omuPrimitive* ResetToInitial(omuArguments&);
    omuPrimitive* ResetToPropagated(omuArguments&);

    // member functions
    omuPrimitive* GetDistribution() const;
    omuPrimitive* GetRegion()       const;
    omuPrimitive* GetSuppress()     const;

    // Helper functions
    const kpfKFieldShortcut& Shortcut() const { return shortcut; }
    const omuShortcut &BaseShortcut() const { return shortcut; }
    void SetShortcut (const kpfKFieldShortcut& sc)
                                { shortcut = sc; SetMemShortcut(sc); }

    static const char *TypeName(void)
        { return kpfCField::copyConstructorCmd(); }

    // Hook Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kpfCField &field, kpfCFieldState &state,bool beingCreated);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kpfCField &field, kpfCFieldState &state, bool beingCreated);

    virtual bool ReadRegion(omuArguments& args, const QString& modelName,
                            kpfCField& field);

    // throws exception as needed
    virtual bool CheckValidity( const QString& modelName,
				const kpfCField& field,
				const kpfCFieldState& state,
				bool beingCreated);
    virtual void UpdateModel(   basMdb& mdb,
				const QString& modelName,
				const kpfCField& newField,
				const kpfCField* oldField = 0,  // if beingEdited
				bool unlockOnly = false);
    // This method needed to allow (more) legitimate code sharing between the
    // ModelFragment and the individual IntObj classes.
    void SetFragmentModelName(const QString &fmn) {fragmentModelName=fmn;}

protected:
    QString ModelName() const; // HACK
    kpfKFieldShortcut shortcut;

private:
    void SetFieldMethodsMembers();
    omuPrimitive* SetPropFieldParameters(omuArguments& args,
                      basMdb& mdb, kpfCField& field, kpfCFieldState& state);

    omuPrimitive* SetNonPropFieldParameters(omuArguments& args,
                         basMdb& mdb, kpfCField& field);

    static omuInterfaceObj::methodTable fieldMethods[];
    static omuInterfaceObj::memberTable fieldMembers[];
    QString fragmentModelName;
};

#endif  // #ifdef kpfKFieldIntObj_h
