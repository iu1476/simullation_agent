#ifndef ubiImportPartFileForm_h
#define ubiImportPartFileForm_h

#include <SAMProcedureForm.h>
class SAMGuiObjectManager;
class ubiImportPartFileDB;

class ubiImportPartFileForm : public SAMProcedureForm
{
	Q_OBJECT
		friend class ubiImportPartFileDB;
public:
	ubiImportPartFileForm(SAMGuiObjectManager* owner);

	~ubiImportPartFileForm();
	virtual void packageUserData(const QString& cmd);

private:
	ubiImportPartFileForm(const ubiImportPartFileForm&);

	ubiImportPartFileForm& operator=(const ubiImportPartFileForm&);

protected:
	virtual SAMDialog* getFirstDialog();

protected:
	ubiImportPartFileDB* createDB;
};

#endif  