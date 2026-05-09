/* -*- mode: c++ -*- */
#ifndef gutNonPropManagerTable_h
#define gutNonPropManagerTable_h


// Begin Local Includes
#include <SVAGMODGAPI.h>
#include <SAMTable.h>

class SVAGMODGAPI gutNonPropManagerTable : public SAMTable
{
    Q_OBJECT

public:
    /// Constructor.
    gutNonPropManagerTable(QWidget* p,        ///< Parent widget.
        int numVisRows,           ///< Number of rows to display.
        int numVisColumns,        ///< Number of columns to display.
        int numRows,              ///< Total number of rows including leading rows.
        int numColumns,           ///< Total number of columns including leading columns.
        int pCriteria=-1          ///< disabled by default
    );

    /// Destructor
    virtual ~gutNonPropManagerTable();

    /*
    int onCellSelected(QObject*, uint, void*);
    */
    void onCmdGetStringValue(QString&);

    /*todo
    // Interface for indenting cells
    void setItemPadLeft( int row, int col, int pad );
    int getItemPadLeft( int row, int col );

    // Quietly sets left margin without requesting repaint
    void quietSetMarginLeft( int ml );
    */
protected:

    /*todo
    /// Function to create a table item
    virtual QTableWidgetItem* createItem(const QString& text, QIcon* icon, void* ptr);
    */
    /// Fills the table with items from the array string.
    virtual bool setItemsFromArrayString(const QString &arrstr);
  
private:
    QColor suppressedColor;
    QColor normalColor;  
    QColor bgColor;
    int padCriteria;
};


#endif  // #ifdef gutNonPropManagerTable_h
