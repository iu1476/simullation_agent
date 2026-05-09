/*   -*- mode: c++ -*-   */
#ifndef kcoCTie_h
#define kcoCTie_h


// Includes

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes

#include <kcoCConstraint.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <kcoCSymConst.h>
#include <clsUid.h>

// Class definition

class kcoCTie: public kcoCConstraint
{
  public:

    kcoCTie();
    virtual kcoCConstraint* Copy() const;

    // Services

    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList ConstGetContactNodeSets() const;

    // Data members

    rgnCRegion master;
    rgnCRegion slave;

    bool adjust;
    double positionTolerance;
    bool tieRotations;
    kcoCPosToleranceEnm positionToleranceMethod;
    kcoCDefaultOrValueEnm constraintRatioMethod;
    double constraintRatio;
    kcoCTieConstraintEnforcementEnm constraintEnforcement;
    bool thickness;

    rgnCRegion tiedNset;
    bool cyclicSymmetry;

    // Static data members

    static inline bool adjustDef();
    static inline kcoCPosToleranceEnm positionToleranceMethodDef();
    static inline kcoCDefaultOrValueEnm constraintRatioMethodDef();
    static inline bool tieRotationsDef();
    static inline kcoCTieConstraintEnforcementEnm constraintEnforcementDef();
    static inline bool thicknessDef();
    static inline bool cyclicSymmetryDef();

    static const char* constructorCmd();
    static const char* unjournaledConstructorCmd();
    static const char* setParametersCmd();
    static const char* masterCmd();
    static const char* slaveCmd();
    static const char* adjustCmd();
    static const char* positionToleranceMethodCmd();
    static const char* positionToleranceCmd();
    static const char* tieRotationsCmd();
    static const char* swapSurfacesCmd();

    static const char* constraintRatioMethodCmd();
    static const char* constraintRatioCmd();
    static const char* constraintEnforcementCmd();
    static const char* thicknessCmd();
    static const char* cyclicSymmetryCmd();
    static const char* tiedNsetCmd();

    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kcoCTie( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


inline bool kcoCTie::adjustDef() {
    return true;
}
inline kcoCPosToleranceEnm kcoCTie::positionToleranceMethodDef() {
    return kcoC_POSTOLERANCE_COMPUTED;
}
inline kcoCDefaultOrValueEnm kcoCTie::constraintRatioMethodDef() {
    return kcoC_DEFAULT;
}
inline kcoCTieConstraintEnforcementEnm kcoCTie::constraintEnforcementDef() {
    return kcoCSOLVER_DEFAULT;
}
inline bool kcoCTie::tieRotationsDef() {
    return true;
}
inline bool kcoCTie::thicknessDef() {
    return true;
}
inline bool kcoCTie::cyclicSymmetryDef() {
    return false;
}


#endif /* kcoCTie_h */
