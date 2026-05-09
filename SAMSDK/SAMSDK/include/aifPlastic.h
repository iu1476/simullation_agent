/*   -*- mode: c++ -*-   */
#ifndef aifPlastic_h
#define aifPlastic_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifPlastic
//
// Description: Input file generation class for aifPlastic
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <kmaCPlastic.h>

/*#include <aifRateDependent.h>
#include <aifPotential.h>
#include <aifCyclicHardening.h>
#include <aifVoidNucleation.h>
#include <aifOrnl.h>
#include <aifCycledPlastic.h>
#include <aifAnnealTemperature.h>*/
// Forward Declarations

class utl_Stream;

// Class Definition

class aifPlastic: public akwKeyword
{
  public:

    aifPlastic(const kmaCPlastic&);
    virtual akwKeyword* Copy() const;
    virtual void Write(QTextStream&) const;

  private:

    const kmaCPlastic plastic;
    void WriteTable(const kmaCMaterialTable&, QTextStream& output)const;
};

#endif /* aifPlastic_h */
