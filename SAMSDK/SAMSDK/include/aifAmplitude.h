/* -*- mode: c++ -*- */
#ifndef aifAmplitude_h
#define aifAmplitude_h
///////////////////////////////////////////////////////////////////////////////
//
//  File name: aifAmplitude.h
//
//  Description: Converter class for *Amplitude
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kamCAmplitudeContainer.h>

// Forward declarations

class QTextStream;

// Class definition

class aifAmplitude: public akwKeyword
{
  public:

    aifAmplitude(const QString&, const kamCAmplitude&);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:
    const QString name;
    const kamCAmplitudeCOW v6Amplitude;
};

#endif /* aifAmplitude_h */
