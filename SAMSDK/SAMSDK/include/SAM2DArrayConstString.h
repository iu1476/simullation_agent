/* -*- mode: c++ -*- */
#ifndef SAM2DArrayConstString_h
#define SAM2DArrayConstString_h


// Begin local includes

#include <SQTCAPI.h>
#include <SAMSequenceString.h>


/**
 * This class supports parsing of strings
 * containing sequences of rows of elements separated with some
 * separator character. Rows are wrapped between parentheses ().
 * If a row is empty or has only one element, then it does
 * not have to be wrapped in ().
 *
 * This class unlike SAM2DArrayString does not allow modifications
 * to the string, but is significantly faster in parsing.
 *
 * Rows are sequence strings (see afxC_SAMSequenceString) and
 * follow the same syntax rules as SAMSequenceString objects.
 * Row elements may contain separator characters, provided that
 * the separators appear between matching pairs of:
 * (), {}, [], "" or ''. Elements that are supposed to contain
 * non-matching pairs of the above must be wrapped in '' or "".
 *
 * This class was created with the aim of supporting Python
 * expressions in 2D arrays (sequences of sequences).
 */
class SQTCAPI SAM2DArrayConstString : protected SAMSequenceString
{
public:

    /// Constructor.
    SAM2DArrayConstString(
        const QString& value = "",     ///< String with initial array values.
        QChar sep = ',',               ///< Separator character for rows
        const QString& format = "(,)"  ///< Format for rows.
    );

    /// Destructor.
    ~SAM2DArrayConstString();

    /// Copy constructor.
    SAM2DArrayConstString(const SAM2DArrayConstString&);

    /// Assignment.
    SAM2DArrayConstString& operator = (const SAM2DArrayConstString&);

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

    /// Returns the value of the array element.
    QString getValue(
        int row,              ///< Row index.
        int col               ///< Column index.
    ) const;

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

    /// Returns a string containing values of the array elements.
    const QString& getContentString() const;

protected:

    static bool parse2DArray(
        const QChar* val,
        int valLen,
        QChar rowSeparator,
        QChar elemSeparator,
        QChar rowOpen,
        QChar rowClose,
        int* numRows,
        int* rowPos,
        int* numElems,
        int* elemPos
    );

    void setContentString(const QString& text);

    QChar rowOpen;                 ///< 40, 40 Character opening a row.
    QChar rowClose;                ///< 41, 41 Character closing a row.
    QChar elementSeparator;        ///< 42, 42 Separator for row elements.

    int* elemPosition;        ///< 48, 6 Array with [pos,len,pos,len, ... ] of elements
    int* firstElement;        ///< 56, 7 Array with elemPosition indices of first elements in rows
};


#endif  // #ifdef afxC_SAM2DArrayConstString_h