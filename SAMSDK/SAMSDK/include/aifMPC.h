/*   -*- mode: c++ -*-   */
#ifndef aifMPC_h
#define aifMPC_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifMPC.h
//
// Description:
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <kcoCConstraint.h>
#include <kseCSection.h>

// Forward declarations
class akwModelInfo;
class kcoCMPC;
//class kseCMPCSection;
class rgnCRegion;
class gslDot;

// Class definition

class aifMPC: public akwKeyword
{
public:
    aifMPC(const QString& n, const kcoCMPC&, const akwModelInfo&);
    //aifMPC(const QString& n, const kseCMPCSection&, const rgnCRegion &r, const akwModelInfo&);

    virtual void Write(QTextStream &) const;
    virtual akwKeyword* Copy() const;

    QString PrintSectionBasedKeywordLine(QTextStream& output) const;

private:
    void OutputDot(QTextStream &, const gslDot * ) const;
    const QString name;
    kcoCConstraintCOW sscCOW;
    kseCSectionCOW sectCOW;
    rgnCRegion rgn;
    const akwModelInfo& modelInfo;
};

#endif /* aifMPC_h */
