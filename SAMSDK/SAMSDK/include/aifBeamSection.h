/*   -*- mode: c++ -*-   */
#ifndef aifBeamSection_h
#define aifBeamSection_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifBeamGeneralSection.h
//
// Description:  Definitions of the *beam section class
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <gslVector.h>
#include <aifBeamSectionCommon.h>
#include <kbpCBeamProfile.h>
#include <kseCSectionContainer.h>
#include <kseCBeamSection.h>

// Forward declarations

class kseCSection;
// Class definition

class aifBeamSection: public aifBeamSectionCommon, public akwKeyword
{
public:
    aifBeamSection(const QString &sectionName,const QString& elsetName,
		    const kseCSection& section, 
		    const gslVector& n1,
		    const kbpCBeamProfile &bp,
            const gslVector& offset1);

    aifBeamSection(const QString& sectionName, const QString& elsetName,
        const kseCSection& section,
        const QString& n1Field,
        const kbpCBeamProfile& bp,
        const gslVector& offset1);


    aifBeamSection(const QString& sectionName, const QString& elsetName,
        const kseCSection& section,
        const gslVector& n1,
        const kbpCBeamProfile& bp,
        const QString& offset1);

    aifBeamSection(const QString& sectionName, const QString& elsetName,
        const kseCSection& section,
        const QString& n1Field,
        const kbpCBeamProfile& bp,
        const QString& offset1);


    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

	const QString sectionName;
protected:
    virtual void WriteTempData(QTextStream &output) const;
    virtual void WriteMaterialBehavior(QTextStream &output) const;

private:

};

#endif
