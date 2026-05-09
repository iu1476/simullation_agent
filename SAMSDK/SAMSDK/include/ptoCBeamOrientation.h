#ifndef ptoCBeamOrientation_h
#define ptoCBeamOrientation_h

// Begin local includes

#include <clsTypeAdapter.h>
#include <clsUid.h>
#include <gslPersistentVector.h>
#include <omuPrimEnum.h>
#include <ptoCPartAttribute.h>
#include <rgnCRegion.h>

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

class ptoCBeamOrientation: public ptoCPartAttribute
{
public:

    enum methodEnm { N1_COSINES, CSYS, VECTOR };
    enum typeEnm { UNIFORM, FIELD };

    ptoCBeamOrientation( const rgnCRegion&, methodEnm t, const gslVector& n1Dir);
    ptoCBeamOrientation(const rgnCRegion&, const QString& field);

    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();
    virtual const gslVector& NormalRef() const;
    virtual gslVector& NormalRef();
    void Suppress() { suppressed = true; };
    void Resume() { suppressed = false; };
    virtual bool IsSuppressed() const { return suppressed; } 

    rgnCRegion region;
    methodEnm method;
    typeEnm type;
    gslPersistentVector n1;
    QString field;
    bool suppressed;

    // static data members
    static const char* containerCmd();
    static const char* constructorCmd();
    static const char* setValuesCmd();
    static const char* regionCmd();
    static const char* methodCmd();
    static const char* typeCmd();
    static const char* n1Cmd();
    static const char* fieldCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static void* Ctor( clsReadVisitor& rv );
    ptoCBeamOrientation( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

//TODO

CLSTYPEADAPTER_DECL(ptoCBeamOrientation, ptoCBeamOrientationAdapter);

typedef omuPrimEnum<ptoCBeamOrientation::methodEnm, 1> ptoCBeamOrientationMethodConst;
typedef omuPrimEnum<ptoCBeamOrientation::typeEnm,1> ptoCBeamOrientationTypeConst;

#endif








