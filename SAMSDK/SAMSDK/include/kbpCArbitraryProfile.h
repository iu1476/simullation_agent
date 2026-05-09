#ifndef kbpCArbitraryProfile_h
#define kbpCArbitraryProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCArbitraryProfile
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kbpCBeamProfile.h>
#include <clsxp2DArrayDouble.h>
#include <clsUid.h>

class kbpCArbitraryProfile : public kbpCBeamProfile
{
public:
    kbpCArbitraryProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* tableCmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCArbitraryProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCArbitraryProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    clsxp2DArrayDouble table;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCArbitraryProfile_h