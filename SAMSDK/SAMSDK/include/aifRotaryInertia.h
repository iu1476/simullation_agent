/*   -*- mode: c++ -*-   */
#ifndef aifRotaryInertia_h
#define aifRotaryInertia_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifRotaryInertia.h
//
// Description:  Definitions of RotaryInertia Section classes.
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <cowMapUint2Uint.h>

// Forward declarations

class kseCPointSection;
class kefCPointMassInertia;

// Class definition

class aifRotaryInertia: public akwKeyword
{
  public:

    aifRotaryInertia(const QString&, const kseCPointSection&,
                const QString & moName);

    aifRotaryInertia(const QString&, const kefCPointMassInertia&, 
                const QString& moName);

    virtual bool IsEmpty() const;
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;
    void ChangeElsetName(const QString& s){elset=s;}
    void SetMoName (QString name);

  private:

    QString elset;
    double i11, i22, i33, i12, i23, i13;
    double alpha, composite;
    QString moName;
};

#endif /* aifRotaryInertia_h */
