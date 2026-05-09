/* -*- mode: c++ -*- */
#ifndef SAMTupleKeyword_h
#define SAMTupleKeyword_h


// Begin local includes

#include <SQTCAPI.h>
#include <SAMKeyword.h>
#include <SAMSequenceString.h>


/// Flags for tuple keyword options.
enum
{
    // Element type flags

    SAMTUPLE_TYPE_ANY,          ///< Any type is accepted.
    SAMTUPLE_TYPE_DEFAULT,      ///< Element type is the same as the tuple default type.
    SAMTUPLE_TYPE_INT,          ///< Element is an integer number.
    SAMTUPLE_TYPE_FLOAT,        ///< Element is a floating-point number.
    SAMTUPLE_TYPE_STRING,       ///< Element is a string.
    SAMTUPLE_TYPE_BOOL,         ///< Element is True or False.
    SAMTUPLE_TYPE_MASK = 0xFF,  ///< Mask for element types.

    // Element style

    SAMTUPLE_ALLOW_EMPTY = 0x0000, ///< Allow empty values for the element.
    SAMTUPLE_DEFAULT_IF_EMPTY = 0x0100, ///< Always substitute the default for an empty value.
    SAMTUPLE_EVALUATE = 0x0200, ///< Evaluate integer and float elements.
    SAMTUPLE_STYLE_DEFAULT = 0x0400, ///< Use tuple default element style.
    SAMTUPLE_STYLE_MASK = 0x0700  ///< Mask for element styles.
};


// The whole tuple is encoded in a string and is exchanged
// with the help of ID_SETSTRINGVALUE/ID_GETSTRINGVALUE commands.
//
// See afxC_SAMSequenceString for description of the tuple string
// syntax and for parsing support.
//
// For string elements, the widget must understand ID_GETSTRINGVALUE/
// ID_SETSTRINGVALUE commands. For non-string elements, the widget
// is free to handle either pair of commands:
//
// - ID_GETSTRINGVALUE/ID_SETSTRINGVALUE
// - ID_GETREALVALUE/ID_SETREALVALUE
// - ID_GETINTVALUE/ID_SETINTVALUE

/**
 * This class manages values which are sent as tuples in a command.
 *
 * Widgets used to edit the whole tuple should have their message ID
 * set to 0.
 * It is also possible to edit individual elements of the tuple.
 * In order to edit the N-th tuple element, the widget's message ID
 * should be set to N (N is 1-based).
 *
 */
class SQTCAPI SAMTupleKeyword : public SAMKeyword
{
    Q_OBJECT

public slots:
    void onCmdValue();
    void onUpdValue();

    void onCmdElement();
    void onUpdElement();

    void onCmdPrintSnippet();


public:

    /// Constructor.
    SAMTupleKeyword(
        SAMCommand* command,             ///< Host command.
        const QString& name,            ///< Keyword name.
        bool isRequired = false,       ///< TRUE if this keyword is a required argument.
        int minLength = 0,             ///< Minimum (and default) tuple length.
        int maxLength = -1,            ///< Maximum tuple length (-1 => unlimited).
        uint opts = 0                  ///< Options.
    );

    /// Destructor.
    ~SAMTupleKeyword();

public:

    // Overrides from SAMKeyword

    /// Returns the name of the tuple keyword type.
    QString getTypeName() const;

    /// Sets the keyword value to its default.
    void setValueToDefault(
        bool ignoreUnspecified = false   ///< Should ignore if default is an unspecified value.
    );

    /// Sets the keyword value to its previous value.
    void setValueToPrevious();

    /// Sets the keyword's previous value to its current value.
    void syncPreviousValue();

    /// Returns TRUE if the keyword value differs from its previous value.
    bool isValueChanged() const;

    /// Throws an exception if this keyword contains unacceptable data.
    void verify() const;


    // Element type


    /// Returns the type of one element.
    /// Will never return SAMTUPLE_TYPE_DEFAULT!
    uint getElementType(
        int index             ///< Element index.
    ) const;

    /// Sets the type of one element.
    void setElementType(
        int index,            ///< Element index.
        uint type             ///< New element type.
    );

    /// Returns the default type for elements.
    uint getDefaultType() const;

    /// Sets the default type for elements.
    void setDefaultType(
        uint type        ///< New default type.
    );


    // Element style

    /// Returns the style of one element.
    /// Will never return SAMTUPLE_STYLE_DEFAULT!
    uint getElementStyle(
        int index             ///< Element index.
    ) const;

    /// Sets the style of one element.
    void setElementStyle(
        int index,            ///< Element index.
        uint style            ///< New element style.
    );

