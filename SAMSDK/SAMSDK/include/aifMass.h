/*   -*- mode: c++ -*-   */
#ifndef aifMass_h
#define aifMass_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifMass.h
//
// Description:  Definitions of Mass Section classes.
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>

// Forward declarations

class kseCPointSection;
class kefCPointMassInertia;

// Class definition

class aifMass: public akwKeyword
{
  public:

    aifMass(const QString&, const kseCPointSection&);
    aifMass(const QString&, const kefCPointMassInertia&);

    virtual bool IsEmpty() const;
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;
    void ChangeElsetName(const QString& s){elset=s;}

  private:

    QString elset;
    double mass;
    double alpha;
    double composite;
};

#endif /* aifMass_h */
