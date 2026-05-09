/*   -*- mode: c++ -*-   */
#ifndef kbcCEulerianBC_h
#define kbcCEulerianBC_h

// Includes


// Begin local includes
#include <kbcCBC.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class kbcCEulerianBCState;


// Class definition
class kbcCEulerianBC : public kbcCBC
{
public:

    kbcCEulerianBC();
    virtual kbcCBC* Copy() const;

    // Enums
    enum DefinitionEnm { INFLOW, OUTFLOW, BOTH };
    enum InflowEnm { FREE_IN, NONE, VOID_IN };
    enum OutflowEnm { ZERO_PRESSURE, FREE_OUT, NON_REFLECTING, EQUILIBRIUM };

    // Data members: None

    // Query
    virtual CategoryEnm Category() const;
    const kbcCEulerianBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString& stepName) const;
    virtual void AssertValid() const;
    virtual bool AllowedInALoadCase() const;
    virtual bool ValidInPerturbationStep(
        int step, bool canUseBaseStates = true) const;

    // Class data members
    static const char* constructorCmd();
    static const char* definitionCmd();
    static const char* definitionStateCmd();
    static const char* inflowTypeCmd();
    static const char* inflowTypeStateCmd();
    static const char* outflowTypeCmd();
    static const char* outflowTypeStateCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kbcCEulerianBC(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

OMUPRIMENUM_DECL(kbcCEulerianBC::DefinitionEnm, 1, kbcCEulrnDefinitionConst);
OMUPRIMENUM_DECL(kbcCEulerianBC::InflowEnm, 1, kbcCEulrnInflowConst);
OMUPRIMENUM_DECL(kbcCEulerianBC::OutflowEnm, 1, kbcCEulrnOutflowConst);

MDLPROP_ATTR_DECL(kbcCEulerianBC::DefinitionEnm, kbcCPropEulrnDefinition);
MDLPROP_ATTR_DECL(kbcCEulerianBC::InflowEnm, kbcCPropEulrnInflow);
MDLPROP_ATTR_DECL(kbcCEulerianBC::OutflowEnm, kbcCPropEulrnOutflow);


// Class definition
class kbcCEulerianBCState : public kbcCBCState
{
public:

    kbcCEulerianBCState();
    virtual kbcCBCState* Copy() const;

    // Data members
    kbcCPropEulrnDefinition definition;
    kbcCPropEulrnInflow     inflowType;
    kbcCPropEulrnOutflow    outflowType;

    // Services
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;

    static const char* pythonTypeName();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kbcCEulerianBCState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

#endif