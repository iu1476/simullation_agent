#ifndef kbpCRectangularProfile_h
#define kbpCRectangularProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCRectangularbeamProfile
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

class kbpCRectangularbeamProfile : public kbpCBeamProfile
{
public:
    kbpCRectangularbeamProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* aCmd();
    static const char* bCmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCRectangularbeamProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCRectangularbeamProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double a;
    double b;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCRectangularProfile_h
