/*   -*- mode: c++ -*-   */
#ifndef aifFrequency_h
#define aifFrequency_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifFrequency.h
//
// Description:  Class for printing the Frequency procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCFrequencyStep.h>

// Forward declarations
class akwModelInfo;

// Class definition

class aifFrequency: public akwKeyword
{
  public:

    aifFrequency(const kprCAnalysisStep&, const akwModelInfo&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kprCFrequencyStep frequency;
    const akwModelInfo& modelInfo;
};

#endif /* aifFrequency_h */
