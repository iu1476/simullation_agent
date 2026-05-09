/*   -*- mode: c++ -*-   */
#ifndef aifMaterialBuilder_h
#define aifMaterialBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifMaterialBuilder.h
//
// Description:  Builder component for converting materials
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>

// Forward declarations
class aifModelInfo;

// Class definition

class aifMaterialBuilder: public akwBuilderComponent
{
  public:

    aifMaterialBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;
};

#endif /* aifMaterialBuilder_h */
