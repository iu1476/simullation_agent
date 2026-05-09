#ifndef odbLoadCase_h
#define odbLoadCase_h

// Begin local includes
#include <odbTypes.h>
// End local includes

// Forward declarations

class odbLoadCase 
{
public:
    // member access
    QString name() const;
 
    // methods

private:
    QString m_name;

public:   // undocumented and unsupported
    odbLoadCase();
    odbLoadCase(const QString& name);

    bool operator==(const odbLoadCase& rhs) const;
    bool operator!=(const odbLoadCase& rhs) const;

    void summaryValue1( QString & ) const {};
    void summaryValue2( QString & ) const {};
};

#endif // odbLoadCase_h
