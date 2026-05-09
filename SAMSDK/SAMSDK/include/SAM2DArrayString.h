/* -*- mode: c++ -*- */
#ifndef SAM2DArrayString_h
#define SAM2DArrayString_h


// Begin local includes
#include <SQTCAPI.h>
#include <SAMSequenceString.h>


/**
 * This class supports parsing and modification of strings
 * containing sequences of rows of elements separated with some
 * separator character. Rows are wrapped between parentheses ().
 * If a row is empty or has only one element, then it does
 * not have to be wrapped in ().
 *
 * Rows are sequence strings (see afxC_AFXSequenceString) and
 * follow the same syntax rules as AFXSequenceString objects.
 * Row elements may contain separator characters, provided that
 * the separators appear between matching pairs of:
 * (), {}, [], "" or ''. Elements that are supposed to contain
 * non-matching pairs of the above must be wrapped in '' or "".
 *
 * This class was created with the aim of supporting Python
 * expressions in 2D arrays (sequences of sequences).
 */
class SQTCAPI SAM2DArrayString
{
public:

    /// Constructor.
    SAM2DArrayString(
        const QString &value = "",     ///< String with initial array values.
        QChar sep = ',',               ///< Separator character for rows.
        const QString &format = "(,)"  ///< Format for rows.
    );

    /// Destructor.
    ~SAM2DArrayString();

    /// Copy constructor.
    SAM2DArrayString( const SAM2DArrayString & );

    /// Assignment.
    SAM2DArrayString & operator = ( const SAM2DArrayString & );

    /// Returns the row separator character.
    QChar getRowSeparator() const;

    /// Returns the number of rows in this array.
    int getNumRows() const;

    /// Returns the number of columns in the given row.
    int getNumColumns(
        int index = 0         ///< Row index.
    ) const;

    /// Checks whether this object contains valid data (without syntax errors).
    bool isValidArray() const;

    /// Sets the contents of the array row.
    bool setRowContentString(
        int row,                      ///< Row index.
        const QString &seq,            ///< Sequence with elements.
        bool replaceAll = false       /**< If false (default), leading and trailing
                                           spaces will be preserved, otherwise, all
                                           space between row separators will be replaced
                                           with the new value. */
    );

    /// Returns a string with the contents of the array row.
    QString getRowContentString(
        int row               ///< Row index.
    ) const;

    /// Returns the position of the beginning character of the array row.
    int getRowPosition(
        int row               ///< Row index.
    ) const;

    /// Returns the length in characters of the array row.
    int getRowLength(
        int row               ///< Row index.
    ) const;

    /// Inserts rows into this object.
    bool insertRows(
        int index,            ///< Index to insert at.
        int numRows,          ///< Number of rows to insert.
        const QString &row     ///< Sequence string to be inserted for the new rows.
    );

    /// Removes rows.
    void removeRows(
        int index,            ///< Starting index.
        int numRows           ///< Number of rows to remove.
    );

    /// Inserts columns into this object.
    bool insertColumns(
        int index,              ///< Index to insert at.
        int numCols,            ///< Number of columns to insert.
        const QString &elem = "" ///< Element to be inserted for the new columns.
    );

    /// Removes columns.
    void removeColumns(
        int index,            ///< Starting index.
        int numCols           ///< Number of columns to remove.
    );

    /// Sets the value of the array element.
    bool setValue(
        int row,                      ///< Row index.
        int col,                      ///< Column index.
        const QString &value,          ///< New value.
        bool replaceAll = false       /**< If false (default), leading and trailing
                                           spaces will be preserved, otherwise, all
                                           space between separators will be replaced
                                           with the new value. */
    );

    /// Returns the value of the array element.
    QString getValue(
        int row,              ///< Row index.
        int col               ///< Column index.
    ) const;

    /// Sets the value as a packaged string.
    void setStringValue(
        int row,
        int col,
        const QString &value,
        QChar quote = '\'',
        bool replaceAll = false
    );

    /// Returns the packaged string value.
    QString getStringValue(
        int row,
        int col,
        QChar quote = '\''
    ) const;

    /// Returns the position in the content string of the beginning character
    /// of the array element.
    int getPosition(
        int row,              ///< Row index.
        int col               ///< Column index.
    ) const;

    /// Returns the length in characters of the array element.
    int getLength(
        int row,              ///< Row index.
        int col               ///< Column index.
    ) const;

    /// Resets all values for the array elements.
    void setContentString(
        const QString &content  ///< Array string with new values.
    );

    /// Returns a string containing values of the array elements.
    const QString &getContentString() const;


    /// Converts a string to a packaged string.
    static QString package( const QString &text, QChar quote = '\'' )
    {
        return SAMSequenceString::package( text, quote );
    }

    /// Converts a packaged string to its string value.
    static QString unpackage( const QString &text, QChar quote = '\'' ) 
    {
        return SAMSequenceString::unpackage( text, quote );
    }

protected:

    /// Extends rows array.
    void extend( int oldLength, int newLength );

    /// Wrap the string in parentheses.
    QString wrap( const QString &str ) const;

    SAMSequenceString    top;  // 0,  ///< Top-level sequence of rows.
    SAMSequenceString  *rows;  // 40, 5 ///< Array with row sequences.

    QChar rowOpen;     // 48       ///< Character opening a row.
    QChar rowClose;    // 49       ///< Character closing a row.
    QChar elementSeparator; // 50  ///< Separator for row elements.
};


#endif  // #ifdef afxC_SAM2DArrayString_h
