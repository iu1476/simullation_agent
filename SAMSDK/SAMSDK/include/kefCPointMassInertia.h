/*   -*- mode: c++ -*-   */
#ifndef kefCPointMassInertia_h
#define kefCPointMassInertia_h


// Includes

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Begin local includes

#include <kefCInertia.h>
#include <rgnCRegion.h>
#include <rgnCRegionList.h>
#include <clsUid.h>
#include <dtmCDatumRef.h>

// Class definition

class kefCPointMassInertia: public kefCInertia
{
  public:

    kefCPointMassInertia();
    virtual kefCInertia* Copy() const;

    // Services

    virtual void AssertValid() const;     // Consistency check
    virtual rgnCRegionList Regions(rgnCRegionType) const;
    virtual void SetRegions(const rgnCRegionList& regions);

    virtual void Suppress();
    virtual void Resume();
    virtual bool IsSuppressed() const;

    bool HasMass() const;
    bool HasRotaryI() const;
    bool HasProductOfInertia() const;
    bool HasIsotropicMass() const;
    bool HasAnisotropicMass() const;
    // Data members

    bool suppress;
    rgnCRegion region;
    double mass;
    double i11;
    double i22;
    double i33;
    double i12;
    double i13;
    double i23;
    dtmCDatumRef csys;
    double alpha;
    double composite;

    double mass1;
    double mass2;
    double mass3;

    static inline double magnitudeDef();

    static const char* constructorCmd();
    static const char* setParametersCmd();
    static const char* regionCmd();
    static const char* massCmd();
    static const char* i11Cmd();
    static const char* i22Cmd();
    static const char* i33Cmd();
    static const char* i12Cmd();
    static const char* i13Cmd();
    static const char* i23Cmd();
    static const char* csysCmd();
    static const char* alphaCmd();
    static const char* compositeCmd();
    static const char* mass1Cmd();
    static const char* mass2Cmd();
    static const char* mass3Cmd();
    
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    // DDB persistence
    kefCPointMassInertia( const clsReadVisitor& rv );
    static void* Ctor( clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );
    
private:
    clsUid m_ClsUid;
};


inline double kefCPointMassInertia::magnitudeDef()
{
    return 0.0;
}

#endif  // kefCPointMassInertia_h
