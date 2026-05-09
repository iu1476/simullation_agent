#ifndef kbpCIbeamProfile_h
#define kbpCIbeamProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCIbeamProfile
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

class kbpCIbeamProfile : public kbpCBeamProfile
{
public:
    kbpCIbeamProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* lCmd();
    static const char* hCmd();
    static const char* b1Cmd();
    static const char* b2Cmd();
    static const char* t1Cmd();
    static const char* t2Cmd();
    static const char* t3Cmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCIbeamProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCIbeamProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double l;
    double h;
    double b1;
    double b2;
    double t1;
    double t2;
    double t3;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCIbeamProfile_h