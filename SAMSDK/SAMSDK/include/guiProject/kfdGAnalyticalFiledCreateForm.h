#ifndef itnGConstraintCreateForm_h
#define itnGConstraintCreateForm_h

#include <gfwQCCreateStepForm.h>
#include <omuPrimTuple.h>

class gfwQCProcEditorDB;
class gfwRepository;
class modGQCDialog;
class kfdGAnalyticalFiledCreateDB;

class kfdGAnalyticalFiledCreateForm : public gfwQCCreateStepForm
{
	friend class kfdGAnalyticalFiledCreateDB;
	Q_OBJECT

public:
	kfdGAnalyticalFiledCreateForm(SAMGuiObjectManager *owner,gfwRepository *); 
	~kfdGAnalyticalFiledCreateForm();

private:
	kfdGAnalyticalFiledCreateForm(const kfdGAnalyticalFiledCreateForm &);
	kfdGAnalyticalFiledCreateForm & operator=(const kfdGAnalyticalFiledCreateForm &);

	virtual void packageUserData(const QString& cmd);

private:

	gfwQCProcEditorDB* editorDB; // 624, 78 Constraint Editor dialog box

protected:
	virtual SAMDialog *getFirstDialog();

	kfdGAnalyticalFiledCreateDB * createDB; // 640, 80
};
#endif
