/* -*- mode: c++ -*- */
#ifndef kamGAmplitudeCreateDB_h
#define kamGAmplitudeCreateDB_h

// Begin local includes
#include <gfwCreateDB.h>

#include <kbcGValidBCs.h>
#include <omuVarrayPtr.h>
#include <typTypeTag.h>
#include <gfwExtendedRefCombo.h>
#include <sesGAssemblyDisplayProxy.h>
#include <odpCSymConst.h>
#include <kinCSymConst.h>
//
// Forward declarations
//
class kprGStepContainerProxy;
class SAMRefComboBox;
class QLabel;
class QComboBox;
class QGroupBox;
class QListWidget;
class QRadioButton;
class QButtonGroup;
class QStackedWidget;
class QListWidget;
class kamGAmplitudeCreateForm;

//
// Constants
//

//
// Class definition
//

class kamGAmplitudeCreateDB : public gfwCreateDB
{
    Q_OBJECT

public:
    // Constructor and destructor:
    kamGAmplitudeCreateDB(
		kamGAmplitudeCreateForm* form,	// Host form.
        QObject* nameTgt           // Keyword storing the section name.
    );
    ~kamGAmplitudeCreateDB();

    QString GetCreateData();

    void SetCategory(kbcGGeneralTitlesEnm category);

    void Populate();

    // Callbacks

    // todo int onCmdCategory(FXObject*, FXSelector, void*);

    // Utility function to create the rotating lists
    void CreateTypesList(const kbcGGeneralTitlesEnm category, QWidget* parent);

private:
    // Copy constructor and operators with no definitions:
    kamGAmplitudeCreateDB(const kamGAmplitudeCreateDB&);
    kamGAmplitudeCreateDB& operator=(const kamGAmplitudeCreateDB&);

    // Method for creating the control area of the dialog box:
    void AddToControlArea();

    // Data Members:
private:
    kbcGGeneralTitlesEnm category; // 424, 106
    kprGStepContainerProxy* stepContainerProxy;
    // GUI Data Components
    
	QGroupBox* typeGroup;
	QRadioButton* Tabular_RadioButton;
	QRadioButton* Spectrum_RadioButton;
	
    QStackedWidget* typeStack;
	QStackedWidget* stack;
	QLabel* promptLabel;
	QListWidget *MechanicalList;
	QListWidget *AcousticList;
	QListWidget *OtherList;
    // Control btn stippling
    int fluidBtnIndex;
    omuVarrayPtr btnArray;
    sesGAssemblyDisplayProxy* dispProxy;

public slots :

};
#endif  // #ifdef lbiGBCCreateDB_h