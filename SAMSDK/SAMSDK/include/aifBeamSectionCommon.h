/*   -*- mode: c++ -*-   */
#ifndef aifBeamSectionCommon_h
#define aifBeamSectionCommon_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifBeamSectionCommon.h
//
// Description:  Definitions of the *beam section base class
//

// Includes

// Begin local includes
/*  to do
#include <memAllocationOperators.h>
*/
#include <akwKeyword.h>
#include <QString>
#include <gslVector.h>

#include <kbpCBeamProfile.h>
#include <kseCSectionContainer.h>
#include <kseCBeamSection.h>


// Beam Section Base Class Definition
class aifBeamSectionCommon 
{
public:
    aifBeamSectionCommon(const QString& elsetName, 
		    const kseCSection& ref_section, 
		    const gslVector& n1,
		    const kbpCBeamProfile &bp,
            const gslVector& offset1);

    aifBeamSectionCommon(const QString& elsetName,
        const kseCSection& ref_section,
        const QString& n1Field,
        const kbpCBeamProfile& bp,
        const gslVector& offset1);

    aifBeamSectionCommon(const QString& elsetName,
        const kseCSection& ref_section,
        const gslVector& n1,
        const kbpCBeamProfile& bp,
        const QString& offset1);

    aifBeamSectionCommon(const QString& elsetName,
        const kseCSection& ref_section,
        const QString& n1Field,
        const kbpCBeamProfile& bp,
        const QString& offset1);

    void WriteData( QTextStream& ) const;

protected:
    void WriteProfile(QTextStream &) const;//, const kseCBeamSection &);
    void DumpOrientation(QTextStream& output) const;

    const QString elset;
    QString keyWord;
    const kseCSectionCOW v6Section;
    const gslVector n1;
    const gslVector offset1Vec;
    int offset1Type;
    int n1Type;

    const QString offset1Field ;
    const QString n1Field;

    const kbpCBeamProfile &baseProfile;
    kseCBeamSection section;

    virtual void WriteGeneralizedProfile( QTextStream &output) const;
    virtual void WriteDensity( QTextStream &output) const;
    virtual void WriteOptions( QTextStream &output) const;    
    virtual void WriteTempData( QTextStream &output) const = 0;
    virtual void WriteMaterialBehavior( QTextStream &output) const = 0;

private:
    // Profiles
    void WriteArbitraryProfile( QTextStream &output) const;
    void WriteBoxProfile( QTextStream &output) const;
    void WriteCircleProfile( QTextStream &output) const;
    void WriteHexagonProfile( QTextStream &output) const;
    void WriteIBeamProfile( QTextStream &output) const;    
    void WriteLBeamProfile( QTextStream &output) const;    
    void WriteTBeamProfile( QTextStream &output) const;
    void WritePipeProfile( QTextStream &output) const;
    void WriteRectangleProfile( QTextStream &output) const;
    void WriteTrapezoidProfile( QTextStream &output) const;

    // Other "things"
    void WritePoissons( QTextStream &output) const;
    void WriteFluidInertia(QTextStream &output) const;
};

#endif
