/*   -*- mode: c++ -*-   */
#ifndef aifMFluid_h
#define aifMFluid_h

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kinCMFluid.h>
#include <cowMapString2String.h>

// Forward declarations

// Class definition

class aifMFluid: public akwKeyword
{
  public:

    aifMFluid(const kinCMFluid &,
	    const QString &stepName, bool opEqualsMod, QString setName);

    virtual void Write(QTextStream &) const;
    virtual akwKeyword *Copy() const;

  private:

	QString surfName;
    bool opEqualsMod;
    kinCMFluid mfpedance;
	QString stepName;
};

#endif
