/*   -*- mode: c++ -*-   */
#ifndef aifInertiaBuilder_h
#define aifInertiaBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifInertiaBuilder.h
//
// Description:  Creates solver keywords for nsets, elsets, surfaces
// for a full model analysis
//


// Includes

// Begin local includes

#include <akwBuilderComponent.h>
#include <cowMapInt2ListInt.h>
#include <akwKeyword.h>

// Forward declarations
class aifModelInfo;
class asoFPartInstance;
class ftrPrimaryObject;
class kefCInertia;

// Class definition

class aifInertiaBuilder: public akwBuilderComponent
{
  public:

    aifInertiaBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

  private:

    void CreatePartMasses(const asoFPartInstance* pi, const bool&);
    void CreateAssemblyMasses();

    void CreatePointFeatures(const ftrPrimaryObject&, int instId, const bool&);

    akwKeywordList CreatePointMassInertia(const kefCInertia&,
                                           const cowMapInt2ListInt&,
                                           const QString&, int instId,
                                           bool ownerIsPart) const;
    akwKeywordList CreateNonstructuralMass(const kefCInertia&,
					    const cowMapInt2ListInt&,
					    const QString&, int instId) const;
    akwKeywordList CreateHeatCapacitance(const kefCInertia&,
                                          const cowMapInt2ListInt& nodes,
                                          const QString&, int instId,
					  bool ownerIsPart) const;

    bool restart;

};

#endif /* aifInertiaBuilder_h */
