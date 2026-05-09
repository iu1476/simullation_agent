#ifndef kbpCGeneralizedProfile_h
#define kbpCGeneralizedProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCGeneralizedProfile
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include

// Begin local includes
#include <kbpCBeamProfile.h>
#include <clsUid.h>

class kbpCGeneralizedProfile : public kbpCBeamProfile
{
public:
    kbpCGeneralizedProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* areaCmd();
    static const char* i11Cmd();
    static const char* i12Cmd();
    static const char* i22Cmd();
    static const char* jCmd();
    static const char* gammaOCmd();
    static const char* gammaWCmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCGeneralizedProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCGeneralizedProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double area;
    double i11;
    double i12;
    double i22;
    double j;
    double gammaO;
    double gammaW;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCGeneralizedProfile_h