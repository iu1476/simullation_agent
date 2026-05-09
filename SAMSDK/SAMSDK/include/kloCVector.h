/*   -*- mode: c++ -*-   */
#ifndef kloCVector_h
#define kloCVector_h

// Begin local includes
#include <kloCLoad.h>
#include <omiComplex.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kloCVectorState : public kloCLoadState
{
public:
    kloCVectorState();
    virtual kloCLoadState* Copy() const;

    virtual void Modify(const kloCLoadState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Command Strings
    static const char* c1Cmd();
    static const char* c2Cmd();
    static const char* c3Cmd();
    static const char* c1StateCmd();
    static const char* c2StateCmd();
    static const char* c3StateCmd();

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // Propagating Data members
    mdlPropDouble c1; // 64
    mdlPropDouble c2; // 96
    mdlPropDouble c3; // 128

    // DDB persistence
    kloCVectorState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

class kloCVector : public kloCLoad
{
public:
    kloCVector();
    virtual kloCLoad* Copy() const = 0;

    const kloCVectorState& ConstGetState(const QString& stepName) const;
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    virtual bool ValidInPerturbationStep(int procType, bool canUseBaseState = true) const;
    virtual bool UsesField(QString& fld) const;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);
    virtual void AssertValid() const;

    bool useComplex; // 200
    omiComplex complexC1; // 208, 52; 216, 27; 224, 28
    omiComplex complexC2; // 232, 58; 240, 30; 248, 31
    omiComplex complexC3; // 256, 64; 264, 33; 272, 34
    kloCLoad::DistribTypeEnum distribution; // 280, 70

    // DDB persistence
    kloCVector(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

protected:
    virtual bool CheckForZero(const QString& stepName) const;

private:
    clsUid m_ClsUid;
};

#endif /* kloCVector_h */