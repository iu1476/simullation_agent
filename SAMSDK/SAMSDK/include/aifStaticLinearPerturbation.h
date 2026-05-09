/*   -*- mode: c++ -*-   */
#ifndef aifStaticLinearPerturbation_h
#define aifStaticLinearPerturbation_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifStaticLinearPerturbation.h
//
// Description:  Class for printing the StaticLinearPerturbation procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCStaticLinearPertStep.h>

// Forward declarations

// Class definition

class aifStaticLinearPerturbation: public akwKeyword
{
  public:

    aifStaticLinearPerturbation(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kprCStaticLinearPerturbationStep staticLinearPerturbation;
};

#endif /* aifStaticLinearPerturbation_h */
