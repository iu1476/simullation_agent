/*   -*- mode: c++ -*-   */
#ifndef aifAcousticBemSection_h
#define aifAcousticBemSection_h
// Description:  Definitions of Solid Section classes.  Classes defined here
//               are the Homogenous Solid Section, the Composite Solid Section
//               as well as the Truss Section.

// Includes
// Begin local includes
#include <akwKeyword.h>
#include <kseCSectionContainer.h>
#include <kseCTypeTable.h>
#include <QString>

// Forward declarations
class kseCAcousticBemSection;
class kseCCompositeShellSection; // yes I'm cheating....

class aifAcousticBemSection: public akwKeyword
{
public:
    aifAcousticBemSection(const QString& elsetName,const kseCSection& section,
                     const QString& orientationName, const QString& elementControl,
                     const QString &stackingDir=QString(),
                     const QString &lOriName=QString() );

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    const QString elementControl, orientationName, elset, stackingDir, layerOriName;
    const kseCSectionCOW v6Section;
};
#endif /* aifAcousticBemSection_h */
