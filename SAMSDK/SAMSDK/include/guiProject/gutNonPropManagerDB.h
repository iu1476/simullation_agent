/* -*- mode: c++ -*- */
#ifndef gutNonPropManagerDB_h
#define gutNonPropManagerDB_h

// Includes

// Begin Local Includes

#include <SVAGMODGAPI.h>
#include <SAMDataDialog.h>
#include <SAMForm.h>
#include <SAMColumnItems.h>
#include <gfwManagerItemProvider.h>

#include <klcGLoadCaseProxy.h>
#include <klcGLoadCaseContProxy.h>

#include <QVector>
#include <QAbstractButton>
#include <QTableWidgetItem>

//#include <afxI_SAMDataDialog.h>
//#include <gutNonPropManagerItemProvider.h>

class SAMTable;

class gfwFunctionData;
class gfwColumnData;
class gfwFunctionData;
class gutNonPropRepository;
class gutNonPropManagerTable;
class SAMColumnItems;
class gutNonPropManagerItemProvider;
//class FXIcon;
//class FXVerticalFrame;
/*
enum {
    MANAGER_DIALOG_UNSORTED = 0x40000000  // Handle unsorted repositories
};
*/
/**
   This class is a generic manager dialog.
 */
class SVAGMODGAPI gutNonPropManagerDB : public SAMDataDialog
{
    Q_OBJECT
public:
    // TODO
    //int onDoubleClicked(QObject*,FXSelector,void*);

public:

    /// Constructor.
    gutNonPropManagerDB(
        SAMForm* form,                  ///< Owner form.
        const QString& title,        ///< Dialog title.
        gutNonPropRepository* repo,    ///< Repository.
        int opts = 0,                  ///< Dialog options.
        int pCriteria = -1              ///< padding disabled by default
    );

    /// Destructor.
    ~gutNonPropManagerDB();

    /*
    int onFwdToColumnItems(QObject*,FXSelector,void*);
    int onFwdToTable(QObject*,FXSelector,void*);
       */
       /// Creates the contents of this dialog.
    virtual void createContents(const gfwFunctionData* funcs, const gfwColumnData* cols);
    /// Creates and configures the table and related objects.
    //virtual void AddControlArea( FXComposite *parent, const gfw_ColumnData *cols );			 
    //int onCmdTable(QObject*,FXSelector,void*);

    // Creates the table to be used by the dialog
    //virtual gutNonPropManagerTable * createTable(SAMVerticalFrame *,
    //					  int colCount);
    virtual void createTable(QWidget* parent, const gfwColumnData* cols);


    /// Creates the action area buttons.
    void CreateActionButtons(const gfwFunctionData* funcs);

    /// Constructs an action area button. For message IDs other than
    /// CANCEL, AFXManagerButtons are created, rather than
    /// ordinary FXButtons.
    /// 
    virtual QAbstractButton* createButton(
        QWidget* parent,
        const QString& text,
        QObject* target,
        uint opts);

    virtual QAbstractButton* createButton(QWidget* parent,
        const QString& text,
        const QIcon& icon,
        QObject* target,
        uint opts);

    void Suppress(const QString& eoName);
    void Resume(const QString& eoName);


    gutNonPropRepository* repository;
    SAMColumnItems* selectedNames;
    gutNonPropManagerItemProvider* itemProvider;
    // Access to the table widget is provided for derived classes.
    gutNonPropManagerTable* table;
    int padCriteria;
    QVector<QAbstractButton*> buttonList;

    // Proxy
    klcGLoadCaseProxy* LoadcaseProxy;
    klcGLoadCaseContProxy* ContainerProxy;
private slots:
    void onItemSelected();
    void onItemClicked(QTableWidgetItem*);
    void onItemDoubleClicked(QTableWidgetItem*);
};

#endif  // #ifdef gutNonPropManagerDB_h