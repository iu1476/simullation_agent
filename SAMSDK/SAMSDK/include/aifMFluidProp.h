/* -*- mode: c++ -*- */
#ifndef aifMFluidProp_h
#define aifMFluidProp_h

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <kinCInteractionProperty.h>

// Forward declarations


// Class definition

class aifMFluidProp: public akwKeyword
{
  public:

    aifMFluidProp(const QString &,
	    const kinCInteractionProperty &);

    virtual void Write(QTextStream &) const;
    virtual akwKeyword *Copy() const;

  private:

    const QString name;
    const kinCInteractionPropertyCOW propertyCOW;
};

#endif // end of the definition of 'aifMFluidProp' class
