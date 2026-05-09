/* -*- mode: c++ -*- */
#ifndef ubiImportPartFileDB_h
#define ubiImportPartFileDB_h

// Begin Local Includes
#include <SAMDataDialog.h>
#include <SAMFileDialog.h>
// Forward declarations
class ubiImportPartFileForm;
class QVBoxLayout;
class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;
class QFileDialog;
class QFileInfo;
class QMessageBox;

//
// Class definition
//

class ubiImportPartFileDB : public SAMDataDialog
{
	Q_OBJECT
public:
	/// Constructor.
	ubiImportPartFileDB(ubiImportPartFileForm* form);

	/// Destructor.
	~ubiImportPartFileDB();
	QString GetfilePath() const;
	QString GetfileName() const;
	QString Getsuffix() const;
	float GetglobalElemSize() const;
	int GetisQuadratic() const;
	void getPathName(const QString& pathName);

private:

	/// Undefined copy constructor (this class has no copy semantics).
	ubiImportPartFileDB(const ubiImportPartFileDB&);

	/// Undefined assignment operator (this class has no copy semantics).
	ubiImportPartFileDB& operator=(const ubiImportPartFileDB&);

private:
	// Data members
	ubiImportPartFileForm* nodesform;
	QLineEdit* nameEdit;
	QLineEdit* sizeEdit;
	QPushButton* brownBTN;
	QRadioButton* LinearButton;
	QRadioButton* QuadraticButton;
	QButtonGroup* typeRadioButtonGroup;
	SAMFileDialog* fileDB;
private slots:
	void browseModel();
	void onCmdOk(int) override;
};
#endif  // #ifdef 
