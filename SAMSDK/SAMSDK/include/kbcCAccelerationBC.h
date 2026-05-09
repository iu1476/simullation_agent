/*   -*- mode: c++ -*-   */
#ifndef kbcCAccelerationBC_h
#define kbcCAccelerationBC_h

// Includes

// Begin local includes

#include <kbcCBC.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition for accelerationBC state class

class kbcCAccelerationBCState : public kbcCBCState
{
public:

    kbcCAccelerationBCState();
    virtual kbcCBCState* Copy() const;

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

    // Data members

    mdlPropDouble a1;
    mdlPropDouble a2;
    mdlPropDouble a3;
    mdlPropDouble ar1;
    mdlPropDouble ar2;
    mdlPropDouble ar3;

    // DDB persistence
    kbcCAccelerationBCState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};



// Class definition for the complete accelerationBC class

class kbcCAccelerationBC : public kbcCBC
{
public:

    kbcCAccelerationBC();
    virtual kbcCBC* Copy() const;
    virtual CategoryEnm Category() const;

    virtual bool AllowedInALoadCase() const;

    virtual void AssertValid() const;
    const kbcCAccelerationBCState& ConstGetState(const QString& stepName) const;
    virtual bool IsConditionModified(const QString& stepName) const
    {
        return ConstGetState(stepName).IsConditionModified();
    };


    static const char* constructorCmd();

    static const char* a1Cmd();
    static const char* a2Cmd();
    static const char* a3Cmd();
    static const char* ar1Cmd();
    static const char* ar2Cmd();
    static const char* ar3Cmd();
    static const char* a1StateCmd();
    static const char* a2StateCmd();
    static const char* a3StateCmd();
    static const char* ar1StateCmd();
    static const char* ar2StateCmd();
    static const char* ar3StateCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Class data members
    virtual bool ValidInPerturbationStep(int step,
        bool canUseBaseStates = true) const; // false

    // Accessors for state/procedAre/step dependant data
    mdlPropAttributeStateConst GetA1State(const QString& stepName) const,
        GetA2State(const QString& stepName) const,
        GetA3State(const QString& stepName) const,
        GetAR1State(const QString& stepName) const,
        GetAR2State(const QString& stepName) const,
        GetAR3State(const QString& stepName) const;
    // Imaginary retArns -REAL_MAX if not valid for the given step name
    double GetA1Real(const QString&) const, GetA1Imag(const QString&) const,
        GetA2Real(const QString&) const, GetA2Imag(const QString&) const,
        GetA3Real(const QString&) const, GetA3Imag(const QString&) const,
        GetAR1Real(const QString&) const, GetAR1Imag(const QString&) const,
        GetAR2Real(const QString&) const, GetAR2Imag(const QString&) const,
        GetAR3Real(const QString&) const, GetAR3Imag(const QString&) const;

    // DDB persistence
    kbcCAccelerationBC(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};


#endif /* kbcCAccelerationBC_h */