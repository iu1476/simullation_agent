/*   -*- mode: c++ -*-   */
#ifndef aifFinalBuilder_h
#define aifFinalBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// Class Name: aifFinalBuilder
//
// Description: Generates the *End instance, *End assembly and *End Step keywords 
//

// Includes

// Forward declarations
class aifModelInfo;

// Begin local includes
#include <akwBuilderComponent.h>



// Class definition

class aifFinalBuilder : public akwBuilderComponent
{
public:

    aifFinalBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;
};

#endif /* aif_FinalBuilder_h */