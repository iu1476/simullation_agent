/*   -*- mode: c++ -*-   */
#ifndef kbcCDisplacementBC_h
#define kbcCDisplacementBC_h

// Includes

// Begin local includes

#include <kbcCBC.h>
#include <omiComplex.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Class definition for displacementBC state class

class kbcCDisplacementBCState : public kbcCBCState
{
public:

    kbcCDisplacementBCState();
    virtual kbcCBCState* Copy() const;

    // Services
    virtual void Modify(const kbcCBCState&);
    virtual void Propagate();
    virtual void Zero();
    virtual bool IsModified() const;
    virtual bool IsConditionModified() const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static const char* pythonTypeName();

    // DDB persistence
    kbcCDisplacementBCState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

    // Data members
    mdlPropDouble u1; // 64
    mdlPropDouble u2; // 96
    mdlPropDouble u3; // 128
    mdlPropDouble ur1; // 160
    mdlPropDouble ur2; // 192
    mdlPropDouble ur3; // 224

    omiComplex cU1; // 256, 64; 264, 33; 272, 34
    omiComplex cU2; // 280, 70; 288, 36; 296, 37
    omiComplex cU3; // 304, 76; 312, 39; 320, 40
    omiComplex cUR1; // 328, 82; 336, 42; 344, 43
    omiComplex cUR2; // 352, 88; 360, 45; 368, 46
    omiComplex cUR3; // 376, 94; 384, 48; 392, 49

    kbcCBucklingCaseEnm buckleCase; // 400, 100

private:
    clsUid m_ClsUid;
};



// Class definition for the complete displacementBC class

class kbcCDisplacementBC : public kbcCBC
{
public:
    kbcCDisplacementBC();
    virtual kbcCBC* Copy() const;
    virtual CategoryEnm Category() const;

    virtual bool AllowedInFlow() const;
    virtual bool AllowedInALoadCase() const;

    void AssertValid() const;
    const kbcCDisplacementBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString& stepName) const
    {
        return ConstGetState(stepName).IsConditionModified();
    };

    // Class data members
    static const char* constructorCmd();
    static const char* u1Cmd();
    static const char* u2Cmd();
    static const char* u3Cmd();
    static const char* ur1Cmd();
    static const char* ur2Cmd();
    static const char* ur3Cmd();
    static const char* fixedCmd();
    static const char* u1StateCmd();
    static const char* u2StateCmd();
    static const char* u3StateCmd();
    static const char* ur1StateCmd();
    static const char* ur2StateCmd();
    static const char* ur3StateCmd();
    static const char* buckleCaseCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual bool ValidInPerturbationStep(int step, bool canUseBaseStates = true) const;

    // DDB persistence
    kbcCDisplacementBC(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Accessors for state/procedure/step dependant data
    mdlPropAttributeStateConst GetU1State(const QString& stepName) const,
        GetU2State(const QString& stepName) const,
        GetU3State(const QString& stepName) const,
        GetUR1State(const QString& stepName) const,
        GetUR2State(const QString& stepName) const,
        GetUR3State(const QString& stepName) const;
    // Imaginary returns -REAL_MAX if not valid for the given step name
    double GetU1Real(const QString&) const, GetU1Imag(const QString&) const,
        GetU2Real(const QString&) const, GetU2Imag(const QString&) const,
        GetU3Real(const QString&) const, GetU3Imag(const QString&) const,
        GetUR1Real(const QString&) const, GetUR1Imag(const QString&) const,
        GetUR2Real(const QString&) const, GetUR2Imag(const QString&) const,
        GetUR3Real(const QString&) const, GetUR3Imag(const QString&) const;

    // Data members
    bool fixed; // 280

private:
    clsUid m_ClsUid;
};


#endif /* kbcCDisplacementBC_h */