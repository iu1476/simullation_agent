/*   -*- mode: c++ -*-   */
#ifndef aifShellSection_h
#define aifShellSection_h

///////////////////////////////////////////////////////////////////////////////
// File Name: aifShellSection.h
// Description:  V5 objects for shells.  This class is used only for generating
//               the *shell section card.

// Includes

// Begin local includes
#include <akwKeyword.h>
#include <akwModelInfo.h>
#include <kseCSectionContainer.h>


// Forward declarations
class kseCShellSection;

class aifShellSection: public akwKeyword
{
public:

    aifShellSection(const QString& elset, const kseCShellSection&,
              const QString& orientationName, const QString& rebarOrientationName,
              const QString& elmentControlName, double offset, akwModelInfo &mi,
              const QString &_stackingDir=QString(),
              const QString &_layerOrientName=QString(),
              const QString &offsetField = QString(),
              const QString &piName=QString(),
              const QString &analFieldName = QString(),
              bool forceNodalThickness = false);



    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:

    const QString elementControl;  // 8
    const QString orientationName, instName, analyticalFieldName;   //16  24  32
    const QString rebarOrientationName, layerOriName, offsetField; //40 48 56
    const QString elset, stackingDir; // 64 72
    const kseCSectionCOW v6Section;
    double offset;
    bool forceNodalThickness;
    akwModelInfo &modelInfo;
};

#endif /* aifShellSection_h */
