/* -*- mode: c++ -*- */
#ifndef gfwQCProcEditorDB_h
#define gfwQCProcEditorDB_h


// Begin local includes 

#include <modGQCDialog.h>

// Forward declarations

class QLabel;
class modGQCStepForm;
class qryGProxy;


// Class definition

class SQTGAPI gfwQCProcEditorDB : public modGQCDialog
{
	Q_OBJECT

public:

	~gfwQCProcEditorDB();

protected:

	gfwQCProcEditorDB(
		modGQCStepForm* form, // Host form.
		const QString& title, // Title string.
		uint opts = DIALOG_NORMAL, // Options and hints.
		bool typical = true // T=Create OK and Cancel buttons
	);

private:

	gfwQCProcEditorDB(const gfwQCProcEditorDB&);
	gfwQCProcEditorDB& operator=(const gfwQCProcEditorDB&);

public:

	// Interface for setting up the object information and the query proxy:
	// TBD: Generalize to any number of arguments of any type (omuTuple?)

	virtual void RetrieveEO(
			const QString&,		// object name
			const QString&		// step name
		) = 0;

	// Interface for checking data status of the dialog box:
	virtual bool InCreateMode() const;

	// Interface for getting/setting the "populate" flag, based on which the
	// Populate() method will determine if it should populate the dialog box:
	// Note - These methods are a work-around to the mode infrastructure
	//	 problem in which PopUp() of dialog boxes is always called with
	//	 its argument set to true (= to re-populate dialog), even if the
	//	 PopUp() call is a result of BackUp in the procedre mode.

	// T/F = execute/skip Populate()
	bool GetPopulateFlag() const { return populateDialog; }

	// T/F = execute/skip Populate()
	void SetPopulateFlag(bool flag) 
	{
		populateDialog = flag;
	}

	virtual int okBtnPressed();

protected:

	// Methods for setting the object information shown in the dialog box:

	// object name
	void SetObjectName(const QString&);

	// Used by those EO that refer to Regions
	// TBD: generalize to any number of regions

	void SetRegion1Name(
		const QString&		// region name
	);

	void SetRegion2Name(
		const QString&		// region name
	);

	// Used by Propagting EO's

	void SetStepName(
		const QString&,		// step name
		const QString&, // procedure name
		int // procedure type
	);

	// Methods for checking data status of the dialog box:

	// T/F = yes(valid)/no(invalid)
	virtual bool AreDataComplete() const = 0;

	// Methods for access to information of the current object:

	const QString& ObjectName() const { return objectName; }
	const QString& Region1Name() const { return region1Name; }
	const QString& Region2Name() const { return region2Name; }
	const QString& StepName() const { return stepName; }
	int	 ProcedureType() const { return procedureType; }
	bool UseTypicalActionButtons() const { return useTypicalActionButtons; }

	modGQCStepForm& FormMode() const { return *formMode; }

	// Members for widgets (to be defined by the derived classes):

	QLabel* objectNameLabel; // 424, 53 Label for object name 
	QLabel* stepNameLabel; // 432, 54 Label for step/procedure name
	QLabel* region1NameLabel; // 440, 55 Label for region name
	QLabel* region2NameLabel; // 448, 56 Label for region name

	qryGProxy* eoProxy; // 456, 57 created and deleted by the derived class

private:

	modGQCStepForm* formMode; // 464, 58 associated form mode

	QString objectName;	// 472, 59; 480, 60 object name
	QString stepName; // 488, 61; 496, 62 step name
	QString region1Name; // 504, 63; 512, 64 region name
	QString region2Name; // 520, 65; 528, 66 region name
	int procedureType; // 536, 134 procedure type (0 or proc type enum)

	bool populateDialog; // 540 flag for populating the dialog box
	bool useTypicalActionButtons; // 541
};


#endif // #ifdef gfwQCProcEditorDB_h