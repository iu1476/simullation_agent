/* -*- mode: c++ -*- */
#ifndef ubiFileToolsetGui_h
#define ubiFileToolsetGui_h

//
// Begin Local Includes
//
#include <SQTGAPI.h>

#include <QAbstractButton>
#include <SAMToolsetGui.h>
#include <cmdGCommandDoneCB.h>
#include <mmgGRemoteModeInstaller.h>
#include <omnSimpleCallback.h>
#include <omiSingleton.h>
#include <sesGMdbProxy.h>
/*
#include <ubiPrintForm.h>
#include <SAMRecentFiles.h>
#include <rcmRemoteConnectionsRep.h>
*/
class QMessageBox;
class ubiOdbCloseForm;
class ubiOpenFileForm;
class ubiSetWorkDirectoryForm;
class ubiSaveFileForm;
class ubiImportModelFileForm;
class ubiImportPartFileForm;
class ubiExportInpFileForm;
class ubiExportBdfFileForm;
class ubiExportVtkFileForm;
class ubiExportH5FileForm;
class ubiSetDirectoryForm;
class ubiSaveFileForm;
class ubiRunScriptForm;
class modGWebErrorForm;
class ubiSaveOptionsForm;

class SAMMenu;
class SAMDialog;
class SAMFileDialog;
class omuPrimitive;
class ubiFileToolsetGui;
class ubiMdbConfirmationPriv;
class modGFileSelectionDB;
class gfwOdbFileSelectionCmd;
class gfwImportFileSelectionCmd;
class gfwExportFileSelectionCmd;
class sesGModelContainerProxy;   // only for copy objects error check
class cmdGMdbCreateDone;
class ubiMdbWarningDB;
class ubiMacroManagerDB;


typedef omnSimpleCallback<ubiFileToolsetGui> ubiFileToolCB;
typedef omnSimpleCallback<ubiMdbConfirmationPriv> ubiMDBConfirmCB;
//
// Class definition
//

class SQTGAPI ubiFileToolsetGui : public SAMToolsetGui, public omiSingleton<ubiFileToolsetGui>
{
    Q_OBJECT
private:
    friend class ubiMdbConfirmationPriv;
    friend class ubiMacroManagerDB;
public:

    ubiFileToolsetGui();
    // Destructor
    ~ubiFileToolsetGui();


    /// Creates the toolset's menu items.
    void createMenuItems();
    /// Creates the toolset's toolbar items.
    void createToolbarItems();

    /// Activates the toolset. If no mode factory, then this can be empty.
    virtual void activate();

    /// Deactivates the toolset. If no mode factory, then this can be empty.
    virtual void deactivate();

    /// Shows the GUI components in the menubar, toolbar, and toolbox.
    virtual void show(
        uint location	    ///< Location where GUI components are placed.
    );

    /*todo
    void CreateRemoteConnectionsRep();
    rcmRemoteConnectionsRep* GetRemoteConnectionsRepository() { return remoteConnectionsRep; }

    /// Returns the form that posts the Print dialog.
    SAMForm* getPrintForm() { return printForm; };
    */
    ubiMacroManagerDB* getMacroManagerDialog();

    int TerminateGui(int type, int code = 0);
    int TerminateDropFile(const QString&);

    /// Checks whether the GUI is shutting down. No new modes should
    /// be installed if it is.
    bool isShuttingDown() const { return cmdType == EXIT; }
    bool isQuittingNow() const { return quittingNow; }

    void enableTesterMenu(bool enable);

    void postMdbWarningDB(
        const cowListString& badModelList,
        uint mode
    );

    void confirmOpenMdb();

    /// This method is called when an MDB is opened to determine if the
    /// GUI should switch to a different module than the current one.
    virtual bool switchToMdbModule() const;

    /// This method is called when an ODB is opened to determine if the
    /// GUI should switch to a different module than the current one.
    virtual bool switchToOdbModule() const;

    /* todo
    void addRecentFileName(const QString& name);
    SAMRecentFiles* getRecentFiles() { return &recentFiles; }
    */

public Q_SLOTS:
    void onCmdNewFile();
    void onCmdNewFileCfd();
    void onCmdOpenFile();
    void onCmdSetWorkDirectory();
    void onCmdRemoteConnections();
    void onCmdSaveFile();
    void onCmdSaveAs();
    void onCmdCompressMdb();
    void onCmdRunScript();
    void onCmdPrintFile();
    void onCmdConvertInputToOdb();
    void onCmdExit();
    void onCmdImportSketch();
    void onCmdImportPart();
    void onCmdImportAssembly();
    void onCmdImportModel();
    void onCmdExportSketch();
    void onCmdExportPart();
    void onCmdExportAssembly();
    void onCmdExportVrml();
    void onCmdExport3DXML();
    void onCmdExportInpFile();
    void onCmdExportBdfFile();
    void onCmdExportVtkFile();
	void onCmdExportH5File();
    void onCmdMacroManager();
    void onCmdAbaqusTester();
    void onCmdImportPartFile();
    void onCmdImportAssemblyFile();
    void onCmdImportSketchFile();
    void onCmdImportModelFile();
    void onCmdExportPartFile();
    void onCmdExportSketchFile();
    void onCmdExportAssyFile();
    void onCmdExportVrmlFile();
    void onCmdExport3DXMLFile();
    void onCmdOverwriteModel();
    void onCmdWatchMessages(); // debug only
    void onCmdSwitchToMdbModule();
    void onCmdOpenRecentFile();
    void onCmdOverwriteOdbModel();


protected:

