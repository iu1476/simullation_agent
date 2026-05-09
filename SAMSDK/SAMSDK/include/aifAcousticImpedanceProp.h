/* -*- mode: c++ -*- */
#ifndef aifAcousticImpedanceProp_h
#define aifAcousticImpedanceProp_h

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <kinCInteractionProperty.h>

// Forward declarations


// Class definition

class aifAcousticImpedanceProp: public akwKeyword
{
  public:

    aifAcousticImpedanceProp(const QString &,
	    const kinCInteractionProperty &);

    virtual void Write(QTextStream &) const;
    virtual akwKeyword *Copy() const;

  private:

    const QString name;
    const kinCInteractionPropertyCOW propertyCOW;
};

#endif // end of the definition of 'aifAcousticImpedanceProp' class
