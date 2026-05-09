/* -*- mode: c++ -*- */
#ifndef prtGShellRectangleHoleDB_h
#define prtGShellRectangleHoleDB_h

//
// Description:
//
// This file contains the definition of the prtGShellRectangleHoleDB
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
#include <QRadioButton>
// Forward declarations
class SAMCheckButton;
class SAMComboBox;
class SAMSymConstKeyword;
class SAMTransition;
class QTabItem;
class ubiDescriptionEditorDB;
class prtGShellRectangleHoleForm;
//
// Class definition
//

class prtGShellRectangleHoleDB : public SAMDataDialog
{
	Q_OBJECT

public:
	/// Constructor.
	prtGShellRectangleHoleDB(prtGShellRectangleHoleForm* form);

	/// Destructor.
	~prtGShellRectangleHoleDB();

public slots:
	void RadioBtnChange(int id);

private:

	/// Undefined copy constructor (this class has no copy semantics).
	prtGShellRectangleHoleDB(const prtGShellRectangleHoleDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	prtGShellRectangleHoleDB& operator=(const prtGShellRectangleHoleDB&);

	bool validateInput();
protected:
	// Data members
	QLineEdit* lengthEdit;
	QLineEdit* widthEdit;
	QLineEdit* radiusEdit;

	QLineEdit* elementNumberAlongXEdit;
	QLineEdit* elementNumberAlongYEdit;
	QLineEdit* elementNumberCircleEdit;
	QButtonGroup* buttonGroup;
	QRadioButton* quadElementsRadioButton;
	QRadioButton* triangleElementsRadioButton;


	ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor
	prtGShellRectangleHoleForm* form;


private slots:
	void onCmdOk(int) override;

};
#endif  // #ifdef 
