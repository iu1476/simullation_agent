#ifndef kbpCCircularProfile_h
#define kbpCCircularProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCCircularProfile
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kbpCBeamProfile.h>
#include <clsUid.h>

class kbpCCircularProfile : public kbpCBeamProfile
{
public:
    kbpCCircularProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* rCmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCCircularProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCCircularProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double r;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCCircularProfile_h
