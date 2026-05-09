/* -*- mode: c++ -*- */
#ifndef prtGShellCylinderDB_h
#define prtGShellCylinderDB_h

//
// Description:
//
// This file contains the definition of the prtGShellCylinderDB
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
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QCheckBox>

// Forward declarations
class SAMCheckButton;
class SAMComboBox;
class SAMSymConstKeyword;
class SAMTransition;
class QTabItem;
class ubiDescriptionEditorDB;
class prtGShellCylinderForm;
//
// Class definition
//

class prtGShellCylinderDB : public SAMDataDialog
{
	Q_OBJECT

public:
	/// Constructor.
	prtGShellCylinderDB(prtGShellCylinderForm* form);

	/// Destructor.
	~prtGShellCylinderDB();
private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellCylinderDB(const prtGShellCylinderDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellCylinderDB& operator=(const prtGShellCylinderDB&);

	bool validateInput();

protected:
	virtual void show();

	prtGShellCylinderForm* cylinderForm;

	// Data members

	SAMTransition* transition1;         ///< state transition
	SAMTransition* transition2;         ///< state transition
	QLineEdit* nameTxt;

	QLineEdit* RadiusEdit;
	QLineEdit* LengthEdit;

	QDoubleSpinBox*			AngleEdit;
	QCheckBox*				closed;
	QSpinBox*				axialEdit;
	QSpinBox*				circularEdit;

	QLineEdit*				LengthElementSizeeEdit;
	QLineEdit*				WidthElementSizeEdit;

	ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor


	private slots:
	void onCmdOk(int) override;
	void stateChanged(int);

};
#endif  // #ifdef 
