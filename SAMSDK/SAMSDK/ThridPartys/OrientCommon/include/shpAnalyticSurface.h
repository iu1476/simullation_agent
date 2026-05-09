/*   -*- mode: c++ -*-   */
#ifndef shpAnalyticSurface_h
#define shpAnalyticSurface_h

// Begin Local includes
#include <clsUid.h>
#include <cowArrayCOW.h>
#include <shpAnalyticSurfaceSegmentList.h>
#include <g3dPointList.h>

// Forward Declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class gslMatrix;

class shpAnalyticSurface
{

public:
    enum TypeEnm
    {
        SEGMENTS,
        CYLINDER,
        REVOLUTION,
        USER
    };

    // Methods
    shpAnalyticSurface();
    void AssertValid() const;
    virtual shpAnalyticSurface* Copy() const;
    void SetTransform(const gslMatrix&);
    // Default methods
    static inline double filletRadiusDef();

    // command string methods
    static const char* filletRadiusCmd();
    static const char* typeCmd();
    static const char* profileCmd();
    static const char* nameCmd();
    static const char* localCoordDataCmd();

    // ODB Database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    static void CowDtor(clsIntCOW* cow);
    shpAnalyticSurface(const clsReadVisitor& rv);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    // data members
    TypeEnm type;
    double filletRadius;
    shpAnalyticSurfaceSegmentList profile;
    g3dPointList localCoordData;
    QString name;

private:
    clsUid m_ClsUid;
};

COWARRAYCOW_DECL(shpAnalyticSurface);

typedef omuPrimEnum<shpAnalyticSurface::TypeEnm, 1> shpAnalyticSurfaceTypeConst;

inline double shpAnalyticSurface::filletRadiusDef()
{
    return 0.0;
}

#endif // shpAnalyticSurface_h