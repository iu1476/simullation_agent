/*   -*- mode: c++ -*-   */
#ifndef aifAcousticImpedance_h
#define aifAcousticImpedance_h

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kinCAcousticImpedance.h>
#include <cowMapString2String.h>

// Forward declarations

// Class definition

class aifAcousticImpedance: public akwKeyword
{
  public:

    aifAcousticImpedance(const kinCAcousticImpedance &,
	    const QString &stepName, bool opEqualsMod, QString setName);

    virtual void Write(QTextStream &) const;
    virtual akwKeyword *Copy() const;

  private:

	QString surfName;
    bool opEqualsMod;
    kinCAcousticImpedance impedance;
	QString stepName;
};

#endif
