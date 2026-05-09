/*   -*- mode: c++ -*-   */
#ifndef aifNonstructuralMassh
#define aifNonstructuralMassh

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifNonstructuralMass.h
//
// Description:  Definitions of NonstructuralMass Section classes.
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>

#include <kefCNonstructuralMass.h>

// Forward declarations

// Class definition

class aifNonstructuralMass: public akwKeyword
{
  public:

    aifNonstructuralMass(const QString&, const kefCNonstructuralMass&);

    //virtual bool IsEmpty() const;
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;
    void ChangeElsetName(const QString& s){elset=s;}

  private:

	QString elset;
    kefCUnitsEnum units;
    double magnitude;
    kefCDistributionEnum distribution;
};

#endif /* aifMassh */