    /// Returns the default style for elements.
    uint getDefaultStyle() const;

    /// Sets the default style for elements.
    void setDefaultStyle(
        uint style            ///< New default element style.
    );



    // Tuple length


    /// Returns the minimum length of this tuple.
    int getMinLength() const { return minLength; }

    /// Sets the minimum length of this tuple.
    void setMinLength(
        int length            ///< New minimum length.
    ) {
        minLength = length;
    }

    /// Returns the maximum length of this tuple, or -1 for unbounded length.
    int getMaxLength() const { return maxLength; }

    /// Sets the maximum length of this tuple.
    void setMaxLength(
        int length            ///< New maximum length, or -1 for unbounded length.
    ) {
        maxLength = length;
    }

    /// Sets the range of allowable tuple lengths.
    void setLengthRange(
        int minLength,        ///< New minimum length.
        int maxLength         ///< New maximum length, or -1 for unbounded length.
    );


    // Access functions


    /// Returns the length of the tuple.
    int getLength() const;


    /// Removes elements starting at the given index.
    void removeElements(
        int index,            ///< Starting index.
        int numCols           ///< Number of elements to remove.
    );

    /// Inserts elements starting at the given index.
    void insertElements(
        int index,               ///< Starting index.
        int numCols              ///< Number of elements to insert.
    );


    /// Converts a tuple element to a floating point; returns FALSE upon failure.
    bool getValueAsDouble(
        int index,            ///< Element index.
        double& out           ///< Place to store the value.
    ) const;

    /// Converts a tuple element to an integer; returns FALSE upon failure.
    bool getValueAsInt(
        int index,            ///< Element index.
        int& out              ///< Place to store the value.
    ) const;

    /// Converts a tuple element to an bool; returns FALSE upon failure.
    bool getValueAsBool(
        int index,            ///< Element index.
        bool& out             ///< Place to store the value.
    ) const;


    /// Sets the value of the tuple element; returns FALSE upon failure.
    bool setValue(
        int index,            ///< Element index.
        const QString& value   ///< New value.
    );

    /// Returns the value of a tuple element.
    QString getValue(
        int index             ///< Element index.
    ) const;


    /// Sets values for all tuple elements (use commas to separate values within the string).
    void setValues(
        const QString& values  ///< Tuple string with new values.
    );

    /// Returns a string containing values (separated by commas) of the tuple elements.
    const QString& getValues() const;

    /// Returns a string containing previous values.
    const QString& getPreviousValues() const;


    /// Sets the value substituted for a blank tuple element.
    bool setValueForBlank(
        int index,            ///< Element index.
        const QString& value   ///< New value.
    );

    /// Returns the value substituted for blank tuple element.
    QString getValueForBlank(
        int index             ///< Element index.
    ) const;


    /// Sets all values substituted for blanks for the tuple elements.
    void setValuesForBlanks(
        const QString& values  ///< Tuple string with values.
    );

    /// Returns a string containing values substituted for blanks for the tuple elements.
    const QString& getValuesForBlanks() const;


    /// Sets the default values for this tuple.
    void setDefaultValues(
        const QString& values  ///< Sequence string with default values.
    );

    /// Returns the default values for this tuple.
    const QString& getDefaultValues() const;


protected:

    // Overrides from SAMKeyword

    /// Returns the formatted string that represents the current
    /// keyword value in a command.
    QString getValueAsString() const;


    // Utility functions

    /// Returns the formatted value of the tuple element, suitable for
    /// placing in a command. If the element has SAMTUPLE_EVALUATE style
    /// and its contents are invalid, an exception will be thrown.
    QString getFormattedValue(
        int index             ///< Element index.
    ) const;


    // Overridables

    /// Returns TRUE if the two tuple element values compare equal (index is not used).
    virtual bool equal(
        int index,            ///< Element index (not used).
        const QString& a,      ///< First value.
        const QString& b       ///< Second value.
    ) const;


    // Data members

    int minLength;                    ///< Minimum length of the tuple.
    int maxLength;                    ///< Maximum length of the tuple.

    SAMSequenceString values;           ///< Current values.
    SAMSequenceString valuesForBlanks;  ///< Values substituted for blanks.
    QString defaultValues;             ///< Default values.

    int prevLength;                   ///< Previous length.
    SAMSequenceString prevValues;       ///< Previous values.

    uint defaultOptions;              ///< Default options for the tuple elements.
    uint* elemOptions;                ///< Array with specific element options.
    int  numElemOptions;              ///< Length of elemOptions array.

};

#endif  // #ifdef SAMTupleKeyword_h