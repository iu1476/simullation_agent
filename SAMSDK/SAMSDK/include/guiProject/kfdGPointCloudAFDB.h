/* -*- mode: c++ -*- */
#ifndef kfdGPointCloudAFDB_h
#define kfdGPointCloudAFDB_h

//
// Includes
//

// Begin local includes
#include <gfwEditorDB.h>
#include <SAMPrimitiveTable.h>
#include <kfdGAnalyticalFieldContProxy.h>
#include <kfdGAnalyticalFieldProxy.h>
#include <clsxp2DArrayDouble.h>
#include <gfwQCCreateStepForm.h>

// GUI components

// Forward declarations
class kfdCAnalyticalField;
//template <class T> class qryGWrapperProxy;
//typedef qryGWrapperProxy<kfdCAnalyticalField> kfdGAnalyticalFieldProxy;
class SAMTextField;
class QLabel;
class QLineEdit;
class QCheckBox;
class QTableWidget;

//
// Class definition
//

class kfdGPointCloudAFDB : public gfwEditorDB
{
    Q_OBJECT

        // Class Interface:
public:

	kfdGPointCloudAFDB(gfwQCCreateStepForm*);
	~kfdGPointCloudAFDB();

    void SetDefaultState(const QString& name);
    void RetrieveEO(const QString& name);
    void DisplayEO();
    bool AreDataChanged() const;
    bool CheckValid();
    QString CommandString();

	void SetPointCloudData(const QString& fieldName,
		cowListDouble xyzPointData,
		double distValue,
		bool isZeroPressureHeight);

	void GetUserData(omuPrimTuple& tuple);

private:
    void AddControlArea();
    void UpdateName();

	bool validateTableData();
	//
    //Data Members
    //

    // Singleton
    static kfdGPointCloudAFDB* theInstance;


    // Widgets
    QLabel* nameLabel;

	SAMPrimitiveTable* fieldDataTable;

    QLineEdit* distanceValue;
    QCheckBox* zeroHeightCheckBox;
    // GUI Data Components

private slots:
	void FieldtableContextMenuRequested(QPoint pos);
	void onCmdOk(int) override;
};

#endif