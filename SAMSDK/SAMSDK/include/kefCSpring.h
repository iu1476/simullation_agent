/*   -*- mode: c++ -*-   */
#ifndef kefCSpring_h
#define kefCSpring_h

// Includes
// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes
#include <dtmCDatumRef.h>
#include <cowArrayCOW.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <rgnCRegionList.h>

// Class definition
class kefCSpring
{
public:
    kefCSpring();
    virtual kefCSpring* Copy() const = 0;

    // Methods
    void Suppress();
    void Resume();

    bool IsSuppressed() const { return suppress; }

    // Services
    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const = 0;
    virtual void SetRegions(const rgnCRegionList& regions) = 0;

    // Data members
    dtmCDatumRef csys; // 8
    int dof1, dof2; // 80,20; 84, 21
    double springStiffness, dashpotCoeff; // 88, 11; 96, 12
    bool applySpring, applyDashpot, suppress; // 104; 105; 106

    static inline int dof1Def() { return 0; }
    static inline int dof2Def() { return 0; }
    static inline double springStiffnessDef() { return 0.0; }
    static inline double dashpotCoeffDef() { return 0.0; }
    static inline bool applySpringDef() { return false; }
    static inline bool applyDashpotDef() { return false; }
    static inline bool suppressDef() { return false; }

    static const char* nameCmd();
    static const char* copyCmd();
    static const char* springDashpotsCmd();
    static const char* springDashpotsRepositoryCmd();
    static const char* allSpringDashpotsRepositoryCmd();
    static const char* setParametersCmd();
    static const char* springStiffnessCmd();
    static const char* dashpotCoefficientCmd();
    static const char* springBehaviorCmd();
    static const char* dashpotBehaviorCmd();
    static const char* orientationCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static  typTypeTag TypeId();


    // DDB persistence
    kefCSpring(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};


COWARRAYCOW2_DECL(kefCSpring, cowVirtual);

#endif  // kefCSpring_h