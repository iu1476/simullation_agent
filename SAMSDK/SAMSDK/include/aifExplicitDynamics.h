/*   -*- mode: c++ -*-   */
#ifndef aifExplicitDynamics_h
#define aifExplicitDynamics_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifExplicitDynamics.h
//
// Description:  Class for printing the ExplicitDynamics procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCExplicitDynamicsStep.h>

// Forward declarations

// Class definition

class aifExplicitDynamics: public akwKeyword
{
  public:

    aifExplicitDynamics(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    const kprCExplicitDynamicsStep explicitDynamics;
};

#endif /* aifExplicitDynamics_h */
