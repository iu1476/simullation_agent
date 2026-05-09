/* -*- mode: c++ -*- */
#ifndef cmdGWipReporter_h
#define cmdGWipReporter_h

//
// Begin Local Includes
//

#include <QWidget>
#include <QElapsedTimer>
#include <cmdCWipReporter.h>
#include <cowListString.h>
#include <QLineEdit>

//
// Forward Declarations
//
class QTimer;
class QPushButton;
class QLabel;
class QLineEdit;
class QProgressBar;
class cmdCMessageType;
class cmdGGetInputDataDB;

//
// Class definition - cmdGWipReporter
//
class cmdGWipReporter :
    public QObject,
    public cmdCWipReporter
{
    Q_OBJECT

public:
    cmdGWipReporter();
    ~cmdGWipReporter();

    // Interface to write an Informational message
    void Error(const QString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);
    void ErrorList(const cowListString&, wiperrorLevelEnm errLevel = wip_ERROR_DEFAULT);

    void Warning(const QString&);
    void Warning(const cmdCMessageType&);
    void WarningList(const cowListString&);

    // Interface for facility messages internationalization.
    void FacilityMessage(const QString& defaultText,
        int postType, int facId,
        int msgId, omuPrimTuple& msgArgs);

    void Verbose(const QString&);

    // Interface to write an Informational message
    void Display(const QString&);
    void DisplayText(const QString&);
    void DisplayPyLog(const QString&);
    void DisplaySelected(const QString&);

    // Interface to update the current Milestone message
    void Milestone(const QString&);
    void Milestone(const cmdCMessageType&);
    void MilestoneText(const QString&);

    void Milestone(const QString&, const QString&, int, int);
    void Milestone(const QString&, int);
    void MilestoneCountPercent(const QString&, int percent);


    // Interface to write a Landmark message
    void Landmark(const QString& text) { if (showLandmarks) DisplayText(text); }
    void HistoryLandmark(const QString& text) { if (showHistoryLandmarks) DisplayPyLog(text); }
    void PrintSelected(const QString& text) { if (showPrintSelected) DisplaySelected(text); }
    void Print(const QString& text);
    void PrintPylog(const QString& text);
    void PrintSelectedValues( const QString& text);
    void Landmark(const cmdCMessageType& text);

    // Interface to set the destination of messages
    enum Destination
    {
        MESSAGE_AREA,
        CLI
    };

    void SetMessageDestination(Destination where) { msgDestination = where; }

    // interface to handle posting of getInput keyin or getInputs dialog
    void getInput(const QString& prompt, const QString& defaultVal);

    void getInputs(
        const QString& dialogPrompt,
        const cowListString& prompts,
        const cowListString& defaultVals,
        const QString& dialogTitle);

    void getWarningReply(
        const QString& message,
        const cowListString& buttons);

    int Interrupted(void);
    void CommandDone(void);
    void InterruptedThrow(void);

    // The following methods should be invoked when a command is issued
    // and when it completes, respectively.

    void ProcessStart();
    void ProcessComplete();
    void SetShowStopBtn(bool b) { showStopBtn = b; }
    void ShowStop();
    void ShowFeedback();
    void HideStop();
    void HideFeedback();
    void SetStopBtnSensitivity(bool);
    int  IsInterruptableCommandRunning();
    
    bool shown() const { return wipFrame && !wipFrame->isHidden(); }

    void usingPromptOverlay(QWidget* over = 0) { promptOverlay = over; }

public slots:
    void onProcessMilestones();
    void onShowStopTimer();
    // Fox timer used to set wip if enough time has elapsed.
    /*todo
    int onKeyin(FXObject* obj, FXSelector sel, void* ptr);
    int onKeyins(FXObject* obj, FXSelector sel, void* ptr);
    int onCancelKeyins(FXObject* obj, FXSelector sel, void* ptr);
    int onWarningReply(FXObject* obj, FXSelector sel, void* ptr);
    int onShowStopTimer(FXObject* obj, FXSelector sel, void* ptr);
    int onStop(FXObject* obj, FXSelector sel, void* ptr);
    int onStopEnter(FXObject* obj, FXSelector sel, void* ptr);
    int onStopLeave(FXObject* obj, FXSelector sel, void* ptr);
    */
public:
    // Safety check when milestones come in - in case fox timer did not fire.
    void CheckMilestoneTimer();
    bool TimerFired() const { return timerFired; }

private:
    void ProcessMilestones();

    QLabel* labelMilestone; // 32, 4
    QPushButton* btnStop; // 40, 5
    QWidget* wipFrame; // 48, 6
    QTimer* milestoneTimer; // 56, 7
    QTimer* stopTimer; // 64, 8
    QProgressBar* progressBar; // 72, 9
    QWidget* promptOverlay; // 80, 10
    QObjectList* keyinTargets; // 88, 11
    cmdGGetInputDataDB* inputDB; // 96, 12
    Destination msgDestination; // 104, 26
    static int usingStop;
    static int usingFeedback;
    static int buttonEntered;
    static int cursorCount;
    bool showStopBtn; // 108

    // needed omi_Timer because Fox timer did not always fire from inner ipc event loop
    bool timerFired; // 109 set to true after elapsed time > 1 sec
    QElapsedTimer milTimer; // 112

};
#endif // #ifdef cmdGWipReporter_h
