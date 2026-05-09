#ifndef aifShellGeneralSection_h
#define aifShellGeneralSection_h

// Begin local includes
#include <akwKeyword.h>
#include <kseCSectionContainer.h>

class kseCShellSection;

class aifShellGeneralSection: public akwKeyword
{
public:
    aifShellGeneralSection(const QString& elset,  const kseCShellSection&,
                            const QString& orientationName,
                            const QString& elmentControlName, double offset,
                            const QString &stackDir);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    const QString elementControl, orientationName, elset, stackingDir;
    const kseCSectionCOW v6Section;
    double offset;
};

#endif /* aifShellGeneralSection_h */
