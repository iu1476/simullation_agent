/* -*- mode: c++ -*- */
#ifndef ubiModelEditorDB_h
#define ubiModelEditorDB_h


// Begin local includes
#include <SAMDataDialog.h>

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
class ubiModelEditorForm;
class ubiModelEditorTipDB;
class QMessageBox;

class ubiModelEditorDB : public SAMDataDialog
{
    Q_OBJECT

public:
    /// Constructor.
    ubiModelEditorDB(ubiModelEditorForm* form, 
        bool setWaveForm,
        bool setStefBoltz, 
        bool univGas, 
        bool setAbsZero, 
        const QString& descr,
        const int modelType
    );

    /// Destructor.
    ~ubiModelEditorDB();

    void selectName();
    bool isWaveFormulationOff() const;
    bool isStefanBoltzmannOff() const;
    bool isUniversalGasOff() const;
    bool isAbsoluteZeroOff() const;
    const int StupidFuckingKeywordsForModelType(SAMSymConstKeyword* mtKwd);

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiModelEditorDB(const ubiModelEditorDB&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiModelEditorDB& operator=(const ubiModelEditorDB&);

protected:

    // Special gui handling
    virtual void processUpdates();

    // Data members

    ubiModelEditorTipDB* tipDB;
    SAMTransition* transition1;         ///< state transition
    SAMTransition* transition2;         ///< state transition
    QLineEdit* nameTxt;
    QLineEdit* stefanBoltzmannTxt;
    QLineEdit* universalGasTxt;
    QLineEdit* absoluteZeroTxt;
    SAMComboBox* modelTypeCombo, * waveFormulationCombo;
    SAMCheckButton* assmInputFile;
    QGroupBox* constantsBox;
    QTabItem* submodelTab;
    QTextEdit* m_descriptionTxt;
    ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor

private slots:
	void onCmdOk(int) override;
};

#endif  // ubiModelEditorDB_h