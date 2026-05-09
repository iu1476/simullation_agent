/*   -*- mode: c++ -*-   */
#ifndef kpfCInitialStepState_h
#define kpfCInitialStepState_h

// Includes

// Begin local includes
#include <kpfCField.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

class kpfCInitialStepState: public kpfCFieldState
{
public:

    kpfCInitialStepState();
    virtual kpfCFieldState* Copy() const;

    // Services
    virtual void Modify(const kpfCFieldState&);
    virtual void Propagate();
    virtual bool IsModified() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kpfCInitialStepState( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    virtual void NewUid();

private:
    clsUid m_ClsUid;
};


#endif /* kpfCInitialStep_h */
