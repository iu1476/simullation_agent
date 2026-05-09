/*   -*- mode: c++ -*-   */
#ifndef aifBeamGeneralSection_h
#define aifBeamGeneralSection_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifBeamGeneralSection.h
//
// Description:  Definitions of the *BEAM GENERAL SECTION class
//

// Includes

// Begin local includes

#include <aifBeamSectionCommon.h>
#include <kbpCGeneralizedProfile.h>

// Forward declarations
// Class definition

class aifBeamGeneralSection : public aifBeamSectionCommon, public akwKeyword
{
public:
    aifBeamGeneralSection(const QString& elsetName,
        const kseCSection& section,
        const gslVector& n1,
        const kbpCBeamProfile& bp,
        const gslVector& offset1);

    aifBeamGeneralSection(const QString& elsetName,
        const kseCSection& section,
        const QString& n1Field,
        const kbpCBeamProfile& bp,
        const gslVector& offset1);

    aifBeamGeneralSection(const QString& elsetName,
        const kseCSection& section,
        const gslVector& n1,
        const kbpCBeamProfile& bp,
        const QString& offset1);

    aifBeamGeneralSection(const QString& elsetName,
        const kseCSection& section,
        const QString& n1Field,
        const kbpCBeamProfile& bp,
        const QString& offset1);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

protected:
    virtual void WriteGeneralizedProfile(QTextStream& output) const;
    virtual void WriteTempData(QTextStream& output) const;
    virtual void WriteMaterialBehavior(QTextStream& output) const;
    virtual void WriteDensity(QTextStream& output) const;
    virtual void WriteOptions(QTextStream& output) const;

private:

};

#endif /* aifBeamGeneralSection_h */