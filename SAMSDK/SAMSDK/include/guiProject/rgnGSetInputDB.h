/* -*- mode: c++ -*- */
#ifndef rgnGSetInputDB_h
#define rgnGSetInputDB_h

// Includes

// Begin local includes

#include <gfwCreateDB.h>
#include <rgnCTypes.h>
#include <rgnCSetType.h>
#include <SAMDataDialog.h>
#include <rgnCRegionType.h>

// Forward declarations
class QLabel;
class QLineEdit;
class QPushButton;
class QTextEdit;
class rgnGRegionInputForm;

// Class definition
class rgnGSetInputDB : public SAMDataDialog
{
private:
	friend class rgnGRegionInputForm;
    Q_OBJECT
public:

    rgnGSetInputDB(rgnGRegionInputForm*form,  rgnCRegionTypeEnum en);
    ~rgnGSetInputDB();


    void Populate();
	QString GetTextValue() const;
	void setTextValue(const QString& value);

private:
    rgnGSetInputDB(const rgnGSetInputDB&);
    rgnGSetInputDB& operator=(const rgnGSetInputDB&);
	QStringList ParseRangeInput(const QString& input) const;
    void AddControlArea();

	QPushButton* importButton;
	QPushButton* exportButton;
	QTextEdit* textDisplay;

	rgnGRegionInputForm* form;
	rgnCRegionTypeEnum regionType;

private slots:
	void onCmdOk(int) override;
	void onImportClicked();
	void onExportClicked();

};
#endif  // #ifdef rgnGSetInputDB_h