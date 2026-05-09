#ifndef kbpCBoxProfile_h
#define kbpCBoxProfile_h
///////////////////////////////////////////////////////////////////////////////
// kbpCBoxProfile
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

class kbpCBoxProfile : public kbpCBeamProfile
{
public:
    kbpCBoxProfile();
    // Methods
    virtual void AssertValid() const;
    virtual int NumTempPoints(bool threeD) const;

    // Default methods
    static inline double t2Def();
    static inline double t3Def();
    static inline double t4Def();
    // command string methods
    static const char* aCmd();
    static const char* bCmd();
    static const char* uniformThicknessCmd();
    static const char* t1Cmd();
    static const char* t2Cmd();
    static const char* t3Cmd();
    static const char* t4Cmd();
    static const char* constructorCmd();

    virtual kbpCBeamProfile* Copy() const;


    // ODB database interface
    kbpCBoxProfile(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    kbpCBoxProfile* DeepCopy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    double a;
    double b;
    bool uniformThickness;
    double t1;
    double t2;
    double t3;
    double t4;

private:
    clsUid m_ClsUid; // ODB database id

};

// Default methods implementation
inline double
kbpCBoxProfile::t2Def()
{
    return 0;
}

inline double
kbpCBoxProfile::t3Def()
{
    return 0;
}

inline double
kbpCBoxProfile::t4Def()
{
    return 0;
}

#endif // kbpCBoxProfile_h
