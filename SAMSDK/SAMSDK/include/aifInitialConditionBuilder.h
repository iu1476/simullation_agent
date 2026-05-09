/*   -*- mode: c++ -*-   */
#ifndef aifInitialConditionBuilder_h
#define aifInitialConditionBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifInitialConditionBuilder.h
//
// Description:  Builder component for converting initial conditions
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>
#include <aifBlockHeader.h>

// Forward declarations
class aifModelInfo;

// Class definition

class aifInitialConditionBuilder: public akwBuilderComponent
{
  public:

    aifInitialConditionBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;
    void BuildActuatorSensor();
    void BuildXFEMCrackICs();

  private:
    int FindMaxSDVSizeInModel() const;
    aifBlockHeader icHeader;

};

#endif /* aifInitialConditionBuilder_h */
