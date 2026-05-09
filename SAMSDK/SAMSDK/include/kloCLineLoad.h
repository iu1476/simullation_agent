/*   -*- mode: c++ -*-   */
#ifndef kloCLineLoad_h
#define kloCLineLoad_h

// Begin local includes
#include <kloCVector.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class kloCLineLoadState: public kloCVectorState
{
public:
    kloCLineLoadState();
    virtual kloCLoadState* Copy() const;

    virtual bool IsModified() const;

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static const char* pythonTypeName();

    // these members will only keep track of whether
    // to use c1 and c3 in determining whether the load has
    // been modified
    bool useC1, useC3;

    // DDB persistence
    kloCLineLoadState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};


class kloCLineLoad: public kloCVector
{
public:
    kloCLineLoad();
    virtual kloCLoad* Copy() const;

    const kloCLineLoadState& ConstGetState(const QString& stepName) const;
    virtual bool AllowedInALoadCase() const;
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    static const char* constructorCmd();
    static const char* systemCmd();

    virtual bool UsesField( QString &fieldNameInUse ) const;
    virtual bool ValidInPerturbationStep(int procType,
                            bool canUseBaseState = true) const;

    // Non-Propagation  data members
    enum SystemTypeEnum { LOCAL, GLOBAL };

    SystemTypeEnum DefaultSystemType() const { return GLOBAL; }

    SystemTypeEnum system; // 296, 74
    DistribTypeEnum distType; // 300, 75

    // DDB persistence
    kloCLineLoad( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

protected:
    virtual bool CheckForZero( const QString &stepName ) const;
    virtual void SetStateStatusChecks();

private:
    clsUid m_ClsUid;
};

// Type symbolic constant
typedef omuPrimEnum<kloCLineLoad::SystemTypeEnum,1> kloCSystemTypeConst;

#endif /* kloCLineLoad_h */
