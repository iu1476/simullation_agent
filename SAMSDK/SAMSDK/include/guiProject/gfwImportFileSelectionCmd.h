#ifndef gfwImportFileSelectionCmd_h
#define gfwImportFileSelectionCmd_h

//
// Begin local includes
//
#include <QString>
#include <omuTempVariable.h>
#include <gfwSwitchModuleProcessor.h>

//
// Forward declarations
//
class mmgGModeInstaller;
class cmdGCommandDoneCB;
class SAMFileDialog;

//
// Class definition
//
class gfwImportFileSelectionCmd : public gfwSwitchModuleProcessor
{
public:
    // Constructors, Destructor
    gfwImportFileSelectionCmd();
    ~gfwImportFileSelectionCmd();

    void ImportFromOdb(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db);
    void ImportFromAcis(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromIges(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromVda(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromStep(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromCatiaV4(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromParasolid(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromProE(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);
    void ImportFromEnf(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db,
        bool importSketch = false);

    void ImportFromDxf(const QString& fileName,
        cmdGCommandDoneCB* cmdCallback = 0);

    void ImportModelFromInpFile(const QString& fileName,
        QString mdlName,
        cmdGCommandDoneCB* cmdCallback,
        bool deleteDummyModel = false);
    void ImportModelFromOdbFile(const QString& fileName,
        QString mdlName,
        cmdGCommandDoneCB* cmdCallback = 0,
        bool deleteDummyModel = false);
    void ImportModelFromNastranFile(const QString& fileName, QString mdlName,
        mmgGModeInstaller*, SAMFileDialog* db, bool deleteDummyModel = false);
    //                    cmdG_CommandDoneCB *cmdCallback,bool deleteDummyModel = false );

    void ImportModelFromAnsysFile(const QString& fileName, QString mdlName,
        mmgGModeInstaller*, bool deleteDummyModel = false);

    void ImportAssembly(const QString& fileName,
        mmgGModeInstaller*,
        SAMFileDialog* db);

private:
    virtual void OnSwitchCompletion(bool sucess, bool newType);

    enum {
        ACIS,
        ODB,
        DXF,
        IGES,
        VDA,
        STEP,
        CATIA_V4,
        PARASOLID,
        PROE,
        ENF,
        MODEL,
        DDB,
        EAF,
        NASTRAN,
        ANSYS
    } importType; // 8

    void ImportFromGeometryFormat(const QString& file,
        mmgGModeInstaller* mi,
        SAMFileDialog* db,
        bool fromSketch);

    omuTempVariable var; // 16
    QString fileName; // 32, 4; 40, 5
    mmgGModeInstaller* modeInstaller; // 48, 6

    SAMFileDialog* dialogBox; // 56, 7

    cmdGCommandDoneCB* cmdCB; // 64, 8
    QString modelName; // 72, 9; 80, 10
    bool deleteDummy; // 88
};

#endif  // #ifdef gfwImportFileSelectionCmd_h