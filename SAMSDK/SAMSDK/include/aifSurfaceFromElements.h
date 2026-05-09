#ifndef aifSurfaceDefinition_h
#define aifSurfaceDefinition_h

// Begin local includes
#if defined(HKS_REQUIRE_SPCL_DECL)
// Work around defficiency in GNU compiler.
// Remove this when we get rid of that piece of shi^H^Hoftware
#include <cowListDouble.h>
#endif

#include <akwKeyword.h>
#include <akwModelInfo.h>
#include <QString>
#include <omuPrimEnum.h>
#include <gdyHitRecord.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapInt2ListInt.h>
#include <cowMapInt2ArrayString.h>
#include <cowMapString2String.h>
#include <gmlUtils.h>

class asoKAssembly;
class asoFPartInstance;
class mshDiscreteFace;
class rgnFSet;
class rgnKRegion;

class aifSurfaceFromElements: public akwKeyword
{
  public:

    aifSurfaceFromElements(const rgnFSet&,const akwModelInfo& mInfo,
              const asoKAssembly& assy, const QString& name, const QString& propertyName);

    aifSurfaceFromElements(const rgnFSet&, const akwModelInfo& mInfo,
                const asoKAssembly& assy, const asoFPartInstance& inst,
                const QString& name, const QString& propertyName);

    aifSurfaceFromElements(uint instId, const mshDiscreteFace*&,
              const akwModelInfo& mInfo, const QString& name);

    aifSurfaceFromElements( uint instId, const akwModelInfo &info,
                             const cowListInt &elemIds, const cowListString &faceMap,
                             const QString &surfName, bool assy );

    virtual bool IsEmpty() const;
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    void SurfaceGeneration(const rgnKRegion&, int instId);
    void GeomSurfaceGeneration(uint, const mshDiscreteFace*&);

    void CheckSetUniqueness() const;

    const QString name;
    const akwModelInfo& modelInfo;
    cowMapInt2ListInt elemMap;
    cowMapInt2ArrayString faceCodeMap;

    QString scopeName;
    QString propertyName; //if not empty
    bool isAssySurf;
};

#endif /* aifSurfaceFromElements_h */

