/* -*- mode: c++ -*- */
#ifndef cmdKCommandDeliveryRole_h
#define cmdKCommandDeliveryRole_h

#include <time.h>

// Begin Local Includes

#include <QString>
#include <cowListString.h>
#include <basShortcut.h>
#include <omiSingleton.h>
#include <omuPrimitive.h>
#include <g3dCamera.h>

// Forward declarations.

class omuArguments;
class omuPrimList;
class omuPrimTuple;
class basNewModel;
class basMdbIntObj;
class cmdKGuiClntBase;
class cmdKCommandDeliveryPrv;


typedef omuPrimitive* (*abaMdbCallbackFPtr)(void);


// Class definition

class cmdKCommandDeliveryRole : public omiSingleton<cmdKCommandDeliveryRole>
{
public:
    // Constructors, Destructor

    ~cmdKCommandDeliveryRole();
    bool InitializeSessionLog();
    // initialize the replay file

    void CreateGuiProxy();
    // Called at the end of abaqus startup, after the GUI is ready (when 
    // running with a GUI)

    //
    // Command interface.
    //
    void ProcessCommand(const QString&);
    void ProcessCommandInternal(const QString&, int journal);

    void ProcessMultiLineCommand(const QString&);
    void ProcessMultiLineCommandInternal(const QString&, int journal);

    void SetPendingViewCommand(const QString& sCmd, const g3dCamera& cPrev, const g3dCamera& cCurr);

    // process interface to allow wip and stop button
    bool ProcessStart();
    bool ProcessComplete();

    void SetLastActivity(void);
    time_t GetLastActivity(void);

    void CallCommandMethod(		  // Call a method on 
        const QString& objPath,  // the object at this path
        const QString& method,   // with this method name 
        const omuArguments& args);    // with these arguments.

        //
        // Hack to get the current model name. In the future this 
        // will be replaced by a session role which will hold the data.
        //
    QString CurrentModel() const;
    cowListString CurrentModelContext() const;
    basShortcut<basNewModel> CurrentModelShortcut() const;

    // Interface for communicating to gui for getInput
    void sendGetInputMsg(omuPrimTuple& args);
    const QString& getInputValue() const;
    bool GotInputValue() const;

    // Interface for communicating to gui for getInputs
    void sendGetInputsMsg(omuPrimTuple& args);
    const omuPrimList& getInputValues() const;

    // Interface for communicating to gui for getWarning
    void sendGetWarningReplyMsg(omuPrimTuple& args);
    QString getWarningReplyValue() const;
    bool GotWarningReplyValue() const;

    // Interface for communicating to gui for license warning
    void sendLicenseWarningMsg(omuPrimTuple& args);
    QString getLicenseReplyValue() const;
    bool GotLicenseReplyValue() const;

    void PrintToCli(const QString*);
    void PrintToMsgArea(const QString*);
    void ReportDepracated(const omuPrimTuple*);

    void ShowStopBtn();
    int GetStopState();
    void ExecuteMdbCallback();


    QString getJournalFileName();
    basMdbIntObj* mdbObj;  //0, 0provides access to jnl file from ker_PyAbaBuiltIn

    // these set and get the replay capture flag which controls the writing of 
    // output to the .rpyState file used for internal HKS testing.
    void SetReplayCapture(bool replayCapture);
    bool GetReplayCapture() const;


    // get and set license testing flags 
    // used in testing simulation of saving when license/server unavailable
    void setLicenseTesting(bool tf) { _licenseTesting = tf; }
    bool getLicenseTesting() const { return _licenseTesting; }

    void setLicenseServerTesting(bool tf) { _licenseServerTesting = tf; }
    bool getLicenseServerTesting() const { return _licenseServerTesting; }

    //
    // Singleton instance of this Role
    //
    static void Finalize();
    void RegisterMdbCallback(abaMdbCallbackFPtr fptr) { m_mdbCallback = fptr; }

private:
    friend class omiSingleton<cmdKCommandDeliveryRole>;
    cmdKCommandDeliveryRole();

    cmdKGuiClntBase* m_pGuiClientProxy; // 8, 1
    // GuiClient proxy
    cmdKCommandDeliveryPrv* m_pCommandDeliveryPrv; // 16, 2
    //added to solve dependency problem cmd/ker cannot depend on KER
    abaMdbCallbackFPtr     m_mdbCallback; // 24, 3

    bool _licenseTesting;  // 32, 32, cae idle timeout license testing
    bool _licenseServerTesting; // 33, 33, cae idle timeout license testing
            // Role-private object
};

#endif  // #ifdef cmdKCommandDeliveryRole_h
