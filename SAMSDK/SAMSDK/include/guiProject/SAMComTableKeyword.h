/* -*- mode: c++ -*- */
#ifndef SAMComTableKeyword_h
#define SAMComTableKeyword_h


// Begin local includes
#include <SQTIAPI.h>
#include <SAMKeyword.h>
#include <SAM2DArrayString.h>

/// Flags for table options.
enum
{
    // Column type flags

    SAMTABLE_TYPE_ANY,          ///< Any type is accepted.
    SAMTABLE_TYPE_DEFAULT,      ///< Column type is the same as the table default type.
    SAMTABLE_TYPE_INT,          ///< Column stores integer numbers.
    SAMTABLE_TYPE_FLOAT,        ///< Column stores floating-point numbers.
    SAMTABLE_TYPE_STRING,       ///< Column stores string values.
    SAMTABLE_TYPE_BOOL,         ///< Column stores True or False.
    SAMTABLE_TYPE_MASK = 0xFF,  ///< Mask for column types.

    // Column style

    SAMTABLE_ALLOW_EMPTY = 0x0000, ///< Allow empty values for the column elements.
    SAMTABLE_DEFAULT_IF_EMPTY = 0x0100, ///< Always substitute the default for empty values.
    SAMTABLE_EVALUATE = 0x0200, ///< Evaluate integer and float elements.
    SAMTABLE_STYLE_DEFAULT = 0x0400, ///< Use table default column style.
    SAMTABLE_STYLE_MASK = 0x0700  ///< Mask for column styles.
};


// For other widgets, there is an interface where the table contents
// are encoded in a string. Widgets using this interface should have
// their message ID set to SAMComTableKeyword::ID_VALUE and should respond
// to ID_SETSTRINGVALUE and ID_GETSTRINGVALUE commands.
//
// See SAM2DArrayString for description of the table string
// syntax and for parsing support.
//
// This class also supports editing of individual rows of the table. Widgets
// used to edit the (1-based) N-th row should have their message ID set to
// N. Rows are encoded in a string and exchanged with the help of
// ID_SETSTRINGVALUE and ID_GETSTRINGVALUE commands.
//
// See SAMSequenceString for description of the row string
// syntax and for parsing support.

/**
 * This class manages values which are sent as tables in a command.
 */
class SQTIAPI SAMComTableKeyword : public SAMKeyword
{
    Q_OBJECT

public:

    /// Constructor.
    SAMComTableKeyword(
        SAMCommand* command,            ///< Host command.
        const QString& name,           ///< Keyword name.
        bool isRequired = false,      ///< true if this keyword is a required argument.
        int minLength = 0,            ///< Minimum (and default) row length.
        int maxLength = -1,           ///< Maximum row length (-1 => unlimited).
        uint opts = 0                 ///< Options.
    );

    /// Destructor.
    ~SAMComTableKeyword();

public:

    // Overrides from SAMKeyword

    /// Returns the name of the table keyword type.
    QString getTypeName() const;

    /// Sets the keyword value to its default.
    void setValueToDefault(
        bool ignoreUnspecified = false   ///< Should ignore if default is an unspecified value.
    );

    /// Sets the keyword value to its previous value.
    void setValueToPrevious();

    /// Sets the keyword's previous value to its current value.
    void syncPreviousValue();

    /// Returns true if the keyword value differs from its previous value.
    bool isValueChanged() const;

    /// Throws an exception if this keyword contains unacceptable data.
    void verify() const;


    // Column type
    /// Returns the type of the column elements.
    /// Will never return SAMTABLE_TYPE_DEFAULT!
    uint getColumnType(
        int index             ///< Column index.
    ) const;

    /// Sets the type of the column elements.
    void setColumnType(
        int index,            ///< Column index.
        uint type             ///< New column type.
    );

    /// Returns the default type for the table elements.
    uint getDefaultType() const;

    /// Sets the default type for table elements.
    void setDefaultType(
        uint type        ///< New default type.
    );


    // Column style

    /// Returns the style of the column elements.
    /// Will never return SAMTABLE_STYLE_DEFAULT!
    uint getColumnStyle(
        int index             ///< Column index.
    ) const;

    /// Sets the style of the column elements.
    void setColumnStyle(
        int index,            ///< Column index.
        uint style            ///< New column style.
    );

    /// Returns the default style for the table elements.
    uint getDefaultStyle() const;

    /// Sets the default style for the table elements.
    void setDefaultStyle(
        uint style            ///< New default style.
    );


    // Row length


    /// Returns the minimum number of columns.
    int getMinNumColumns() const { return minLength; }

    /// Sets the minimum number of columns.
    void setMinNumColumns(
        int length            ///< New minimum length.
    ) {
        minLength = length;
    }

    /// Returns the maximum number of columns, or -1 for unbounded.
    int getMaxNumColumns() const { return maxLength; }

