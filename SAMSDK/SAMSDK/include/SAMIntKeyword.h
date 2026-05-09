/* -*- mode: c++ -*- */
#ifndef SAMIntKeyword_h
#define SAMIntKeyword_h


// Begin local includes

#include <SQTCAPI.h>
#include <SAMKeyword.h>
#include <QString>


// Forward declarations

class SAMCommand;


// Constants

#define INT_DEFAULT INT_MIN


/**
 *  This class is designed for the command keywords that have integer values.
 */
class SQTCAPI SAMIntKeyword : public SAMKeyword
{
    Q_OBJECT

public:

    /// Constructor.
    SAMIntKeyword(
        SAMCommand* command,              ///< Host command.
        const QString& name,             ///< Keyword name.
        bool isRequired = false,        ///< TRUE if the keyword is a required argument of the command.
        int defaultValue = INT_DEFAULT, ///< Default value.
        bool evalExpression = true      ///< TRUE if the keyword supports expression evaluation.
    );

    /// Destructor.
    virtual ~SAMIntKeyword();

public:

    /// Returns the name of the keyword type.
    virtual QString getTypeName() const;

    /// Sets the keyword's current value.
    virtual void setValue(
        int newValue                    ///< New value.
    );

    /// Returns the keyword's current value.
    int getValue() const { return value; }

    /// Returns the keyword's previous value.
    int getPreviousValue() const { return prevValue; }

    /// Sets the keyword's default value.
    virtual void setDefaultValue(
        int defaultValue                ///< Default value.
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
    void onCmdValue(int val);

public:

    /// Returns the text string that represents the keyword's current value.
    virtual QString getValueAsString() const;

    // Data members

    int value;         ///< Current value.
    int defValue;      ///< Default value.
    int prevValue;     ///< Previous value.

    bool supportEval;  ///< true if the keyword supports expression evaluation.
    bool evalError;    ///< true if the input text is not a valid integer.
    QString origText; ///< Original input text string (non-empty only when the input text is not a valid integer).
};


#endif  // #ifdef SAMIntKeyword_h