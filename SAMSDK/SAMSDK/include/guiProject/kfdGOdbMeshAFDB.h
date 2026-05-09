/* -*- mode: c++ -*- */
#ifndef kfdGOdbMeshAFDB_h
#define kfdGOdbMeshAFDB_h

//
// Includes
//

// Begin local includes
#include <gfwEditorDB.h>
#include <omuPrimStrDictionary.h>
#include <SAMFileDialog.h>
#include <sesGOdbDictProxy.h>
#include <gfwQCCreateStepForm.h>
// GUI components

// Forward declarations

class kfdGAnalyticalFieldContainerProxy;
class SAMTextField;
class QLabel;
class QLineEdit;
class QCheckBox;
class SAMComboBox;
class QLineEdit;
//
// Class definition
//

class kfdGOdbMeshAFDB : public gfwEditorDB
{
    Q_OBJECT

        // Class Interface:
public:

	kfdGOdbMeshAFDB(gfwQCCreateStepForm*);
	~kfdGOdbMeshAFDB();

	sesGOdbDictProxy* OdbDictProxy;

    static void Finalize();

	void getPathName(const QString& pathName);
    // Constructor, destructor and singleton:




    void SetDefaultState(const QString& name);

    void SetOdbMeshData(omuPrimDictionary<QString> dict);
    void GetUserData(omuPrimTuple& tuple);

    void RetrieveEO(const QString& name);

    void DisplayEO();

    bool AreDataChanged() const;

    bool CheckValid();

    QString CommandString();

	void SetH5FileName(const QString& fileName);
	void SetStepName(const QString& step);
	void SetFrameIndex(int index);
	void SetVariableLabel(const QString& variable);
	void SetZeroPressureHeight(bool isChecked);

private slots:
    void OnOdbChanged();
    void OnStepChanged();
    void OnFrameChanged();
	void browseModel();

private:
    void AddControlArea();

    void UpdateData();

    //
    //Data Members
    //

    // Singleton
    static kfdGOdbMeshAFDB* theInstance;

    // Widgets
    QLabel* nameLabel;
    QLabel* odbDataLabel;
    QLabel* variableLabel;
    QLabel* stepLabel;
    QLabel* frameLabel;

    QCheckBox* zeroHeightCheckBox;

    SAMComboBox* fileMap;
    SAMComboBox* variableComboBox;
    SAMComboBox* stepComboBox;
    SAMComboBox* frameComboBox;

	QLineEdit* submodelLineEdit;


    omuPrimDictionary<QString> odbDict;
    // GUI Data Components


	SAMFileDialog* fileDB;
};

#endif