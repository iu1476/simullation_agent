/*   -*- mode: c++ -*-   */
#ifndef kcoCDAATie_h
#define kcoCDAATie_h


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

class kcoCDAATie: public kcoCConstraint
{
  public:

    kcoCDAATie();
    virtual kcoCConstraint* Copy() const;

    // Services

    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual rgnCRegionList ConstGetContactNodeSets() const;

    // Data members

    rgnCRegion master;
    rgnCRegion slave;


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


    // Messaging/database interface

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kcoCDAATie( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};


inline bool kcoCDAATie::adjustDef() {
    return true;
}
inline kcoCPosToleranceEnm kcoCDAATie::positionToleranceMethodDef() {
    return kcoC_POSTOLERANCE_COMPUTED;
}
inline kcoCDefaultOrValueEnm kcoCDAATie::constraintRatioMethodDef() {
    return kcoC_DEFAULT;
}
inline kcoCTieConstraintEnforcementEnm kcoCDAATie::constraintEnforcementDef() {
    return kcoCSOLVER_DEFAULT;
}
inline bool kcoCDAATie::tieRotationsDef() {
    return true;
}
inline bool kcoCDAATie::thicknessDef() {
    return true;
}
inline bool kcoCDAATie::cyclicSymmetryDef() {
    return false;
}


#endif /* kcoCDAATie_h */
