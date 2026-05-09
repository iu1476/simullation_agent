/*   -*- mode: c++ -*-   */
#ifndef aifFailStress_h
#define aifFailStress_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifFailStress
//
// Description: Input file generation class for aifFailStress
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <kmaCFailStress.h>

// Forward Declarations

// Class Definition

class aifFailStress: public akwKeyword
{
  public:

    aifFailStress(const kmaCFailStress&);
    virtual akwKeyword* Copy() const;
    virtual void Write(QTextStream&) const;

  private:

    const kmaCFailStress v6FailStress;
};

#endif /* aifFailStress_h */
