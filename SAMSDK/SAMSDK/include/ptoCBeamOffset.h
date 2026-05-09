#ifndef ptoCBeamOffset_h
#define ptoCBeamOffset_h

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

class ptoCBeamOffset: public ptoCPartAttribute
{
public:

    enum OffsetType 
    { 
        UNIFORM,
        FIELD
    };

    ptoCBeamOffset(const rgnCRegion&, const gslVector& dir);
    ptoCBeamOffset( const rgnCRegion&, const QString& field);

    virtual ptoCPartAttribute* Copy() const;
    virtual const rgnCRegion& RegionRef() const;
    virtual rgnCRegion& RegionRef();

    void Suppress() { suppressed = true; };
    void Resume() { suppressed = false; };
    virtual bool IsSuppressed() const { return suppressed; } 

    rgnCRegion region;
    OffsetType type;
    gslPersistentVector direction;
    QString field;
    bool suppressed;

    // static data members
    static const char* containerCmd();
    static const char* constructorCmd();
    static const char* setValuesCmd();
    static const char* regionCmd();
    static const char* typeCmd();
    static const char* directionCmd();
    static const char* fieldCmd();
    static const char* suppressedCmd();
    static const char* suppressCmd();
    static const char* resumeCmd();

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    static void* Ctor( clsReadVisitor& rv );
    ptoCBeamOffset( const clsReadVisitor& rv );
    virtual void DBWrite( const clsWriteVisitor& wv ) const;
    static void InitializeMetadata( clsClassRegistrar& reg );

private:
    clsUid m_ClsUid;
};

//TODO

CLSTYPEADAPTER_DECL(ptoCBeamOffset, ptoCBeamOffsetAdapter);

typedef omuPrimEnum<ptoCBeamOffset::OffsetType, 1>  ptoCBeamOffsetTypeConst;

#endif








