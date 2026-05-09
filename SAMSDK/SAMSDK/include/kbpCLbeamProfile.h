#ifndef kbpCLbeamProfile_h
#define kbpCLbeamProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCLbeamProfile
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

class kbpCLbeamProfile : public kbpCBeamProfile
{
public:
    kbpCLbeamProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    // command string methods
    static const char* aCmd();
    static const char* bCmd();
    static const char* t1Cmd();
    static const char* t2Cmd();
	static const char* offSet1Cmd();
	static const char* offSet2Cmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCLbeamProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCLbeamProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double a;
    double b;
    double t1;
    double t2;
	double offSet1;
	double offSet2;


private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
#endif // kbpCLbeamProfile_h
