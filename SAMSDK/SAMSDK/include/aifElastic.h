/*   -*- mode: c++ -*-   */
#ifndef aifElastic_h
#define aifElastic_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifElastic
//
// Description: Input file generation class for aifElastic
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <kmaCElastic.h>

#include <aifFailStrain.h>
#include <aifFailStress.h>

// Forward Declarations

//class QTextStream;

// Class Definition

class aifElastic: public akwKeyword
{
  public:

    aifElastic(const kmaCElastic&, bool viscoE);
    virtual akwKeyword* Copy() const;
    virtual void Write(QTextStream&) const;

  private:

    const kmaCElastic v6Elastic;
    const bool viscoelastic;
};

#endif /* aifElastic_h */