    bool syncSwitchModule(
        const QString& module,
        bool updateContext = true
    ) const;


private:

    // New managers
    // todo, rcmRemoteConnectionsRep* remoteConnectionsRep;

	mmgGRemoteModeInstaller& UbiImportPartFileJModeInstaller()
	{
		return ubiImportPartFileJModeInstaller;
	}

    // New forms
    ubiOdbCloseForm* odbCloseForm;
    ubiOpenFileForm* openFileForm; // 296, 37
    ubiSetWorkDirectoryForm* setWorkDirectoryForm;
    ubiSaveFileForm* saveFileForm;
    ubiSetDirectoryForm* setDirectoryForm;

    //ubiImportModelFileForm* importModelFileForm;
	ubiImportPartFileForm*  importPartFileForm;
    ubiExportInpFileForm* exportInpFileForm;
    ubiExportBdfFileForm* exportBdfFileForm;
    ubiExportVtkFileForm* exportVtkFileForm;
	ubiExportH5FileForm* exportH5FileForm;

    /*
    ubiPrintForm* printForm;
    */
    ubiRunScriptForm* runScriptForm;
    modGWebErrorForm* webErrorForm;

    ubiSaveOptionsForm* saveOptionsForm;


    // methods used when doing run script from file menu
    void ConfirmRunScript(bool);
    ubiFileToolCB* runScriptCB;

    // Methods passed as a parameter by the clients of the File Selection DB.
    void OpenFileCmd(bool);

    // Import sketch
    static void ImportDxfToSketchCmd(void*, const char*);
    static void ImportAcisToSketchCmd(void*, const char*);
    static void ImportIgesToSketchCmd(void*, const char*);
    static void ImportStepToSketchCmd(void*, const char*);

    // Import part
    static void ImportAcisToPartCmd(void*, const char*);
    static void ImportIgesToPartCmd(void*, const char*);
    static void ImportOdbToPartCmd(void*, const char*);
    static void ImportVdaToPartCmd(void*, const char*);
    static void ImportStepToPartCmd(void*, const char*);
    static void ImportCatiaV4ToPartCmd(void*, const char*);
    static void ImportParasolidToPartCmd(void*, const char*);
    static void ImportEnfToPartCmd(void*, const char*, const QString&);
    static void ImportAssemblyCmd(void*, const QString&, const QString&);

    // Import model
    static void ImportModelFromInputCmd(void* dlg, const QString&);
    static void ImportModelFromOdbCmd(void*, const char*);
    static void ImportModelFromCaeCmd(void*, const char*);
    static void ImportModelFromNastranCmd(void*, const QString& file);
    static void ImportModelFromAnsysCmd(void*, const QString& file, const QString& ext);
    static void ImportModelFromCdb2InpCmd(void*, const QString& file);//use cdb2inp.exe from zjz

    // Export sketch
    static void ExportSketchToAcisCmd(void*, const char*);
    static void ExportSketchToIgesCmd(void*, const char*);
    static void ExportSketchToStepCmd(void*, const char*);

    // Export part,assy
    static void ExportPartToIgesCmd(void*, const char*);
    static void ExportPartToVdaCmd(void*, const char*);
    static void ExportPartToAcisCmd(void*, const char*);
    static void ExportAssyToAcisCmd(void*, const char*);
    static void ExportPartToStepCmd(void*, const char*);
    static void ExportVrmlCmd(void*, const char*, bool);
    static void Export3DXMLCmd(void*, const char*, bool);


    // Methods for GUI termination:
    // Note - ConfirmExitSession() is the callback of object quitCB.
    // Note - ConfirmNewFile() is the callback of object newCB.
    // Note - ConfirmNewFileCfd() is the callback of object newCfdCB.
    // Note - ConfirmOpenFile() is the callback of object openCB.

    // true = all modes were cancelled
    void ConfirmNewFile(bool);
    void ConfirmNewFileCfd(bool);
    void ConfirmOpenFile(bool);
    void ConfirmSetWorkDirectory(bool);
    void ConfirmSaveFile(bool);
    
