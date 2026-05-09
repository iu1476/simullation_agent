/* -*- mode: c++ -*- */
#ifndef prtGPartEditDB_h
#define prtGPartEditDB_h

//
// Description:
//
// This file contains the definition of the prtGPartEditDB
// class, this class is derived from gfw_CreateDB
// This is the base class for the create and edit dialogs for part 
//

// Begin Local Includes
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
class prtGPartEditForm;

//
// Class definition
//

class prtGPartEditDB : public SAMDataDialog
{
	Q_OBJECT

public slots:
	int onCmdShowTip(void*);
	int onUpdTipDb(void*);
	int onCmdEditDescription(void*);
	int onUpdDescription(void*);
	int onCmdSetModelTypes(void*);

public:
	/// Constructor.
	prtGPartEditDB(prtGPartEditForm* form,const QString& descr);

	/// Destructor.
	~prtGPartEditDB();

	void selectName();
	bool isWaveFormulationOff() const;
	bool isStefanBoltzmannOff() const;
	bool isUniversalGasOff() const;
	bool isAbsoluteZeroOff() const;
	const int StupidFuckingKeywordsForModelType(SAMSymConstKeyword* mtKwd);

private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGPartEditDB(const prtGPartEditDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGPartEditDB& operator=(const prtGPartEditDB&);

protected:

	// Special gui handling
	virtual void processUpdates();

	// Data members

	SAMTransition* transition1;         ///< state transition
	SAMTransition* transition2;         ///< state transition
	QLineEdit* nameTxt;
	QLineEdit* stefanBoltzmannTxt;
	QLineEdit* universalGasTxt;
	QLineEdit* absoluteZeroTxt;
	SAMComboBox* modelTypeCombo, *waveFormulationCombo;
	SAMCheckButton* assmInputFile;
	QGroupBox* constantsBox;
	QTabItem* submodelTab;
	QTextEdit* m_descriptionTxt;
	ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor
};
#endif  // #ifdef prtGPartEditDB_h
