/*   -*- mode: c++ -*-   */
#ifndef aifDiscreteFieldsBuilder_h
#define aifDiscreteFieldsBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifDiscreteFieldsBuilder.h
//
// Description:  Builder component for converting Discrete Fields
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>
#include <cowListString.h>
//#include <QString>
//#include <kfdCDiscrteField.h>

// Forward declarations
struct akwDiscreteField;
class  kfdCDiscreteField;
class  aifModelInfo;


// Class definition

class aifDiscreteFieldsBuilder: public akwBuilderComponent
{
  public:

    aifDiscreteFieldsBuilder( aifModelInfo& );

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

 private:
    void CreateDiscreteField( const kfdCDiscreteField& , akwDiscreteField& );
    cowListString tablesAdded;
};

#endif /* aifDiscreteFieldsBuilder_h */
