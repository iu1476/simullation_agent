#ifndef kamCSmoothStep_h
#define kamCSmoothStep_h
///////////////////////////////////////////////////////////////////////////////
// kamCSmoothStep
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kamCAmplitude.h>
#include <clsxp2DArrayDouble.h>
#include <clsUid.h>

class kamCSmoothStep : public kamCAmplitude
{
public:
    kamCSmoothStep();
    // Methods
    void AssertValid() const;

    // Default methods
    // command string methods
    static const char*  dataCmd();
    static const char*  constructorCmd();

    virtual kamCAmplitude* Copy() const;


    // ODB database interface
    kamCSmoothStep(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kamCSmoothStep* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    clsxp2DArrayDouble data;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kamCSmoothStep_h