    void ConfirmImportPartFile(bool);
    void ConfirmImportAssemblyFile(bool);
    void ConfirmImportSketchFile(bool);
    void ConfirmImportModelFile(bool);

    void ConfirmExportSketchFile(bool);
    void ConfirmExportPartFile(bool);
    void ConfirmExportAssemblyFile(bool);
    void ConfirmExportVrmlFile(bool);
    void ConfirmExport3DXMLFile(bool);
    void ConfirmExportInpFile(bool);
    void ConfirmExportBdfFile(bool);
    void ConfirmExportVtkFile(bool);
	void ConfirmExportH5File(bool);
    void ConfirmExitSession(bool);

    static void ImportGeometryModeInstallCB(void*, void*, omuPrimitive*&);

    static void ImportAssemblyModeInstallCB(void*, void*, omuPrimitive*&);

    static void ImportOdbModeInstallCB(void*, void*, omuPrimitive*&);

    static void ImportNastranModeInstallCB(void*, void*, omuPrimitive*&);

    static void ImportAnsysModeInstallCB(void*, void*, omuPrimitive*&);

    static void ExportGeometryModeInstallCB(void*, void*, omuPrimitive*&);

    /// Fox classes that need deletion
    SAMMenu* filePane;
    SAMMenu* importPane;
    SAMMenu* remoteConnectionsPane;
    SAMMenu* exportPane;

    SAMToolBar* fileToolbar;

    SAMFileDialog* importPartDB;
    SAMFileDialog* importSketchDB;
    SAMFileDialog* importAssemblyDB;
    SAMFileDialog* importModelDB;
    SAMFileDialog* exportPartDB;
    SAMFileDialog* exportSketchDB;
    SAMFileDialog* exportAssyDB;
    SAMFileDialog* exportVrmlDB;
    SAMFileDialog* export3DXMLDB;


    /// macro manager dialog
    ubiMacroManagerDB* macroManagerDB;

    /// gui tester dialog interface
    SAMMenuCommand* testerMenuCommand;
    // todo, FXHorizontalSeparator* testerSep;

    // Members:
    ubiFileToolCB* quitCB;	// 512, 64 quit callback method used by
                // mmgGModeStack::CancelAllModes

    ubiFileToolCB* newCB;	// 520, 65 new callback method used by
                // mmgGModeStack::CancelAllModes

    ubiFileToolCB* newCfdCB; // 528, 66 new callback method used by
                // mmgGModeStack::CancelAllModes

    ubiFileToolCB* newEmagCB; // 536, 67 

    ubiFileToolCB* openCB;	// 544, 68 open callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* setWorkDirectoryCB;	// set work directory callback method used by
                // mmgGModeStack::CancelAllModes
    ubiFileToolCB* saveCB;	// save callback method used by
                    // mmgGModeStack::CancelAllModes

    ubiFileToolCB* importSketchCB;	// 552, 69 import callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* importPartCB;	// 560, 70 import callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* importAssemblyCB;	// 568, 71 import callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* importModelCB;	// 576, 72 import callback method used by
                    // mmgGModeStack::CancelAllModes

    ubiFileToolCB* exportSketchCB;  // export callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* exportPartCB;	// export callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* exportAssemblyCB;	// export callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* exportVrmlCB;	// export callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* export3DXMLCB;	// export callback method used by
                    // mmgGModeStack::CancelAllModes

    ubiFileToolCB* exportInpFileCB;	// export callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* exportBdfFileCB;	// export callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* exportVtkFileCB;
	ubiFileToolCB* exportH5FileCB;
    ubiFileToolCB* openFileCB;	// 624, 78 open callback method used by
                    // mmgGModeStack::CancelAllModes
    ubiFileToolCB* exportObjFileCB;	// 632, 79 open callback method used by

    gfwOdbFileSelectionCmd* odbCmdSAM;
    gfwImportFileSelectionCmd* importCmdSAM; // 648, 81
    gfwExportFileSelectionCmd* exportCmdSAM;
    ubiMdbConfirmationPriv* mdbConfirm; // 664, 83

    // modelProxy is used only for copy objects error check
    sesGModelContainerProxy* modelProxy;

