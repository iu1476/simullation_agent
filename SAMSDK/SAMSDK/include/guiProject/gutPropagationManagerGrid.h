/* -*- mode: c++ -*- */
#ifndef gutPropagationManagerGrid_h
#define gutPropagationManagerGrid_h
//
// Includes
//

// Begin local includes
#include <SAMTable.h>

#include <cow2DArrayString.h>
#include <cowListString.h>
#include <cowListBool.h>
#include <mdlPropagationStatus.h>
//#include <QAbstractButton>

// Forward declarations

class gutPropagationManagerDB;


// 1st column in newStatuses matrix lists type information
// that column is not needed here
#define GRID_FIRST_COLUMN 1
#define GRID_DEF_COL_WIDTH 80
#define GRID_CELL_MARGIN 5


class gutPropagationManagerGrid : public QObject
{
    Q_OBJECT
public:
    gutPropagationManagerGrid(
        gutPropagationManagerDB* theOwner,
        QWidget* parent
    );

    ~gutPropagationManagerGrid();


    //
    // Note: We need to define this enum in this class because there is no
    // generalization of the LoadStatus, InteractionStatus, etc. in the 'com'
    // classes.

    // Methods used by gutPropagationManagerDB
    void SetContents(
        const cow2DArrayString& statuses, 
        const cowListString& eos,
        const cowListString& steps, 
        const cowListBool& stepSuppressionList
    );

    void SelectCell(int row, int column);

    // Access to the internal state
    bool CellSelected() { return cellSelected; }
    int SelectedStepPos() const { return selectedCol < 2 ? 0 : selectedCol - 2; } //adjust for columns to the left of status
    QString SelectedStep() const;
    int SelectedRow() const { return selectedRow; };
    int SelectedCol() const { return selectedCol; };
    QString SelectedEO() const;
    mdlPropagationStatusEnm SelectedStatus() const;
    mdlPropagationStatusEnm CellStatus(int row, int col) const;

    SAMTable* Grid() { return grid; }

    const cowListBool& StepSuppressionList() const { return stepSuppressionList; }
    const cow2DArrayString& Statuses() { return statuses; }

    cowListString StatusesRow(int row);
public:
    //QVector<QAbstractButton*> buttonList;
    //
    // Callbacks
    //
public slots:
    // The user clicked on a cell
    int SelectionCB(QObject* w, uint selector, void* ptr);

    // The user double-clicked on a cell
    int ActivateCB(QObject* w, uint selector, void* ptr);

    // The keyboard arrows can be used for cell selection
    int FocusCB(QObject* w, uint selector, void* ptr);

private:

    // creates the grid
    void BuildWidget(QWidget* parent);

    //Set inside
    void SetCellContents(SAMTable* grid, int row, int column, bool& verticalShifting);
    //
    // Data members
    //

    gutPropagationManagerDB* owner; // 8, 1

    cow2DArrayString statuses; // 16
    cowListString eos; // 32
    cowListString steps; // 64
    cowListBool stepSuppressionList; // 96

    bool cellSelected; // 128
    bool cellSelectionActivated; // 129
    int numOfRows; // 132, 33
    int numOfCols; // 136, 34
    int selectedRow; // 140, 35
    int selectedCol;  // 144, 36

    SAMTable* grid; // 152, 19
    QColor suppressedColor;
    QColor normalColor;
	
private slots:
	void onItemSelected();
    void onItemDoubleClicked(QTableWidgetItem*);
    void onRowsRemoved();
};

#endif
