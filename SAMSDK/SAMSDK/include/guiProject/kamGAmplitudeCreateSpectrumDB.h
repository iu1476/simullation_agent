/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeCreateSpectrumDB_h
#define kamGAmplitudeCreateSpectrumDB_h

#include <gfwEditorDB.h>
#include <SAMTable.h>
#include <SAMComboBox.h>
#include <kamGAmplitudeProxy.h>
#include <kamGAmplitudeContainerProxy.h>
#include <SAMPrimitiveTable.h>

class kamCTabular;
class QVBoxLayout;
class QLabel;
class QLineEdit;
class QFormLayout;
class QMenu;
class QMessageBox;
class QRadioButton;
//
// Class definition
//

class kamGAmplitudeCreateSpectrumDB : public gfwEditorDB
{
	Q_OBJECT

protected:
	kamGAmplitudeCreateSpectrumDB();

public:

	// Destructor:
	~kamGAmplitudeCreateSpectrumDB();
	static kamGAmplitudeCreateSpectrumDB* TheInstance(SAMForm*);

	static void Finalize();
	void SetDefaultState(const QString &name);
	void RetrieveEO(const QString &name);
	void DisplayEO();
	bool AreDataChanged() const;
	bool CheckValid();
	QString CommandString();

public:

	// Constructor:
	kamGAmplitudeCreateSpectrumDB(SAMForm *form);
	// Copy constructor and assignment operator with no definitions:

	kamGAmplitudeCreateSpectrumDB(const kamGAmplitudeCreateSpectrumDB &);
	kamGAmplitudeCreateSpectrumDB & operator=(const kamGAmplitudeCreateSpectrumDB &);

private:
	static kamGAmplitudeCreateSpectrumDB *theInstance;
	void AddControlArea();
	void UpdateName();
	
	kamGAmplitudeContainerProxy containerProxy;
	kamGAmplitudeProxy	       *amplitudeProxy;
protected:
	QLineEdit *nameTxt;
	QStringList Amplitudetitle;
	SAMPrimitiveTable *Amplitudetable;
	
	QWidget *containerWidget;
	QLineEdit * gravityEdit;


	SAMComboBox* SpecificationBox;
	SAMComboBox* currectionBox;

	QRadioButton* useSolverDefaultButton;
	QRadioButton* specifyButton;
	QLineEdit *methodTxt;

public slots:
	void tableContextMenuRequested(QPoint pos);
	void comboBoxChange();
};

#endif  
