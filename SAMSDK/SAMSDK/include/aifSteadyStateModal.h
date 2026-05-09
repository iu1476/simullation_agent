/*   -*- mode: c++ -*-   */
#ifndef aifSteadyStateModal_h
#define aifSteadyStateModal_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSteadyStateModal.h
//
// Description:  Class for printing the SteadyStateModal procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCSteadyStateModalStep.h>

// Forward declarations

// Class definition

class aifSteadyStateModal: public akwKeyword
{
  public:

    aifSteadyStateModal(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kprCSteadyStateModalStep steadyStateModal;
};

#endif /* aifSteadyStateModal_h */
