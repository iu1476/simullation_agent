/*   -*- mode: c++ -*-   */
#ifndef aifBuckle_h
#define aifBuckle_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifBuckle.h
//
// Description:  Class for printing the Buckle procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCBuckleStep.h>

// Forward declarations

// Class definition

class aifBuckle: public akwKeyword
{
  public:

    aifBuckle(const kprCAnalysisStep&);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kprCBuckleStep buckle;
};

#endif /* aifBuckle_h */
