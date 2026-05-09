/*   -*- mode: c++ -*-   */
#ifndef kprCMassScaling_h
#define kprCMassScaling_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kprCMassScaling.h
//
// Description:  Mass scaling class definition.
//
// Includes

// Begin local includes
//#include <mem_AllocationOperators.h>

#include <rgnCRegion.h>
#include <typTypeTag.h>

#include <cowCOW.h>

#include <clsxo1DArrayList.h>
#include <clsUid.h>
#include <clsIntCOW.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

//class kprCMassScaling  : public mem_AllocationOperators
class kprCMassScaling
{
public:
    
    kprCMassScaling();
    kprCMassScaling* Copy() const;
    
    // Enum
    enum MassScalingObjectiveEnm { SEMI_AUTOMATIC, AUTOMATIC, REINITIALIZE, 
                          DISABLE_THROUGHOUT_STEP };
    enum MassScalingTypeEnm { UNIFORM, BELOW_MIN, SET_EQUAL_DT, ROLLING };
    enum MassScalingDirectionEnm { GLOBAL_X, GLOBAL_Y, GLOBAL_Z, GLOBAL_NONE };
    enum MassScalingModelEnm { MODEL } ;
    enum MassScalingPreviousStepEnm { PREVIOUS_STEP, ARRAY } ;
    enum MassScalingOccursEnm { AT_BEGINNING, THROUGHOUT_STEP } ;
    
    // Methods
    
    void AssertValid() const;
    bool IsVariable() const; // Whether fixed or variable mass scaling
    bool IsEqual(const kprCMassScaling&) const;

    // Data members
    MassScalingObjectiveEnm objective;
    rgnCRegion region;
    MassScalingOccursEnm occurs;
    double factor;
    double dt;
    MassScalingTypeEnm type;
    int frequency;
    int numberInterval;
    double feedRate;
    double extrudedLength;
    int crossSection;
    MassScalingDirectionEnm direction;
    
    clsUid m_ClsUid;

    // Static data members
    
    static inline MassScalingObjectiveEnm objectiveDef();
    static inline MassScalingOccursEnm occursDef();
    static inline double factorDef();
    static inline double dtDef();
    static inline MassScalingTypeEnm typeDef();
    static inline int frequencyDef();
    static inline int numberIntervalDef();
    static inline double feedRateDef();
    static inline double extrudedLengthDef();
    static inline int crossSectionDef();
    static inline MassScalingDirectionEnm directionDef();
    
    static const char* objectiveCmd();
    static const char* regionCmd();
    static const char* occursCmd();
    static const char* factorCmd();
    static const char* dtCmd();
    static const char* typeCmd();
    static const char* frequencyCmd();
    static const char* numberIntervalCmd();
    static const char* feedRateCmd();
    static const char* extrudedLengthCmd();
    static const char* crossSectionCmd();
    static const char* directionCmd();
    static const char* massScalingCmd();
    
    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public: // Database interface
    kprCMassScaling(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
};

COWCOW2_DECL(kprCMassScaling,cowVirtual);

typedef omuPrimEnum<kprCMassScaling::MassScalingObjectiveEnm,1> kprCMassScalingObjectiveConst;
typedef omuPrimEnum<kprCMassScaling::MassScalingModelEnm,1> kprCMassScalingModelConst;
typedef omuPrimEnum<kprCMassScaling::MassScalingPreviousStepEnm,1> kprCMassScalingPreviousStepConst;
typedef omuPrimEnum<kprCMassScaling::MassScalingOccursEnm,1> kprCMassScalingOccursConst;
typedef omuPrimEnum<kprCMassScaling::MassScalingTypeEnm,1> kprCMassScalingTypeConst;
typedef omuPrimEnum<kprCMassScaling::MassScalingDirectionEnm,1> kprCMassScalingDirectionConst;

CLSxo1DARRAYLIST_DECL(kprCMassScaling, kprCMassScalingList)

bool operator==(const kprCMassScaling&, const kprCMassScaling&);
bool operator!=(const kprCMassScaling&, const kprCMassScaling&);


inline kprCMassScaling::MassScalingObjectiveEnm kprCMassScaling::objectiveDef() {
    return kprCMassScaling::SEMI_AUTOMATIC;
}
inline kprCMassScaling::MassScalingOccursEnm kprCMassScaling::occursDef() {
    return kprCMassScaling::AT_BEGINNING;
}
inline double kprCMassScaling::factorDef() {
    return 0.0;
}
inline double kprCMassScaling::dtDef() {
    return 0.0;
}
inline kprCMassScaling::MassScalingTypeEnm kprCMassScaling::typeDef() {
    return kprCMassScaling::BELOW_MIN;
}
inline int kprCMassScaling::frequencyDef() {
    return 0;
}
inline int kprCMassScaling::numberIntervalDef() {
    return 0;
}
inline double kprCMassScaling::feedRateDef() {
    return 0.0;
}
inline double kprCMassScaling::extrudedLengthDef() {
    return 0.0;
}
inline int kprCMassScaling::crossSectionDef() {
    return 0;
}
inline kprCMassScaling::MassScalingDirectionEnm kprCMassScaling::directionDef() {
    return kprCMassScaling::GLOBAL_NONE;
}

#endif /* kprCMassScaling_h */
