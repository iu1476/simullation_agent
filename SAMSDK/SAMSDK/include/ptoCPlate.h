#ifndef ptoCPlate_h
#define ptoCPlate_h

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

class ptoCPlate: public ptoCPartAttribute
{
public:
    ptoCPlate( const rgnCRegion&, const QString& name);

    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();

    void Suppress() { suppressed = true; };
    void Resume() { suppressed = false; };
    virtual bool IsSuppressed() const { return suppressed; } 

    rgnCRegion region;
    QString name;
    bool suppressed;

    // static data members
    static const char* containerCmd();
    static const char* constructorCmd();
    static const char* setValuesCmd();
    static const char* regionCmd();
    static const char* nameCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static void* Ctor( clsReadVisitor& rv );
    ptoCPlate( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

//TODO

CLSTYPEADAPTER_DECL(ptoCPlate, ptoCPlateAdapter);
#endif








