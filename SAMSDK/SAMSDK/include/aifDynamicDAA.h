/*   -*- mode: c++ -*-   */
#ifndef aifDynamicDAA_h
#define aifDynamicDAA_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifDynamicDAA.h
//
// Description:  Class for printing the ExplicitDynamics procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCDynamicDAAStep.h>

// Forward declarations

// Class definition

class aifDynamicDAA: public akwKeyword
{
  public:

    aifDynamicDAA(const kprCAnalysisStep&, QString name);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    const kprCDynamicDAAStep dynamicDAA;
	QString stepName;
};

#endif /* aifDynamicDAA_h */
