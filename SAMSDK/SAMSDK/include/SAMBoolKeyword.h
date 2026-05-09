/* -*- mode: c++ -*- */
#ifndef SAMBoolKeyword_h
#define SAMBoolKeyword_h


// Begin local includes

#include <SQTCAPI.h>
#include <SAMKeyword.h>

#include <QString>


// Forward declarations

class SAMCommand;


// Constants


/**
 *  This class is designed for the command keywords that have
 *  floating-point values.
 */
class SQTCAPI SAMBoolKeyword : public SAMKeyword
{
    Q_OBJECT

public:
    /// Flags for the type of the boolean.
    enum Type
    {
        ON_OFF,       ///< Keyword value will be ON or OFF.
        TRUE_FALSE    ///< Keyword value will be TRUE or FALSE.
    };

    /// Constructor.
    SAMBoolKeyword(
        SAMCommand* command,                  ///< Host command.
        const QString& name,                 ///< Keyword name.
        Type booleanType = ON_OFF,    ///< Type of boolean used in the command.
        bool isRequired = false,            ///< TRUE if the keyword is a required argument of the command.
        bool defaultValue = false       ///< Default value.
    );

    /// Destructor.
    virtual ~SAMBoolKeyword();

public:

    /// Returns the name of the keyword type.
    virtual QString getTypeName() const;

    /// Sets the keyword's current value.
    virtual void setValue(
        bool newValue               ///< New value.
    );

    /// Sets the keyword's current value.
    virtual void setValue(
        const QString& newValue        ///< New value.
    );

    /// Returns the keyword's current value, or zero if the content expression
    /// is invalid.
    bool getValue() const;

    /// Returns the keyword's previous value.
    bool getPreviousValue() const;

    /// Gets the boolean value (TRUE or FALSE) from a string.
    bool evaluateStringValue(
        const QString& valueString ///< String to evaluate.
    );

    /// Sets the keyword's default value.
    virtual void setDefaultValue(
        bool defaultValue           ///< Default value.
    );

    /// Sets the keyword's default value.
    virtual void setDefaultValue(
        const QString& defaultValue    ///< Default value.
    );

    /// Sets the keyword value to its default.
    virtual void setValueToDefault(
        bool ignoreUnspecified = false  ///< Ignore setting the value if the default is unspecified.
    );

    /// Sets the keyword value to its previous value.
    virtual void setValueToPrevious();

    /// Sets the keyword's previous value to its current value.
    virtual void syncPreviousValue();

    /// Returns TRUE if the keyword value differs from its previous value.
    virtual bool isValueChanged() const;

    /// Throws an exception if this keyword contains unacceptable data.
    virtual void verify() const;

public slots:
    // Message handlers
    void onCmdValue(const QString& val);

public:
    /// Returns the text string that represents the keyword's current value.
    virtual QString getValueAsString() const;

    // Data members
    bool value;                       ///< Current value.
    bool defValue;                    ///< Default value.
    bool prevValue;                   ///< Base value (previous value).
    Type   type;                      ///< Type of strings used in the command.
};


#endif  // #ifdef SAMBoolKeyword_h