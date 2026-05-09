#ifndef kbpCPipeProfile_h
#define kbpCPipeProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCPipeProfile
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include

// Begin local includes
#include <kbpCBeamProfile.h>
#include <clsUid.h>

class kbpCPipeProfile : public kbpCBeamProfile
{
public:
    kbpCPipeProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* rCmd();
    static const char* tCmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCPipeProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCPipeProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double r;
    double t;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCPipeProfile_h