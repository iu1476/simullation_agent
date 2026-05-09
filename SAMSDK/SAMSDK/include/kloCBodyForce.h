/*   -*- mode: c++ -*-   */
#ifndef kloCBodyForce_h
#define kloCBodyForce_h

// Begin local includes
#include <kloCVector.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kloCBodyForceState : public kloCVectorState
{
public:
    kloCBodyForceState();
    virtual kloCLoadState* Copy() const;

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();

    // DDB persistence
    kloCBodyForceState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

class kloCBodyForce : public kloCVector
{
public:
    kloCBodyForce();
    virtual kloCLoad* Copy() const;

    const kloCBodyForceState& ConstGetState(const QString& stepName) const;
    virtual bool AllowedInALoadCase() const;

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    static const char* constructorCmd();

    virtual void AssertValid() const;
    virtual bool UsesField(QString& fieldNameInUse) const;
    virtual bool ValidInPerturbationStep(int procType, bool canUseBaseState = true) const
    {
        return kloCVector::ValidInPerturbationStep(procType, canUseBaseState);
    }

    DistribTypeEnum distType;

    // DDB persistence
    kloCBodyForce(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

protected:
    virtual bool CheckForZero(const QString& stepName) const;

private:
    clsUid m_ClsUid;
};

#endif /* kloCBodyForce_h */