/* -*- mode: c++ -*- */
#ifndef SAMColumnItems_h
#define SAMColumnItems_h


// Begin local includes
#include <SQTIAPI.h>
#include <QObject>
#include <QString>

class SAMTable;

enum
{
    SAM_COLUMNITEMS_SELECT_ROW = 0,              // Select whole table rows.
    SAM_COLUMNITEMS_IGNORE_QUOTES = 0x00000001,  // Ignore surrounding (double) quotes
                                                // during comparison.
    SAM_COLUMNITEMS_SORTED = 0x00000002   // Items in the table column are sorted.
};

/**
 * This class connects the selected items in a single column
 * of an SAMTable to a keyword (typically a tuple keyword).
 */
class SQTIAPI SAMColumnItems : public QObject
{
    Q_OBJECT

public slots:
    void onCmdGetStringValue(QString&);
    void onCmdSetStringValue(const QString&);

    void onCmdGetIntValue(int&);
    void onCmdSetIntValue(int);

public:

    /// Constructor.
    SAMColumnItems(
        SAMTable* table,                ///< Table to use.
        int     referenceColumn,      ///< Index of the reference column.
        uint    opts = 0              ///< Selection options (not used).
    );

    /// Constructor for use with a keyword.
    SAMColumnItems(
        int     referenceColumn,      ///< Index of the reference column.
        QObject* tgt = NULL,           ///< Message target.
        uint    sel = 0,              ///< Message ID.
        uint    opts = 0              ///< Selection options (not used).
    );

    /// Destructor.
    ~SAMColumnItems();

public:

    /// Sets the table reference column, whose selected items
    /// will be sent to the target.
    void setReferenceColumn(
        int index             ///< Table column index.
    );

    /// Returns the index of the table reference column.
    int getReferenceColumn() const;

    /// Sets the message target.
    void setTarget(
        QObject* tgt           ///< New message target.
    );

    /// Returns the message target.
    QObject* getTarget() const;

    /// Sets the message ID.
    void setSelector(
        uint sel              ///< New message ID.
    );

    /// Returns the message ID.
    uint getSelector() const;

protected:

    /// Returns the sequence string representing the current selection.
    QString getSelection() const;

    /// Returns the index of the single selection row.
    int getRowSelection() const;

    /// Sets the current selection.
    void setSelection(
        const QString& selection   ///< Sequence string with selected items.
    );

    /// Selects the item at the given index.
    void selectRow(
        int index             ///< Item index.
    );

    /// Selects the item at the given index.
    virtual void selectItem(
        int index             ///< Item index.
    );

    /// Deselects the item at the given index.
    virtual void deselectItem(
        int index             ///< Item index.
    );

    /// Checks whether the item at the given index is selected.
    virtual bool isItemSelected(
        int index             ///< Item index.
    ) const;

    int     column;     // 8, 2     ///< Reference column.
    QObject* target;    // 16, 2    ///< Message target.
    uint    messageId;  // 24, 6    ///< Message ID.
    SAMTable* table;    // 32, 4    ///< Currently processed table widget.
    uint    options;    // 40, 10   ///< Selection options.
};


#endif  // #ifdef SAMColumnItems_h