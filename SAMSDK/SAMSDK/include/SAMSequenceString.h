/* -*- mode: c++ -*- */
#ifndef SAMSequenceString_h
#define SAMSequenceString_h


// Begin local includes
#include <SQTCAPI.h>
#include <QString>


// Elements may also contain separator
// QCharacters, provided that the separators appear between
// matching pairs of:  (), {}, [], "" or ''.
//
// Sequences containing non-matching QCharacters listed above
// are invalid. Elements that are supposed to contain
// such QCharacters must be wrapped in '' or "".
//
// This class was created with the aim of supporting Python
// expressions in sequences.

/**
 * This class supports parsing and modification of strings
 * containing sequences of elements separated with some
 * separator QCharacter.
 */
class SQTCAPI SAMSequenceString
{
public:
    static const QString& EmptyString();

    /// Constructor.
    SAMSequenceString(
        const QString& value = EmptyString(),  ///< String with initial sequence values.
        QChar sep = ','                        ///< Separator QCharacter for sequence elements.
    );

    /// Destructor.
    ~SAMSequenceString();

    /// Undefined copy constructor (this class has no copy semantics).
    SAMSequenceString(const SAMSequenceString&);

    /// Undefined assignment operator (this class has no copy semantics).
    SAMSequenceString& operator = (const SAMSequenceString&);


    /// Returns TRUE if this object contains a valid sequence.
    bool isValidSequence() const { return position ? true : false; }

    /// Returns the element separator QCharacter.
    QChar getElementSeparator() const { return separator; }

    /// Sets the element separator QCharacter.
    ///< Separator QCharacter.
    void setElementSeparator(QChar sep);

    /// Returns the number of elements in this sequence.
    int getNumElements() const { return length; }

    /// Sets the value of a sequence element.
    bool setValue(
        int index,                    ///< Element index.
        const QString& value,          ///< New value.
        bool replaceAll = false       ///< If FALSE (default), leading and trailing
                                        ///< spaces will be preserved, otherwise, all
                                        ///< space between separators will be replaced
                                        ///< with the new value.
    );

    /// Returns the value of a sequence element.
    ///< Element index.
    QString getValue(int index) const;

    /// Sets the value as a packaged string.
    void setStringValue(
        int index,                ///< Element index.
        const QString& value,      ///< Value.
        QChar quote = '\'',        ///< Quote QCharacter.
        bool replaceAll = false   ///< Specify TRUE to replace all occurrences.
    );

    /// Returns the packaged string value.
    QString getStringValue(
        int index,            ///< Element index.
        QChar quote = '\''     ///< Quote QCharacter.
    ) const;

    /// Returns the position in the content string of the beginning QCharacter
    /// of the sequence element.
    int getPosition(
        int index             ///< Element index.
    ) const;

    /// Returns the length in QCharacters of a sequence element.
    int getLength(
        int index             ///< Element index.
    ) const;

    /// Inserts many copies of an element.
    bool insert(
        int index,            ///< Element index at which inserting begins.
        int numElements,      ///< Number of elements to insert.
        const QString& val     ///< Value for the new elements.
    );

    /// Removes elements starting at the given index.
    void remove(
        int index,            ///< Element index at which removal begins.
        int numElements       ///< Number of elements to remove.
    );

    /// Resets all values for the sequence elements.
    void setContentString(
        const QString& seqstr  ///< Sequence string with new values.
    );

    /// Returns a string containing values of the sequence elements.
    const QString& getContentString() const { return values; }

    /// Returns a packaged string generated from a string.
    static QString package(QString text, QChar quote = '\'');

    /// Converts a packaged string to its string value.
    static QString unpackage(QString text, QChar quote = '\'');

    /// Returns a string containing the first n elements.
    static QString getFirstElements(
        const QString& text,
        int n,
        QChar sep = ','
    );

protected:

    /// Parses the sequence string. Returns the number of parsed QCharacters
    /// (including the end of string), or 0 in case of an error.
    static int parseSequence(
        const QChar* val,      ///< Sequence string to be parsed.
        int valLen,           ///< Length of the sequence string.
        QChar eos,             ///< End-of-string QCharacter
        QChar sep,             ///< Separator QCharacter.
        int* n,               ///< Place to store the number of sequence elements.
                                ///< If non-zero on input, specifies maximum
                                ///< number of elements to consider.
        int* pos = 0          ///< Array to store positons of separators
                                ///< and position of the string end.
    );

    /// Sets the position of the sequence element.
    void setPosition(
        int index,            ///< Element index.
        int position          ///< New position within the string.
    );

    /// Sets the length of the sequence element.
    void setLength(
        int index,            ///< Element index.
        int length            ///< New length (in QCharacters).
    );

    /// Adjusts the position and length of the element to trim leading
    /// and trailing white spaces.
    void trimWhiteSpace(
        int index             ///< Element index.
    );

    /// Forces the content string to contain a tuple with the given number of elements.
    void forceNumElements(
        int num,              ///< New number of elements.
        const QString& fill    ///< String to insert in empty spaces.
    );

    // Data are stored as a string containing separator-separated
    // elements, for example: "1.02, 0.0, 23".

    QChar separator;         ///< 0, 0 Separator for sequence elements.
    QString values;            ///< 8, 1; 16, 2 Current values.

    // Information gathered by parsing procedure

    int    length;            ///< 24, 6 Current tuple length.
    int* position;         ///< 32, 4 Array with [pos,length,pos,length,...] of elements.
};


#endif  // #ifdef afxC_SAMSequenceString_h