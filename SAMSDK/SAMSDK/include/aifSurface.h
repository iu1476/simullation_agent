/*   -*- mode: c++ -*-   */
#ifndef aifSurface_h
#define aifSurface_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSurface.h
//
// Description:  Class for printing *SURFACE
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <cowMapString2String.h>

// Forward declarations

class akwModelInfo;
class asoKAssembly;
class asoFPartInstance;
class ftrFeatureList;
class mshDiscreteFace;
class ptoKPart;
class rgnCRegion;
class rgnFSet;
class rgnFGeomSet;



// Class definition

class aifSurface: public akwKeyword
{
  public:

    // Assembly Surfaces from deformable surfaces
    aifSurface(const rgnFSet&,
                const akwModelInfo& mInfo,
                const asoKAssembly& assy,
                const QString& name,
                const QString& property);

    // Part Surfaces from deformable surfaces
    aifSurface(const rgnFSet& set,
		const akwModelInfo& mInfo,
		const asoKAssembly& assy,
		const asoFPartInstance& inst,
		const QString& surfName,
		const QString& propertyName);

    // Surfaces from (node) sets
    aifSurface(const akwModelInfo& mInfo,
                const QString& name,
                const QString& nsetName);

    // Surfaces for auto-tied faces
    aifSurface(uint instId,
                const mshDiscreteFace*&,
                const akwModelInfo& mInfo,
                const QString& name);

    //Surfaces from anal. rigid parts
    aifSurface(const ftrFeatureList& ownerFL, // owner featurelist
                const asoFPartInstance* pi,   // part instance
                const ptoKPart& part,
                const rgnFGeomSet& geomR,
                const akwModelInfo& m,
                const QString& surfName);

    // Eulerian surface from a material instance name
    aifSurface(const QString& matInstName);


    virtual bool IsEmpty() const;
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:
    akwKeywordCOW surfaceKwd;
    QString matInstName;
};

#endif /* aifSurface_h */
