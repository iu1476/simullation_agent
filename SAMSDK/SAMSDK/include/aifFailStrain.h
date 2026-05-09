/*   -*- mode: c++ -*-   */
#ifndef aifFailStrain_h
#define aifFailStrain_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifFailStrain
//
// Description: Input file generation class for aifFailStrain
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <kmaCFailStrain.h>

// Forward Declarations

class QTextStream;

// Class Definition

class aifFailStrain: public akwKeyword
{
  public:

    aifFailStrain(const kmaCFailStrain&);
    virtual akwKeyword* Copy() const;
    virtual void Write(QTextStream&) const;

  private:

    const kmaCFailStrain v6FailStrain;
};

#endif /* aifFailStrain_h */
