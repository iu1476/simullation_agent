/* -*- mode: c++ -*- */
#ifndef ubiImportBdfFileDB_h
#define ubiImportBdfFileDB_h


// Begin local includes
#include <SAMDataDialog.h>
#include <SAMStringKeyword.h>
//Qt
#include <QVBoxLayout>
#include <QHBoxLayout>

#include <QLabel>
#include <QLineEdit>
#include <QGroupBox>
#include <QCheckBox>
#include <QTextEdit>
// Forward declarations
class SAMCheckButton;
class SAMComboBox;
class SAMSymConstKeyword;
class QTabItem;
class ubiDescriptionEditorDB;
class ubiImportModelFileForm;

class ubiImportBdfFileDB : public SAMDataDialog
{
    Q_OBJECT

public slots:
    int onCmdShowTip(void*);
    int onUpdTipDb(void*);
    int onCmdEditDescription(void*);
    int onUpdDescription(void*);
public:
    /// Constructor.
    ubiImportBdfFileDB(ubiImportModelFileForm* form);

    /// Destructor.
    ~ubiImportBdfFileDB();

public:
    QString getModelName();
    bool getInterfaceVersion();
    QMap<QString, QString> getElementTypeValue();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiImportBdfFileDB(const ubiImportBdfFileDB&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiImportBdfFileDB& operator=(const ubiImportBdfFileDB&);

protected:

    // Special gui handling
    virtual void processUpdates();

    // Data members
    QLineEdit* nameTxt;
    QLineEdit* pathTxt;
    QCheckBox* interfaceVersion;
    SAMComboBox* CBARValue, *CTRIValue, * CQUADValue, * CHEXA8Value;
    ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor
};

#endif  // ubiImportBdfFileDB_h