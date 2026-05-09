/*   -*- mode: c++ -*-   */
#ifndef kloCScalar_h
#define kloCScalar_h

// Begin local includes
#include <kloCLoad.h>
#include <omiComplex.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kloCScalarState : public kloCLoadState
{
public:
    kloCScalarState();
    virtual kloCLoadState* Copy() const;

    virtual void Modify(const kloCLoadState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    // Propagating Data members
    mdlPropDouble magnitude;

    // DDB persistence
    kloCScalarState(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};

class kloCScalar : public kloCLoad
{
public:
    kloCScalar();
    ~kloCScalar() {};

    virtual kloCLoad* Copy() const = 0;

    // If procedure-dependent members do not apply to the
    // given procedure type, mark them as unused
    virtual void ChangeProcedureType(typTypeTag procType);
    const kloCScalarState& ConstGetState(const QString& stepName) const;
    virtual bool UsesField(QString& fieldNameInUse) const;

    // Command Strings
    static const char* magnitudeCmd();
    static const char* magnitudeStateCmd();

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    virtual void AssertValid() const;

    // Non-propagating data members
    bool useComplex;
    omiComplex complexMagnitude;
    DistribTypeEnum distType;

    // DDB persistence
    kloCScalar(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

protected:
    virtual bool CheckForZero(const QString& stepName) const;

private:
    clsUid m_ClsUid;
};

#endif /* kloCScalar_h */