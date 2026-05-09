/* -*- mode: c++ -*- */
#ifndef kfdGOdbMeshSubModelDB_h
#define kfdGOdbMeshSubModelDB_h

//
// Includes
//

// Begin local includes
#include <gfwEditorDB.h>
#include <omuPrimStrDictionary.h>
#include <SAMFileDialog.h>
// GUI components

// Forward declarations

class kfdGAnalyticalFieldContainerProxy;
class SAMTextField;
class QLabel;
class QLineEdit;
class QCheckBox;
class SAMComboBox;
class QLineEdit;
class QPushButton;
class QButtonGroup;
//
// Class definition
//

class kfdGOdbMeshSubModelDB : public gfwEditorDB
{
    Q_OBJECT

        // Class Interface:
public:

    static kfdGOdbMeshSubModelDB* TheInstance(SAMForm*);

    static void Finalize();

    // Constructor, destructor and singleton:
	void getPathName(const QString& pathName);

private:
    kfdGOdbMeshSubModelDB(SAMForm*);

public:
    ~kfdGOdbMeshSubModelDB();


    void SetDefaultState(const QString& name);

    void SetOdbMeshData(omuPrimDictionary<QString> dict);
    void GetUserData(omuPrimTuple& tuple);

    void RetrieveEO(const QString& name);

    void DisplayEO();

    bool AreDataChanged() const;

    bool CheckValid();

    QString CommandString();

private slots:
	void browseModel();
    void OnOdbChanged();
    void OnStepChanged();
    void OnFrameChanged();

private:
    void AddControlArea();

    void UpdateData();

	SAMFileDialog* fileDB;
    //
    //Data Members
    //

    // Singleton
    static kfdGOdbMeshSubModelDB* theInstance;

    // Proxys
    kfdGAnalyticalFieldContainerProxy* AnalyticalFieldProxy;
    // Widgets
    QLabel* nameLabel;
    QLabel* noteLabel;
    //QLabel* variableLabel;
    //QLabel* stepLabel;
    //QLabel* frameLabel;

    //QCheckBox* zeroHeightCheckBox;

	QLineEdit* nameEdit;
	QPushButton* brownBTN;

    //SAMComboBox* fileMap;
    //SAMComboBox* variableComboBox;
    //SAMComboBox* stepComboBox;
    //SAMComboBox* frameComboBox;

    omuPrimDictionary<QString> odbDict;
    // GUI Data Components
};

#endif