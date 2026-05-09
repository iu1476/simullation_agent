#ifndef kbpCTbeamProfile_h
#define kbpCTbeamProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCTbeamProfile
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

class kbpCTbeamProfile : public kbpCBeamProfile
{
public:
    kbpCTbeamProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* bCmd();
    static const char* hCmd();
    static const char* lCmd();
    static const char* tfCmd();
    static const char* twCmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCTbeamProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCTbeamProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double b;
    double h;
    double l;
    double tf;
    double tw;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCTbeamProfile_h