#ifndef odbSection_h
#define odbSection_h
///////////////////////////////////////////////////////////////////////////////
// odbSection
//

// Begin local includes
#include <cowArrayCOW.h>
#include <odbTypes.h>
#include <kseCSectionShortcut.h>
// Forward declarations
class kseCSection;

class odbSection
{
public:
    odbSection(const kseCSectionShortcut& shortcut);
    odbSection();
    virtual odbSection* Copy() const;
    virtual ~odbSection();
    kseCSectionShortcut Shortcut() const { return shortcut; }

    bool hasValue() const { return shortcut.HasValue(); }

    QString name() const 
    {
        if (hasValue()) return shortcut.Name();
        else return QString();
    }

    static unsigned int typeIdentifier();
    unsigned int subTypeIdentifier() const;

protected:
    kseCSectionShortcut shortcut;
};

COWARRAYCOW2_DECL(odbSection, cowVirtual);

#endif // odbSection_h
