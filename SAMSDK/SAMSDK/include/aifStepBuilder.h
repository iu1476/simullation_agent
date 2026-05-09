/*   -*- mode: c++ -*-   */
#ifndef aifStepBuilder_h
#define aifStepBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifStepBuilder.h
//
// Description:  Builder component for converting steps and their procedures
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>

// Forward declarations
class aifModelInfo;

// Class definition

class aifStepBuilder: public akwBuilderComponent
{
  public:

    aifStepBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;
};

#endif /* aifStepBuilder_h */
