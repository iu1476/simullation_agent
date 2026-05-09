/* -*- mode: c++ -*- */
#ifndef ubiCopyObjectsDB_h
#define ubiCopyObjectsDB_h


// Begin local includes
#include <SAMDataDialog.h>
#include <gfwEditorDB.h>
#include <SAMListWidget.h>
#include <gfwPartReposProxy.h>
#include <gfwInstanceReposProxy.h>
#include <gfwInstancePartProxy.h>

//Qt
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <QLabel>
#include <QLineEdit>
#include <QGroupBox>
#include <QTextEdit>
// Forward declarations
class SAMCheckButton;
class SAMComboBox;
class SAMSymConstKeyword;
class SAMTransition;
class QTabItem;
class ubiDescriptionEditorDB;
class ubiModelCopyForm;
class ubiModelEditorTipDB;
class QMessageBox;

class QComboBox;
class SAMRefComboBox;
class sesGModelContainerProxy;
class QTableWidget;
class QCheckBox;
class QTreeWidget;
class QTreeWidgetItem;
class QStackedWidget;

class ubiCopyObjectsDB : public SAMDataDialog
{
    Q_OBJECT

public:
    /// Constructor.
    ubiCopyObjectsDB(ubiModelCopyForm* form);

    /// Destructor.
    ~ubiCopyObjectsDB();
private:
    ubiCopyObjectsDB(const ubiCopyObjectsDB&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiCopyObjectsDB& operator=(const ubiCopyObjectsDB&);

   

protected:
    // Data members
    SAMRefComboBox* sourceComboBox;
    QTableWidget* PartTable;
    QTreeWidget* treeWidget;
    QCheckBox* allPartCheckBox;
    QTableWidget* InstanceTable;
    QCheckBox* allInstancCheckBox;
    SAMRefComboBox* destinationComboBox;
    QString sourceComboBoxName;
    QString destinationComboBoxName;

    QTreeWidgetItem* partsItem;
    QTreeWidgetItem* instancesItem;
    QStringList SelectVariables;

   
    gfwPartReposProxy* partsProxy;
    gfwInstanceReposProxy* instancesProxy;
    gfwInstancePartProxy* instancePartProxy;
  
	void updateParentCheckState(QTreeWidgetItem* item);
	
private slots:
    void SourceModelChanged();
    void onItemClicked(QTreeWidgetItem*item, int);
    void DestinationModelChanged();
	void onCmdOk(int) override;
	void onCmdApply(int) override;
};

#endif  // ubiCopyObjectsDB_h