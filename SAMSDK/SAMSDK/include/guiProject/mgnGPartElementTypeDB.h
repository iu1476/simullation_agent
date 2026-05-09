/* -*- mode: c++ -*- */
#ifndef mgnGPartElementTypeDB_h
#define mgnGPartElementTypeDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
// Forward declarations

class mgnGPartElementTypeForm;

class QHBoxLayout;
class QGroupBox;
class QListWidget;
class QListWidgetItem;
class QStackedWidget;
class QLabel;
class QRadioButton;
class QFormLayout;
class QCheckBox;
class QButtonGroup;

//
// Class definition
//

class mgnGPartElementTypeDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	mgnGPartElementTypeDB(mgnGPartElementTypeForm* form);

	/// Destructor.
	~mgnGPartElementTypeDB();


private:

	/// Undefined copy constructor (this class has no copy semantics).
	mgnGPartElementTypeDB(const mgnGPartElementTypeDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	mgnGPartElementTypeDB& operator=(const mgnGPartElementTypeDB&);

private:
	mgnGPartElementTypeForm* PartElementTypeform;
	QListWidget* ListWidget;
	QStackedWidget* stackedWidget;
	QCheckBox* BeamTypebutton;
	QCheckBox* isReduced;
	QCheckBox* isIncompatible;
	QRadioButton* structure;
	QRadioButton* acoustic;
	QRadioButton* linear;
	QRadioButton* quadratic;
	QCheckBox* isReducedIntegr;
	QButtonGroup* button1, *button2;


public slots:
	void ListItem_change(QListWidgetItem *);
	void Beam_isChecked(int);
	void shell_isReduced_isChecked(int);
	void shell_isIncompatible_isChecked(int);
	void toggle_buttonGroup1();
	void toggle_buttonGroup2();
	void solid_isReduced_isChecked(int);
};
#endif  // #ifdef 
