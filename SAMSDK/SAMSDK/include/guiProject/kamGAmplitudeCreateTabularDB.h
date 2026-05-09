/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeCreateTabularDB_h
#define kamGAmplitudeCreateTabularDB_h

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

class kamGAmplitudeCreateTabularDB : public gfwEditorDB
{
	Q_OBJECT

protected:
	kamGAmplitudeCreateTabularDB();

public:

	// Destructor:
	~kamGAmplitudeCreateTabularDB();
	static kamGAmplitudeCreateTabularDB* TheInstance(SAMForm*);

	static void Finalize();
	void SetDefaultState(const QString &name);
	void RetrieveEO(const QString &name);
	void DisplayEO();
	bool AreDataChanged() const;
	bool CheckValid();
	QString CommandString();

public:

	// Constructor:
	kamGAmplitudeCreateTabularDB(SAMForm *form);
	// Copy constructor and assignment operator with no definitions:

	kamGAmplitudeCreateTabularDB(const kamGAmplitudeCreateTabularDB &);
	kamGAmplitudeCreateTabularDB & operator=(const kamGAmplitudeCreateTabularDB &);

private:
	static kamGAmplitudeCreateTabularDB *theInstance;
	void AddControlArea();
	void UpdateName();
	
	kamGAmplitudeContainerProxy containerProxy;
	kamGAmplitudeProxy	       *amplitudeProxy;
protected:

	QString currentStepName;

	QLineEdit *nameTxt;
	QStringList Amplitudetitle;
	SAMPrimitiveTable *Amplitudetable;

	SAMComboBox* timeSpanBox;
	SAMComboBox* currectionBox;

	QRadioButton* useSolverDefaultButton;
	QRadioButton* specifyButton;
	QLineEdit *specifyTxt;

public slots:
	void tableContextMenuRequested(QPoint pos);
	void specifyButtonChange();

};

#endif  
