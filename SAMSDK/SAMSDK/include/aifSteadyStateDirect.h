/*   -*- mode: c++ -*-   */
#ifndef aifSteadyStateDirect_h
#define aifSteadyStateDirect_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifSteadyStateDirect.h
//
// Description:  Class for printing the SteadyStateDirect procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCSteadyStateDirectStep.h>

// Forward declarations

// Class definition

class aifSteadyStateDirect: public akwKeyword
{
  public:

    aifSteadyStateDirect(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kprCSteadyStateDirectStep steadyStateDirect;
};

#endif /* aifSteadyStateDirect_h */
