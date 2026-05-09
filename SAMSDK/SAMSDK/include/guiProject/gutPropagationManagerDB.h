/* -*- mode: c++ -*- */
#ifndef gutPropagationManagerDB_h
#define gutPropagationManagerDB_h
//
// Includes
//

// Begin local includes
#include <SVAGMODGAPI.h>

#include <cowListString.h>
#include <cowListBool.h>

#include <SAMDataDialog.h>
#include <mdlPropagationStatus.h>

#include <QTableWidgetItem>

//
// Forward declarations
//
class QLabel;
class QGridLayout;
class gutPropagationManagerForm;
class gutPropagationManagerGrid;
class gutPropagationRepository;
class gfwRepository;
class gfwFunctionData;
//
// Class definition
//

class SVAGMODGAPI gutPropagationManagerDB : public SAMDataDialog
{
    Q_OBJECT

public:

    // Constructor and destructor:
    gutPropagationManagerDB(
        gutPropagationManagerForm* form,
        const QString& title,
        gutPropagationRepository* repositoryState,
        uint options = 0,
        bool onlyAnalysisSteps = false
    );


    ~gutPropagationManagerDB();

	QString  onCurrentSelected();
    virtual void createContents(
        const gfwFunctionData* funcs = NULL,
        bool useTypicalWidgets = true
    );

public:
    QVector<QAbstractButton*> buttonList;
    gutPropagationRepository* repository; // 624, 78
public slots:

    void onCmdGetStringValue(QString& val);
    int onUpdFunction(QObject*, uint, void*);
    int onUpdForward(QObject*, uint, void*);
    int onCmdMoveLeft(QObject*, uint, void*);
    int onCmdMoveRight(QObject*, uint, void*);

protected:
    virtual void paintEvent(QPaintEvent* event);

public:
    // Inherited from RepositoryManager
    void UpdateSummary();
    void UpdateSteps();

    // Update methods for an Observer Pattern where the subject is the
    // Session state
    void UpdateStepInfo();

    // Inherited from AFXDataDialog
    void Populate();

    // Called from the grid
    virtual void CellSelectedCB();
    virtual void CellActivatedCB();
    void Suppress(const QString& eoName);
    void Resume(const QString& eoName);

    // Provide the correct object value for the current cell selection
    virtual QString GetObjectType() const;

    // Provide the correct status value for the current cell selection
    virtual QString GetStatusValue(const QString&) const;

    // To be used with proxies
    static void StepsNotificationCB(
        void*,		// client data - client's this ptr
        bool		// flag indicating id dict valid
    );


    // Convenience function
    int TableColumnOfCreateStep(int row);

protected:

    virtual void InitializeKernelAccess();

    gutPropagationManagerGrid* propagationGrid; // 416, 52
    QLabel* typeTitleLb; // 424, 53
    QLabel* procTitleLb; // 432, 54
    QLabel* statusTitleLb; // 440, 55

    virtual mdlPropagationStatusEnm FirstGAStatus(int row, int column, bool& exists, int& step) const;
    virtual mdlPropagationStatusEnm LastGAStatus(int row, int column, bool& exists, int& step) const;

    virtual void UpdateLegend();

    virtual QAbstractButton* CreateEditButton(
        QWidget* parent,
        const QString& text,
        QIcon* icon,
        QObject* target,
        uint sel,
        uint opts
    );

    // Methods for creating the contents of the dialog box:
    virtual void AddControlArea();

    void CreateActionButtons(const gfwFunctionData* funcs);

    virtual QAbstractButton* createButton(
        QWidget* parent,            ///< Parent widget.
        const QString& text,           ///< Label string.
        const QIcon& icon,                   ///< Icon.
        QObject* tgt,                  ///< Message target.
        uint sel,                 ///< Message ID.
        uint opts                     ///< Options and hints.
    );

    virtual QAbstractButton* createButton(
        QWidget* parent,            ///< Parent widget.
        const QString& text,           ///< Label string.
        QObject* tgt,                  ///< Message target.
        uint sel,                 ///< Message ID.
        uint opts                     ///< Options and hints.
    );

    bool onlyAnalysisSteps; // 448
    cowListString steps; // 456
    cowListBool stepSuppressionList; // 488
    cowListString procTypes; // 520 Procedure type names
    cowListString perturbationSteps; // 552 Yes, No, N/A
    cowListString subjTypes; // 584 Type of object in subject container

    gutPropagationManagerForm* formMode;  // 616, 77 Associated form mode.

private:

    // Auxiliary functions
    void SelectedEntity();

    int CalculateNewCellSelectionRow(
        const cowListString& newList,
        int oldPosition,
        const QString& oldName) const;

    int CalculateNewCellSelectionColumn(
        const cowListString& newList,
        int oldPosition,
        const QString& oldName) const;

    void UpdatePOManagementFunctions();

    // Static method used as the pop-up callback


    // Callbacks for History actions


    //
    // Data Members:
    //

    char* typeLabel; // 632, 79
    char* statusLabel; // 640, 80

    QGridLayout* statusRC; // 648, 81
    QGridLayout* historyRC; // 656, 82
    QLabel* procedureLegend; // 664, 83
    QLabel* subjectLegend; // 672, 84
    QLabel* statusLegend; // 680, 85

    QString dialogName;  // 688, 86; 696, 87 Variable to return dialog name to be
    // passed into the base class.
    int actionButtonsOrientation; // 704, 176 flag to decide if the
    // buttons are oriented
    // horizontically  or vertically.
    int cellMargin; // 708, 177

    cowListString cacheNames; // 712
    uint version; // 744, 186
    int prevStep; // 748, 187
    int nextStep; // 752, 188

private slots:
    //void onItemDoubleClickedDB(QTableWidgetItem*);
    void onItemSelectedDB();
};

#endif  // #ifdef gutPropagationManagerDB_h