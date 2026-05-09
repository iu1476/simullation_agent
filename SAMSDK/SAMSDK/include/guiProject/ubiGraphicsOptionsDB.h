/* -*- mode: c++ -*- */
#ifndef ubiGraphicsOptionsDB_h
#define ubiGraphicsOptionsDB_h


// Begin local includes
#include <SAMDataDialog.h>
#include <SAMStringKeyword.h>
//Qt

// Forward declarations
class SAMCheckButton;
class SAMComboBox;
class SAMSymConstKeyword;
class QTabItem;
class QRadioButton;
class QLabel;
class ubiDescriptionEditorDB;
class ubiGraphicsOptionsForm;

class ubiGraphicsOptionsDB : public SAMDataDialog
{
    Q_OBJECT

public slots:
    int onCmdShowTip(void*);
    int onUpdTipDb(void*);
    int onCmdEditDescription(void*);
    int onUpdDescription(void*);

	virtual void onActionButtonClicked(int);
private slots:
	void		editTopColor();
	void		editBottomColor();
	void		typeChange();

	void		accept();
	void		apply();
	void		defaults();

public:
    /// Constructor.
    ubiGraphicsOptionsDB(ubiGraphicsOptionsForm* form);

    /// Destructor.
    ~ubiGraphicsOptionsDB();

public:
	bool			getBackgroundStyle();
	QString			getBackgroundColor();

private:

    /// Undefined copy constructor (this class has no copy semantics).
    ubiGraphicsOptionsDB(const ubiGraphicsOptionsDB&);

    /// Undefined assignment operator (this class has no copy semantics).
    ubiGraphicsOptionsDB& operator=(const ubiGraphicsOptionsDB&);

private:
	bool isGradient = true;

	QVector<int>  defaultsTopColor{ 255,255,255 };
	QVector<int>  defaultsBottomColor{ 54,105,155 };

	QVector<int> topColor{ 255,255,255 };
	QVector<int> bottomColor{ 54,105,155 };

	void setColorCommand();
protected:

    // Special gui handling
    virtual void processUpdates();

    // Data members
	ubiGraphicsOptionsForm* m_form;
    ubiDescriptionEditorDB* m_descriptionEditorDB; // description editor

	QRadioButton* SolidRadioButton;
	QRadioButton* GradiantRadioButton;

	QPushButton* topColorButton;
	QPushButton* bottomColorButton;

	QLabel* topLabel;
	QLabel* bottomLabel;
};

#endif  // ubiImportBdfFileDB_h