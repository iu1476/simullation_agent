/* -*- mode: c++ -*- */
#ifndef gfwManagerDB_h
#define gfwManagerDB_h

// Includes

// Begin Local Includes
#include <SAMDataDialog.h>
#include <gfwManagerForm.h>
#include <gfwRepository.h>
#include <QVector>
#include <QAbstractButton>
#include <QTableWidgetItem>

class SAMTable;
class SAMColumnItems;
class gfwManagerItemProvider;

enum
{
    MANAGER_DIALOG_UNSORTED = 0x40000000  // Handle unsorted repositories
};

/**
   This class is a generic manager dialog.
 */

class SQTGAPI gfwManagerDB : public SAMDataDialog
{
    Q_OBJECT

public slots:
    void onDoubleClicked();

public:
    /// Constructor.
    gfwManagerDB(
        SAMForm* form,                  ///< Owner form.
        const QString& title,          ///< Dialog title.
        uint opts,                     ///< Dialog options.
        gfwRepository* repo            ///< Repository.
    );

    /// Destructor.
    ~gfwManagerDB();

	int getTableRowCount() const;
	int getCurrentRowIndex() const;
	QString  onCurrentSelected();
    /// Creates the contents of this dialog.
    virtual void createContents(const gfwFunctionData* funcs, const gfwColumnData* cols);

protected:
    /// Creates and configures the table and related objects.
    void createTable(QWidget* parent, const gfwColumnData* cols);

    /// Creates the action area buttons.
    void createActionButtons(const gfwFunctionData* funcs);

    /// Constructs an action area button. For message IDs other than
    /// CANCEL, SAMManagerButtons are created, rather than
    /// ordinary FXButtons.
    virtual QAbstractButton* createButton(
        QWidget* parent,
        const QString& text,
        const QIcon& icon,
        QObject* target,
        uint idx
    );

    virtual QAbstractButton* createButton(
        QWidget* parent,
        const QString& text,
        QObject* target,
        uint idx
    );

    gfwRepository* repository; // 416, 52
    SAMColumnItems* selectedNames; // 424, 53
    gfwManagerItemProvider* itemProvider; // 432, 54

    // Access to the table widget is provided for derived classes.
    SAMTable* table; // 440, 55
    QVector<QAbstractButton*> buttonList;

private slots:
    void onItemSelected();
    void onItemDoubleClicked(QTableWidgetItem*);
};

#endif  // #ifdef gfwManagerDB_h