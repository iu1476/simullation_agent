/*   -*- mode: c++ -*-   */
#ifndef kpfCVelocity_h
#define kpfCVelocity_h

// Begin local includes
#include <kpfCField.h>
#include <clsxp1DArrayListFloat.h>

class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

class kpfCVelocity: public kpfCField
{
public:
    kpfCVelocity();

    virtual kpfCField* Copy() const;

    // Command Strings
    static const char* constructorCmd();
    static const char* velocity1Cmd();
    static const char* velocity2Cmd();
    static const char* velocity3Cmd();
    static const char* omegaCmd();
    static const char* axisBeginCmd();
    static const char* axisEndCmd();

    // Deprecated commands for initial conditions
    static const char* deprecatedConstructorCmd();
    static const char* deprecatedV1Cmd();
    static const char* deprecatedV2Cmd();
    static const char* deprecatedV3Cmd();

    // This method probably repeats the logic contained
    // in kpfCutils and should be removed.
    virtual bool ValidInPerturbationStep(int procType,
				       bool canUseBaseState = true) const;
    virtual void AssertValid() const;
    virtual bool CheckForZero() const;
    virtual bool CheckForZero(const QString& stepName) const {return false;}

    bool IsRotatingVelocity() const;
    virtual bool IsEditable( const QString &stepName ) const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Non-Propagation  data members
    double velocity1, velocity2, velocity3;
    double omega;
    clsxp1DArrayListFloat axisBegin;
    clsxp1DArrayListFloat axisEnd;
    kpfCSimpleDistribTypeEnum distType;

    // DDB persistence
    kpfCVelocity( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

    virtual bool UsesField( QString &fieldNameInUse ) const;

private:
    clsUid m_ClsUid;
};


#endif /* kpfCVelocity_h */