    /// Sets the maximum number of columns.
    ///< New maximum number of columns, or -1 for unbounded.
    void setMaxNumColumns(int length) 
    {
        maxLength = length;
    }

    /// Sets the allowable range for the number of columns.
    void setNumColumnsRange(
        int minLength,        ///< New minimum number of columns.
        int maxLength         ///< New maximum number of columns, or -1 for unbounded.
    );


    // Access functions


    /// Returns the number of rows in the table.
    int getNumRows() const;

    /// Returns the number of columns in the row.
    int getNumColumns(
        int row               ///< Row index.
    ) const;


    /// Removes rows starting at the given index.
    void removeRows(
        int index,            ///< Starting index.
        int numRows           ///< Number of rows to remove.
    );

    /// Inserts rows starting at the given index.
    void insertRows(
        int index,            ///< Starting index.
        int numRows           ///< Number of rows to insert.
    );


    /// Removes columns starting at the given index.
    void removeColumns(
        int index,            ///< Starting index.
        int numColumns        ///< Number of columns to remove.
    );

    /// Inserts columns starting at the given index.
    void insertColumns(
        int index,               ///< Starting index.
        int numColumns           ///< Number of columns to insert.
    );


    /// Returns a table element value as a floating point.
    bool getValueAsDouble(
        int row,              ///< Row index.
        int column,           ///< Column index.
        double& out           ///< Place to store the value.
    ) const;

    /// Returns a table element value as an integer.
    bool getValueAsInt(
        int row,              ///< Row index.
        int column,           ///< Column index.
        int& out              ///< Place to store the value.
    ) const;

    /// Returns a table element value as a bool.
    bool getValueAsBool(
        int row,              ///< Row index.
        int column,           ///< Column index.
        bool& out             ///< Place to store the value.
    ) const;

    /// Sets the value of a table element.
    bool setValue(
        int row,              ///< Row index.
        int column,           ///< Column index.
        const QString& value   ///< New value.
    );

    /// Returns the value of a table element.
    QString getValue(
        int row,              ///< Row index.
        int column            ///< Column index.
    ) const;


    /// Sets the contents of a table row.
    bool setRow(
        int row,              ///< Row index.
        const QString& seq     ///< Sequence with elements.
    );

    /// Returns a string with the contents of a table row.
    QString getRow(
        int row               ///< Row index.
    ) const;



    /// Sets all values for the table elements.
    void setValues(
        const QString& values  ///< Table string with new values.
    );

    /// Returns a string containing values of the tuple elements.
    /// as entered by the user.
    const QString& getValues() const;

    /// Returns a string containing previous values.
    const QString& getPreviousValues() const;


    /// Sets the element value substituted for blank for the column.
    bool setValueForBlank(
        int column,           ///< Column index.
        const QString& value   ///< New value.
    );

    /// Returns the element value substituted for blank for the column.
    QString getValueForBlank(
        int column            ///< Column index.
    ) const;

    /// Sets the values substituted for blanks for all table columns.
    void setValuesForBlanks(
        const QString& values  ///< String containing comma-separated values.
    );

    /// Returns a string with values substituted for blanks for all table columns.
    const QString& getValuesForBlanks() const;


    /// Sets the default values for this table.
    void setDefaultValues(
        const QString& values  ///< Sequence string with default values.
    );

    /// Returns the default values for this table.
    const QString& getDefaultValues() const;

protected:

    // Overrides from SAMKeyword

    /// Returns the formatted string that represents the current
    /// keyword value in a command.
    QString getValueAsString() const;


    // Utility functions

    /// Returns the formatted value of the table element, suitable for
    /// placing in a command. If the element has SAMTABLE_EVALUATE style,
    /// and its contents are invalid, an exception will be thrown.
    QString getFormattedValue(
        int row,              ///< Row index.
        int column            ///< Column index.
    ) const;


    // Overridables

    /// Returns true if the two table element values compare equal (index not used).
    virtual bool equal(
        int index,            ///< Element index (not used).
        const QString& a,      ///< First value.
        const QString& b       ///< Second value.
    ) const;


    // Data members
    int minLength;                    // 72, 18 ///< Minimum length of the table row.
    int maxLength;                    // 76, 19 ///< Maximum length of the table row.

    uint            version;          // 80, 20 ///< Version of the current values.
    SAM2DArrayString  values;           // 88, ///< Current values.
    SAMSequenceString valuesForBlanks;  // 144, ///< Values for blanks in the table columns.
    QString          defaultValues;    // 184, 23; 192, 24 ///< Default values.
    SAM2DArrayString  prevValues;       ///< 200, Previous values.

    uint defaultOptions;              // 256, 64 ///< Default options for the table elements.
    uint* colOptions;                 // 264, 33 ///< Array with specific column options.
    int  numColOptions;               // 272, 68 ///< Length of colOptions array.
};


#endif  // #ifdef SAMComTableKeyword_h