/*   -*- mode: c++ -*-   */
#ifndef shpAnalyticSurfaceSegment_h
#define shpAnalyticSurfaceSegment_h

// Begin Local includes
#include <g3dPointList.h>
#include <clsUid.h>
#include <omuPrimEnum.h>
#include <cowArrayCOW.h>

// Forward Declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class  shpAnalyticSurfaceSegment
{

public:
    enum TypeEnm
    {
        START,
        LINE,
        CIRCLE,
        PARABOLA
    };
    shpAnalyticSurfaceSegment();

    // Methods
    void AssertValid() const;
    bool operator==(const shpAnalyticSurfaceSegment&) const;
    bool operator!=(const shpAnalyticSurfaceSegment&) const;
    virtual shpAnalyticSurfaceSegment* Copy() const;
    // command string methods
    static const char* dataCmd();
    static const char* typeCmd();

    // ODB Database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static void CowDtor(clsIntCOW* cow);
    shpAnalyticSurfaceSegment(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    // data members
    TypeEnm type;
    g3dPointList data;

private:
    clsUid m_ClsUid;
};

COWARRAYCOW_DECL(shpAnalyticSurfaceSegment);

typedef omuPrimEnum<shpAnalyticSurfaceSegment::TypeEnm, 1> shpAnalyticSurfaceSegmentTypeConst;

#endif // shpAnalyticSurfaceSegment_h