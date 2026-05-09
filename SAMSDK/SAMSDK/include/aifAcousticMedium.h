/*   -*- mode: c++ -*-   */
#ifndef aifAcousticMedium_h
#define aifAcousticMedium_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifAcousticMedium
//
// Description: Input file generation class for aifAcousticMedium
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <kmaCAcousticMedium.h>

// Forward Declarations

class QTextStream;

// Class Definition

class aifAcousticMedium: public akwKeyword
{
  public:

    aifAcousticMedium(const kmaCAcousticMedium&);
    virtual akwKeyword* Copy() const;
    virtual void Write(QTextStream&) const;

  private:

    const kmaCAcousticMedium v6AcousticMedium;
};

#endif /* aifAcousticMedium_h */