    /*
    // hack scene
    mmgGRemoteModeInstaller      miImportOdb;
    mmgGRemoteModeInstaller      miImportAcis;
    mmgGRemoteModeInstaller      miImportIges;
    mmgGRemoteModeInstaller      miImportVda;
    mmgGRemoteModeInstaller      miImportStep;
    mmgGRemoteModeInstaller      miImportCatiaV4;
    mmgGRemoteModeInstaller      miImportParasolid;
    mmgGRemoteModeInstaller      miImportEnfProE;
    mmgGRemoteModeInstaller      miImportEnfIdeas;
    mmgGRemoteModeInstaller      miImportEnfCatiaV5;
    mmgGRemoteModeInstaller      miImportEnfNX;
    mmgGRemoteModeInstaller      miImportAssembly;

    mmgGRemoteModeInstaller      miImportAcisSketch;
    mmgGRemoteModeInstaller      miImportIgesSketch;
    mmgGRemoteModeInstaller      miImportStepSketch;
    */
    mmgGRemoteModeInstaller      miImportNastran; // 4008, 501
	mmgGRemoteModeInstaller      ubiImportPartFileJModeInstaller;
    /*
    mmgGRemoteModeInstaller      miImportAnsys;

    mmgGRemoteModeInstaller      miExportSketchAcis;
    mmgGRemoteModeInstaller      miExportSketchIges;
    mmgGRemoteModeInstaller      miExportSketchStep;
    mmgGRemoteModeInstaller      miExportPartIges;
    mmgGRemoteModeInstaller      miExportPartAcis;
    mmgGRemoteModeInstaller      miExportPartVda;
    mmgGRemoteModeInstaller      miExportPartStep;
    mmgGRemoteModeInstaller      miExportAssyAcis;

    mmgGRemoteModeInstaller      miAssemblyCheckMode;
    */
    QString                    importGeometryFileName; // 6296, 787; 6304, 788
    QString                    importGeometryFileType; // 6312, 789; 6320, 790
    QString                    importModelInpFileName; // 6328, 791; 6336, 792
    QString                    importModelNastranFileName; // 6344, 793; 6352, 794
    QString                    importModelAnsysFileName; // 6360, 795; 6368, 796
    QString                    importModelOdbFileName;
    QString                    importModelCaeFileName;
    QString                    importModelOdbTruncFileName;
    QString                    exportGeometryFileName;
    QString                    odbFileName;
    QString                    mdbFileName;

    enum CmdType
    {
        NEW, NEWCFD, NEWEMAG, OPEN, IMPORT, EXIT, NOCMD
    };

    CmdType cmdType;
    bool quittingNow; // 6492
    bool isCompressMdbInitialized; // 6493

    modGFileSelectionDB* fileSelectionDB;

    // Callback indicating that all forms have been cancelled and now
    // the user can be asked what to do with a modified database before
    // creating a new one or quitting.
    static void FormCB(void* clientData, bool ok);

    // Callback registered with session and mdb to keep track of latest
    // mdb name and module name.
    static void QryCB(void* clientData, bool ok);

    // Callback indicating that all forms have been cancelled and now it
    // is safe to open an MDB.
    static void OpenMdbCB(void* clientData, bool ok);

    //  save name used in building application title
    QString mdbName;
    QString moduleName;
    sesGMdbProxy* mdbProxy; // 6536, 817

    // callback object member for the MdbCreate done.
    cmdGMdbCreateDone* mdbCreateDone; // 6544, 818

    // most recently open databases.
    // todo, SAMRecentFiles recentFiles;
    QString recentFileName; // 6616, 827; 6624, 828

    void BuildApplicationTitle();

    int exitStatus; // 6632, 1658
    // Command Done Callback object for import Model need to sort out
    // current context issue
    class ubiImportModelCmdDoneCB : public  cmdGCommandDoneCB
    {
    public:
        ubiImportModelCmdDoneCB(QString mdlName, SAMDialog* dialog)
            :   modelName(mdlName), 
                db(dialog)
        {

        }
        virtual void cmdContinue();
    private:
        QString modelName;
        SAMDialog* db;
    };

    // Command Done Callback object for import DXF Sketch
    class ubiImportDxfSketchCB : public cmdGCommandDoneCB
    {
    public:
        ubiImportDxfSketchCB(SAMDialog* dialog)
            : db(dialog)
        {

        }
        virtual void cmdContinue();
    private:
        SAMDialog* db;
    };
};

class ubiMdbConfirmationPriv : public QObject, private cmdGCommandDoneCB
{
    Q_OBJECT

public Q_SLOTS:

    void onCmdSaveConfirm(QAbstractButton* btn);
    void onCmdSaveDone(bool);

public:

    ubiMdbConfirmationPriv();
    virtual ~ubiMdbConfirmationPriv();

    void Confirm(ubiFileToolCB*);
    void saveMdb();
    void ModeCancelCB(bool);

public:
    ubiMDBConfirmCB modeCancelCB; // 48, 6
    ubiFileToolCB* cancelCB; // 88, 11
    modGFileSelectionDB* fileSelDB; // 96, 12
    sesGMdbProxy mdbProxy; // 104
    QMessageBox* msgBox;
};


#endif  // #ifdef ubiFileToolsetGui_h