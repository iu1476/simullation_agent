/* -*- mode: c++ -*- */
#ifndef SAMStringKeyword_h
#define SAMStringKeyword_h


// Begin local includes
#include <SAMKeyword.h>


// Forward declarations
class SAMCommand;

/**
 *  This class is designed for the command keywords that have text string
 *  values.
 */
class SQTCAPI SAMStringKeyword : public SAMKeyword
{
    Q_OBJECT

public:
    /// Constructor.
    SAMStringKeyword(
        SAMCommand* command,              ///< Host command.
        const QString& name,             ///< Keyword name.
        bool isRequired = false,        ///< TRUE if the keyword is a required argument of the command.
        const QString& defaultValue = "" ///< Default value.
    );

    /// Destructor.
    virtual ~SAMStringKeyword();

public:
    virtual void onCmdValue(const QString& newVal);
public:

    /// Returns the name of the keyword type.
    virtual QString getTypeName() const;

    /// Sets the keyword's current value.
    virtual void setValue(
        const QString& newValue        ///< New value.
    );

    /// Returns the keyword's current value.
    QString getValue() const;

    /// Returns the keyword's previous value.
    QString getPreviousValue() const { return prevValue; }

    /// Sets the keyword's default value.
    virtual void setDefaultValue(
        const QString& defaultValue    ///< Default value.
    );

    /// Sets the keyword value to its default.
    virtual void setValueToDefault(
        bool ignoreUnspecified = false   ///< Ignore setting the value if the default is unspecified.
    );

    /// Sets the keyword value to its previous value.
    virtual void setValueToPrevious();

    /// Sets the keyword's previous value to its current value.
    virtual void syncPreviousValue();

    /// Returns TRUE if the keyword value differs from its previous value.
    virtual bool isValueChanged() const;

    /// Throws an exception if this keyword contains unacceptable data.
    virtual void verify() const;

protected:

    /// Returns the text string that represents the keyword's current value.
    virtual QString getValueAsString() const;

    // Data members
    QString value;                     ///< 72, 9; 80, 10 Current value.
    QString defValue;                  ///< 88, 11; 96, 12 Default value.
    QString prevValue;                 ///< 104, 13; 112, 14 Base value (previous value).
};


#endif  // #ifdef SAMStringKeyword_h