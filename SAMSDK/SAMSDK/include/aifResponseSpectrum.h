/*   -*- mode: c++ -*-   */
#ifndef aifResponseSpectrum_h
#define aifResponseSpectrum_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifResponseSpectrum.h
//
// Description:  Class for printing the ResponseSpectrum procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCResponseSpectrumStep.h>

// Forward declarations

// Class definition

class aifResponseSpectrum: public akwKeyword
{
  public:

    aifResponseSpectrum(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kprCResponseSpectrumStep responseSpectrum;
};

#endif /* aifResponseSpectrum_h */
