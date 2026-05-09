/* -*- mode: c++ -*- */
#ifndef prtGShellStiffenedPlateDB_h
#define prtGShellStiffenedPlateDB_h

//
// Description:
//
// This file contains the definition of the prtGShellStiffenedPlateDB
// class, this class is derived from gfw_CreateDB
// This is the base class for the create and edit dialogs for part 
//

// Begin Local Includes
#include <SAMDataDialog.h>
#include <SAMPrimitiveTable.h>
#include <kmaGMaterialContainerProxy.h>
#include <kbpGProfileContainerProxy.h>
#include <gfwExtendedRefCombo.h>

#include <SAMComboBox.h>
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
#include <QDialog>
#include <QWidget>

// Forward declarations
class SAMCheckButton;
class SAMComboBox;
class SAMSymConstKeyword;
class SAMTransition;
class QTabItem;
class ubiDescriptionEditorDB;
class prtGShellStiffenedPlateForm;
//
// Class definition
//

class prtGShellStiffenedPlateDB : public SAMDataDialog
{
	Q_OBJECT

public:
	/// Constructor.
	prtGShellStiffenedPlateDB(prtGShellStiffenedPlateForm* form);

	/// Destructor.
	~prtGShellStiffenedPlateDB();
private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellStiffenedPlateDB(const prtGShellStiffenedPlateDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellStiffenedPlateDB& operator=(const prtGShellStiffenedPlateDB&);

private:
	prtGShellStiffenedPlateForm*		mineform;
	kmaGMaterialContainerProxy*		materialsProxy;
	kbpGProfileContainerProxy*			profileProxy;

	void createGeometryTabel();
	void createPorpertyTabel();

private slots:
	void addXButton();
	void addYButton();
	void onCmdOk(int) override;

	void includePlateClicked();
	void addBeamsOnTheSidesCheck();

protected:

	// Data members
	QTabWidget*								MainTabel;

	SAMPrimitiveTable*						tableWidget_x;
	SAMPrimitiveTable*						tableWidget_y;

	//tab Geo
	QLineEdit*								DxLineEdit;
	QLineEdit*								NxLineEdit;

	QLineEdit*								DyLineEdit;
	QLineEdit*								NyLineEdit;

	QCheckBox*								includePlateBtn;
	QLabel*									thicknessLabel;
	QLineEdit*								thicknessEdit;

	//tab Pro
	QLineEdit*								insertPointValue;
	QLineEdit*								startVectorEdit;
	QLineEdit*								endVectorEdit; 
	QLineEdit*								angleEdit;

	gfwExtendedRefCombo*				profilesExtendedCb;
	gfwExtendedRefCombo*				materialsExtendedCb;

	SAMComboBox*								material;

	SAMComboBox*								profilex;
	QLineEdit*									beamXOrientation;

	SAMComboBox*								profiley;
	QLineEdit*									beamYOrientation;

	QCheckBox*								addBeamsOnTheSides;

	ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor
};
#endif  // #ifdef 
