/*   -*- mode: c++ -*-   */
#ifndef aifAmplitudeBuilder_h
#define aifAmplitudeBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifAmplitudeBuilder.h
//
// Description:  Builder component for converting amplitudes
//

// Includes

// Begin local includes

#include <akwBuilderComponent.h>
#include <cowListString.h>

// Forward declarations
class kamCAmplitude;
class aifModelInfo;

// Class definition

class aifAmplitudeBuilder: public akwBuilderComponent
{
  public:

    aifAmplitudeBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

 private:
    void CreateAllAmplitudes();
    void CreateAmplitude(const kamCAmplitude&,
                         const QString&);

    void CreateRestartAmplitudes();
    cowListString ODBAmplitudes();
};

#endif /* aifAmplitudeBuilder_h */
