/*   -*- mode: c++ -*-   */
#ifndef aifAcousticBemStep_h
#define aifAcousticBemStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifAcousticBemStep.h
//
// Description:  Class for printing the SteadyStateDirect procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCAcousticBemStep.h>

// Forward declarations

// Class definition

class aifAcousticBemStep: public akwKeyword
{
  public:

    aifAcousticBemStep(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

	kprCAcousticBemStep acousticBem;
};

#endif /* aifAcousticBemStep_h */
