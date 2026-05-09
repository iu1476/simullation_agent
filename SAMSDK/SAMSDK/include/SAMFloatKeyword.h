/* -*- mode: c++ -*- */
#ifndef SAMFloatKeyword_h
#define SAMFloatKeyword_h


// Begin local includes

#include <SQTCAPI.h>
#include <SAMKeyword.h>

#include <QString>

#ifdef SAM_FOR_GCH
#include <cfloat>
#endif
// Forward declarations

class SAMCommand;


// Constants

#define FLOAT_DEFAULT  FLT_MAX
#define DOUBLE_DEFAULT DBL_MAX


/**
 *  This class is designed for the command keywords that have
 *  floating-point values.
 */
class SQTCAPI SAMFloatKeyword : public SAMKeyword
{
    Q_OBJECT

public:
    /// Constructor.
    SAMFloatKeyword(
        SAMCommand* command,                  ///< Host command.
        const QString& name,                 ///< Keyword name.
        bool isRequired = false,            ///< TRUE if the keyword is a required argument of the command.
        double defaultValue = FLOAT_DEFAULT,///< Default value.
        int precision = 6                   ///< Precision for converting the keyword's floating-point value to a text string.
    );

    /// Destructor.
    virtual ~SAMFloatKeyword();

public:

    /// Returns the name of the keyword type.
    virtual QString getTypeName() const;

    /// Sets the keyword's current value.
    virtual void setValue(
        double newValue               ///< New value.
    );

    /// Sets the keyword's current value.
    virtual void setValue(
        const QString& newValue        ///< New value.
    );

    /// Returns the keyword's current value, or zero if the content expression
    /// is invalid.
    double getValue() const;

    /// Returns the keyword's previous value.
    double getPreviousValue() const;

    /// Sets the keyword's default value.
    virtual void setDefaultValue(
        double defaultValue           ///< Default value.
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

    /// Sets the precision that is used for converting the keyword's
    /// floating-point value to a text string.
    void setPrecision(int precision);

    /// Returns the precision that is used for converting the keyword's
    /// floating-point value to a text string.
    int getPrecision() const { return m_precision; }

public slots:
    // Message handlers
    void onCmdValue(const QString& val);

public:
    /// Returns the text string that represents the keyword's current value.
    virtual QString getValueAsString() const;

    // Data members
    int m_precision;                     ///< Precision.
    QString value;                       ///< Current value.
    QString defValue;                    ///< Default value.
    QString prevValue;                   ///< Base value (previous value).
};


#endif  // #ifdef afxC_SAMFloatKeyword_h